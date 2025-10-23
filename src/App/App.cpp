/**
 * @file App.cpp
 * @brief ScreenCapture 应用程序核心实现
 *
 * 负责整个应用生命周期管理，包括：
 * - 命令行参数解析与处理
 * - 截图和钉图模式的启动
 * - 全局配置的读取与保存
 * - 程序退出时的资源清理
 */

#include <QApplication>
#include <QClipboard>
#include <QTimer>
#include <QMimeData>
#include <QFileInfo>
#include <iostream>
#include <fcntl.h>
#include <Windows.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include "App.h"
#include "Lang.h"
#include "Util.h"
#include "Win/WinFull.h"
#include "Win/WinPin.h"
#include "Win/WinLong.h"

/**
 * @brief 匿名命名空间，存放App类的内部全局状态
 *
 * 使用匿名命名空间避免名称污染全局作用域，同时提供App类内部使用的全局变量。
 */
namespace {
    /// @brief App实例的智能指针，用于管理单例生命周期
    std::unique_ptr<App> app;

    /// @brief 默认截图保存路径，由命令行参数或用户配置决定
    QString defaultSavePath;

    /// @brief 截图保存时的缩放比例（1-100），100表示原始大小
    int compressSize{ 100 };

    /// @brief 截图保存时的压缩质量（-1默认，0最低压缩，9最高压缩）
    int compressQuality{ -1 };

    /// @brief 自定义截图模式标识符，由命令行参数决定
    int customCap{ -1 };

    /// @brief 用户自定义工具栏按钮名称列表
    QStringList tools;
}

/**
 * @brief 解析命令行参数
 * @return QMap<QString, QString> 参数键值对映射
 *
 * 详细说明：
 * - 支持长格式参数，必须以'--'开头
 * - 参数格式：--key:value
 * - 如果value被双引号包围，则自动去除引号
 * - 忽略无效参数
 *
 * 示例：
 * --path:"D:\screenshots" --lang:en --cap:area,0,0,800,600
 */
QMap<QString, QString> App::getCmd()
{
    QStringList args = QCoreApplication::arguments();
    QMap<QString, QString> params;

    for (int i = 1; i < args.size(); ++i) {
        QString arg = args[i].trimmed();

        // 忽略不以'--'开头的参数
        if (!arg.startsWith("--")) {
            continue;
        }

        arg = arg.mid(2); // 去掉'--'前缀
        int colonIndex = arg.indexOf(':');
        if (colonIndex == -1) {
            continue; // 忽略无value的参数
        }

        QString key = arg.left(colonIndex).toLower();
        QString value = arg.mid(colonIndex + 1);

        // 去除value的双引号
        if (value.startsWith('"') && value.endsWith('"')) {
            value = value.mid(1, value.length() - 2);
        }

        params[key] = value;
    }

    return params;
}

/**
 * @brief 处理解析后的命令行参数
 * @param params 参数键值对映射
 * @return bool 参数处理是否成功
 *
 * 根据参数执行对应功能：
 * - lang: 设置界面语言
 * - tool: 设置工具栏按钮
 * - comp: 设置压缩参数
 * - path: 设置保存路径
 * - pin: 钉图模式启动
 * - cap: 截图模式启动
 *
 * 如果参数触发了截图或钉图功能，则返回true表示程序应直接退出；
 * 否则返回false，进入默认的截图界面。
 */
bool App::parseCmd(const QMap<QString, QString>& params)
{
    // 语言设置
    if (params.contains("lang")) {
        QString lang = params["lang"];
        if (lang == "en") {
            Lang::init("en");
        } else {
            Lang::init("zhcn");
        }
    } else {
        Lang::init("zhcn");
    }

    // 工具栏按钮设置
    if (params.contains("tool")) {
        tools = params["tool"].split(",");
    }

    // 压缩参数设置
    if (params.contains("comp")) {
        if (!setCompressVal(params["comp"])) {
            return false;
        }
    }

    // 保存路径设置
    if (params.contains("path")) {
        defaultSavePath = params["path"];
    }

    // 钉图模式启动
    if (params.contains("pin")) {
        auto pinVal = params["pin"];
        if (pinVal.startsWith("clipboard")) {
            pinClipboard(pinVal);
            return true;
        } else if (pinVal.startsWith("file")) {
            pinFile(pinVal);
            return true;
        } else if (pinVal.startsWith("area")) {
            pinArea(pinVal);
            return true;
        }
    }

    // 截图模式启动
    if (params.contains("cap")) {
        auto cap = params["cap"];
        if (cap.startsWith("area")) {
            capArea(cap);
            return true;
        } else if (cap.startsWith("fullscreen")) {
            capFullscreen(cap);
            return true;
        } else if (cap.startsWith("long")) {
            new WinLong();
            return true;
        } else if (cap.startsWith("custom")) {
            capCustom(cap);
            return false;
        }
    }

    return false;
}

/**
 * @brief 钉住剪贴板中的图片
 * @param cmd 钉图参数字符串
 *
 * 从系统剪贴板获取图片并创建钉图窗口。
 *
 * 参数格式：
 * clipboard[,x,y]
 * - clipboard: 固定标识符
 * - x,y: 钉图窗口的屏幕坐标，默认为(100,100)
 */
void App::pinClipboard(const QString& cmd)
{
    auto arr = cmd.split(",");
    int x{ 100 }, y{ 100 };
    bool ok;

    // 解析可选坐标参数
    if (arr.size() == 3) {
        x = arr[1].toInt(&ok);
        if (!ok) {
            qDebug() << "pin clipboard param error.";
            exit(10);
            return;
        }
        y = arr[2].toInt(&ok);
        if (!ok) {
            qDebug() << "pin clipboard param error.";
            exit(10);
            return;
        }
    }

    // 获取剪贴板内容
    QClipboard* clipboard = QApplication::clipboard();
    const QMimeData* mimeData = clipboard->mimeData();
    QImage img;

    // 尝试从剪贴板获取图片
    if (mimeData->hasImage()) {
        img = clipboard->image();
    } else if (mimeData->hasUrls()) {
        auto url = mimeData->urls().first();
        QString filePath = url.toLocalFile();
        if (Util::isImagePath(filePath)) {
            img.load(filePath);
        }
    } else if (mimeData->hasText()) {
        QString filePath = clipboard->text();
        if (Util::isImagePath(filePath)) {
            img.load(filePath);
        }
    }

    // 检查图片有效性
    if (img.isNull()) {
        qDebug() << "No image in clipboard.";
        exit(10);
        return;
    }

    new WinPin(QPoint(x, y), img);
}

/**
 * @brief 钉住文件中的图片
 * @param cmd 钉图参数字符串
 *
 * 从指定文件路径加载图片并创建钉图窗口。
 *
 * 参数格式：
 * file,"path"[,x,y]
 * - file: 固定标识符
 * - "path": 图片文件路径，需用双引号包围
 * - x,y: 钉图窗口的屏幕坐标，默认为(100,100)
 */
void App::pinFile(const QString& cmd)
{
    auto arr = cmd.split(",");
    if (arr.size() < 2) {
        qDebug() << "pin file param error.";
        exit(10);
        return;
    }

    // 加载图片
    QImage img(arr[1]);
    if (img.isNull()) {
        qDebug() << "Image Path error.";
        exit(10);
        return;
    }

    // 解析可选坐标参数
    int x{ 100 }, y{ 100 };
    bool ok;
    if (arr.size() == 4) {
        x = arr[2].toInt(&ok);
        if (!ok) {
            qDebug() << "pin clipboard param error.";
            exit(10);
            return;
        }
        y = arr[3].toInt(&ok);
        if (!ok) {
            qDebug() << "pin clipboard param error.";
            exit(10);
            return;
        }
    }

    new WinPin(QPoint(x, y), img);
}

/**
 * @brief 钉住屏幕区域的图片
 * @param cmd 钉图参数字符串
 *
 * 截取指定屏幕区域并创建钉图窗口。
 *
 * 参数格式：
 * area,x,y,width,height[,windowX,windowY]
 * - area: 固定标识符
 * - x,y,width,height: 截图区域坐标和尺寸
 * - windowX,windowY: 钉图窗口的屏幕坐标，默认为(100,100)
 */
void App::pinArea(const QString& cmd)
{
    auto arr = cmd.split(",");
    if (arr.size() < 5) {
        qDebug() << "pin area param error.";
        exit(10);
        return;
    }

    // 解析区域参数
    bool ok;
    auto x = arr[1].toInt(&ok);
    if (!ok) {
        qDebug() << "pin area param error.";
        exit(10);
        return;
    }
    auto y = arr[2].toInt(&ok);
    if (!ok) {
        qDebug() << "pin area param error.";
        exit(10);
        return;
    }
    auto w = arr[3].toInt(&ok);
    if (!ok) {
        qDebug() << "pin area param error.";
        exit(10);
        return;
    }
    auto h = arr[4].toInt(&ok);
    if (!ok) {
        qDebug() << "pin area param error.";
        exit(10);
        return;
    }

    // 解析可选窗口坐标参数
    int x1{ 100 }, y1{ 100 };
    if (arr.size() == 7) {
        x1 = arr[5].toInt(&ok);
        if (!ok) {
            qDebug() << "pin area param error.";
            exit(10);
            return;
        }
        y1 = arr[6].toInt(&ok);
        if (!ok) {
            qDebug() << "pin area param error.";
            exit(10);
            return;
        }
    }

    // 截取区域图片
    QImage img = Util::printScreen(x, y, w, h);
    new WinPin(QPoint(x1, y1), img);
}

/**
 * @brief 设置图像压缩参数
 * @param cmd 压缩参数字符串
 * @return bool 参数是否有效
 *
 * 解析压缩参数格式：quality,scale
 * - quality: -1(默认), 0-9(压缩等级)
 * - scale: 1-100(缩放百分比)
 */
bool App::setCompressVal(const QString& cmd)
{
    auto arr = cmd.split(",");
    bool ok;

    if (arr.size() >= 1) {
        compressQuality = arr[0].toInt(&ok);
        if (!ok || compressQuality < -1 || compressQuality > 9) {
            qDebug() << "comp param error.";
            exit(10);
            return false;
        }
    }

    if (arr.size() >= 2) {
        compressSize = arr[1].toInt(&ok);
        if (!ok || compressSize < 1 || compressSize > 100) {
            qDebug() << "comp param error.";
            exit(10);
            return false;
        }
    }

    return true;
}

/**
 * @brief 执行区域截图
 * @param cmd 截图参数字符串
 *
 * 截取指定屏幕区域并保存或复制到剪贴板。
 *
 * 参数格式：
 * area,x,y,width,height[,clipboard|path]
 * - area: 固定标识符
 * - x,y,width,height: 截图区域坐标和尺寸
 * - clipboard: 复制到剪贴板
 * - path: 保存到文件
 */
void App::capArea(const QString& cmd)
{
    auto arr = cmd.split(",");
    if (arr.size() < 5) {
        qDebug() << "cap area param error.";
        exit(10);
        return;
    }

    // 解析区域参数
    bool ok;
    auto x = arr[1].toInt(&ok);
    if (!ok) {
        qDebug() << "cap area param error.";
        exit(10);
        return;
    }
    auto y = arr[2].toInt(&ok);
    if (!ok) {
        qDebug() << "cap area param error.";
        exit(10);
        return;
    }
    auto w = arr[3].toInt(&ok);
    if (!ok) {
        qDebug() << "cap area param error.";
        exit(10);
        return;
    }
    auto h = arr[4].toInt(&ok);
    if (!ok) {
        qDebug() << "cap area param error.";
        exit(10);
        return;
    }

    // 截取区域图片
    QImage img = Util::printScreen(x, y, w, h);

    // 处理输出方式
    if (arr.size() == 6) {
        if (arr[5] == "clipboard") {
            Util::imgToClipboard(img);
            exit(9);
        }
    } else {
        Util::saveToFile(img);
        exit(8);
    }
}

/**
 * @brief 执行全屏截图
 * @param cmd 截图参数字符串
 *
 * 截取整个虚拟屏幕并保存或复制到剪贴板。
 *
 * 参数格式：
 * fullscreen[,clipboard|path]
 * - fullscreen: 固定标识符
 * - clipboard: 复制到剪贴板
 * - path: 保存到文件
 */
void App::capFullscreen(const QString& cmd)
{
    // 获取虚拟屏幕坐标和尺寸
    auto x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    auto y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    auto w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    auto h = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    // 截取全屏图片
    auto img = Util::printScreen(x, y, w, h);

    // 处理输出方式
    auto arr = cmd.split(",");
    if (arr.size() == 2) {
        if (arr[1] == "clipboard") {
            Util::imgToClipboard(img);
            exit(9);
        }
    } else {
        Util::saveToFile(img);
        exit(8);
    }
}

/**
 * @brief 执行自定义截图
 * @param cmd 截图参数字符串
 * @return bool 截图是否成功启动
 *
 * 启动交互式截图界面，让用户选择截图区域。
 *
 * 参数格式：
 * custom[,clipboard|path]
 * - custom: 固定标识符
 * - clipboard: 复制到剪贴板
 * - path: 保存到文件
 */
bool App::capCustom(const QString& cmd)
{
    auto arr = cmd.split(",");
    if (arr.size() == 2) {
        if (arr[1] == "clipboard") {
            customCap = 1; // 复制到剪贴板
        }
    } else {
        customCap = 0; // 保存到文件
    }

    return true;
}

/**
 * @brief 附加控制台窗口
 *
 * 为Windows GUI应用程序附加控制台窗口，用于调试输出。
 * 仅在调试模式下有效，用于方便查看qDebug输出。
 */
void App::attachConsole()
{
    if (::AttachConsole(ATTACH_PARENT_PROCESS)) {
        FILE* unused;
        if (freopen_s(&unused, "CONOUT$", "w", stdout)) {
            _dup2(_fileno(stdout), 1);
        }
        if (freopen_s(&unused, "CONOUT$", "w", stderr)) {
            _dup2(_fileno(stdout), 2);
        }
        std::ios::sync_with_stdio();
        qDebug() << "Hello ScreenCapture";
    }
}

/**
 * @brief 延迟退出应用程序
 * @param code 退出码
 *
 * 使用QTimer::singleShot延迟100ms退出，确保所有窗口关闭和资源释放完成。
 */
void App::exit(const int& code)
{
    QTimer::singleShot(100, [code]() {
        qApp->exit(code);
    });
}

/**
 * @brief 初始化应用程序
 *
 * 应用程序启动时的初始化流程：
 * 1. 设置默认字体为微软雅黑9号
 * 2. 解析命令行参数
 * 3. 如有参数则附加控制台窗口
 * 4. 根据参数执行对应功能
 * 5. 无参数则启动默认截图界面
 */
void App::init()
{
    // 设置应用程序默认字体
    QFont font("Microsoft YaHei", 9);
    qApp->setFont(font);

    // 解析命令行参数
    auto cmds = getCmd();

    // 如果有命令行参数，附加控制台窗口
    if (!cmds.isEmpty()) {
        attachConsole();
    }

    // 处理命令行参数
    auto flag = parseCmd(cmds);

    // 如果没有触发任何命令行功能，启动默认截图界面
    if (!flag) {
        new WinFull();
    }
}

/**
 * @brief 清理应用程序资源
 *
 * 程序退出前的清理工作：
 * 1. 重置App实例指针，释放单例资源
 */
void App::dispose()
{
    app.reset();
}

/**
 * @brief 获取截图保存路径
 * @return QString 用户配置的截图保存目录路径
 *
 * 返回用户通过命令行或配置设置的截图保存路径。
 * 如果未设置则返回空字符串，由调用方决定默认路径。
 */
QString App::getSavePath()
{
    return defaultSavePath;
}

/**
 * @brief 获取图像压缩参数
 * @return std::tuple<int, int> 压缩质量和缩放比例的元组
 *
 * 返回用户配置的图像压缩参数：
 * - 第一个元素：压缩质量(-1默认，0-9压缩等级)
 * - 第二个元素：缩放比例(1-100，100为原始大小)
 */
std::tuple<int, int> App::getCompressVal()
{
    return { compressQuality, compressSize };
}

/**
 * @brief 获取自定义截图模式
 * @return int 截图模式标识符
 *
 * 返回通过命令行指定的截图模式：
 * - -1: 未指定
 * - 0: 保存到文件
 * - 1: 复制到剪贴板
 */
int App::getCustomCap()
{
    return customCap;
}

/**
 * @brief 获取工具栏配置
 * @return QStringList 工具栏按钮名称列表
 *
 * 返回用户通过命令行自定义的工具栏按钮顺序和可见性。
 * 按钮名称包括：rect, ellipse, arrow, number, line, text, mosaic, eraser等
 */
QStringList App::getTool()
{
    return tools;
}