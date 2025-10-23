#pragma once
#include <QFont>
#include <QJsonObject>

/**
 * @brief 应用程序核心管理类
 * 
 * 负责整个ScreenCapture应用的初始化、命令行解析、功能分发和清理工作。
 * 提供静态接口供全局访问，实现了单例模式的简化版本。
 */
class App
{
public:
    /**
     * @brief 初始化应用程序
     * 
     * 解析命令行参数，设置应用程序配置，初始化必要的系统资源。
     * 这是程序启动时必须调用的第一个方法。
     */
    static void init();

    /**
     * @brief 清理应用程序资源
     * 
     * 释放所有占用的系统资源，保存必要的配置，准备程序退出。
     * 应在程序结束前调用。
     */
    static void dispose();

    /**
     * @brief 获取截图保存路径
     * @return QString 用户配置的截图保存目录路径
     * 
     * 根据命令行参数或用户配置返回截图文件的保存路径。
     * 如果路径不存在会自动创建。
     */
    static QString getSavePath();

    /**
     * @brief 获取图像压缩参数
     * @return std::tuple<int, int> 压缩质量(0-9)和缩放比例(1-100)的元组
     * 
     * 返回用户配置的图像压缩参数，用于保存截图时的质量优化。
     * 第一个值为压缩质量(-1为默认，0为最低压缩，9为最高压缩)
     * 第二个值为缩放比例(1-100，100为原始大小)
     */
    static std::tuple<int, int> getCompressVal();

    /**
     * @brief 获取自定义截图模式
     * @return int 截图模式标识符
     * 
     * 返回通过命令行指定的截图模式：
     * - 0: 默认模式(用户选择区域)
     * - 1: 全屏截图
     * - 2: 区域截图
     * - 3: 长截图
     */
    static int getCustomCap();

    /**
     * @brief 获取工具栏配置
     * @return QStringList 工具栏按钮名称列表
     * 
     * 返回用户自定义的工具栏按钮顺序和可见性配置。
     * 按钮名称包括：rect, ellipse, arrow, number, line, text, mosaic, eraser等
     */
    static QStringList getTool();

public:
private:
    /**
     * @brief 解析命令行参数
     * @return QMap<QString, QString> 参数键值对映射
     * 
     * 解析应用程序启动时的命令行参数，返回标准化的键值对。
     * 支持长格式参数如：--path:"D:\screenshots" --lang:en
     */
    inline static QMap<QString, QString> getCmd();

    /**
     * @brief 处理解析后的命令行参数
     * @param params 参数键值对映射
     * @return bool 参数处理是否成功
     * 
     * 根据解析后的参数执行相应的功能：
     * - 截图模式(--cap)
     * - 钉图模式(--pin)
     * - 路径设置(--path)
     * - 语言设置(--lang)
     * - 压缩设置(--comp)
     * - 工具栏配置(--tool)
     */
    static bool parseCmd(const QMap<QString, QString>& params);

    /**
     * @brief 钉住剪贴板中的图片
     * @param cmd 钉图参数字符串
     * 
     * 从系统剪贴板获取图片并创建钉图窗口。
     * 参数格式：clipboard[,x,y]
     */
    static void pinClipboard(const QString& cmd);

    /**
     * @brief 钉住文件中的图片
     * @param cmd 钉图参数字符串
     * 
     * 从指定文件路径加载图片并创建钉图窗口。
     * 参数格式：file,"path"[,x,y]
     */
    static void pinFile(const QString& cmd);

    /**
     * @brief 钉住屏幕区域的图片
     * @param cmd 钉图参数字符串
     * 
     * 截取指定屏幕区域并创建钉图窗口。
     * 参数格式：area,x,y,width,height[,windowX,windowY]
     */
    static void pinArea(const QString& cmd);

    /**
     * @brief 设置图像压缩参数
     * @param cmd 压缩参数字符串
     * @return bool 参数是否有效
     * 
     * 解析压缩参数格式：quality,scale
     * quality: -1(默认), 0-9(压缩等级)
     * scale: 1-100(缩放百分比)
     */
    static bool setCompressVal(const QString& cmd);

    /**
     * @brief 执行区域截图
     * @param cmd 截图参数字符串
     * 
     * 截取指定屏幕区域。
     * 参数格式：area,x,y,width,height[,clipboard|path]
     */
    static void capArea(const QString& cmd);

    /**
     * @brief 执行全屏截图
     * @param cmd 截图参数字符串
     * 
     * 截取整个屏幕。
     * 参数格式：fullscreen[,clipboard|path]
     */
    static void capFullscreen(const QString& cmd);

    /**
     * @brief 执行自定义截图
     * @param cmd 截图参数字符串
     * @return bool 截图是否成功启动
     * 
     * 启动交互式截图界面，让用户选择截图区域。
     * 参数格式：custom[,clipboard|path]
     */
    static bool capCustom(const QString& cmd);

    /**
     * @brief 附加控制台窗口
     * 
     * 为Windows GUI应用程序附加控制台窗口，用于调试输出。
     * 仅在调试模式下有效。
     */
    static void attachConsole();

    /**
     * @brief 退出应用程序
     * @param code 退出码
     * 
     * 根据退出码执行清理并终止程序。
     * 退出码含义：
     * 0: 未定义
     * 1: 关闭按钮退出
     * 2: 右键退出
     * 3: ESC键退出
     * 4-7: 各种复制操作退出
     * 8: 保存文件退出
     * 9: 保存到剪贴板退出
     */
    static void exit(const int& code);
};

