/**
 * @file Util.cpp
 * @brief 通用工具函数实现
 *
 * 提供截图、剪贴板、文件保存、颜色拾取等跨平台工具函数的具体实现。
 * 包含Windows GDI和Qt框架的混合使用。
 */

#include <QMessageBox>
#include <QFont>
#include <QFontDatabase>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDateTime>
#include <QDir>
#include <ShellScalingApi.h>

#include "Util.h"
#include "Lang.h"
#include "App/App.h"

/**
 * @brief 获取图标字体
 * @param fontSize 字体像素大小
 * @return QFont* 图标字体指针（静态缓存）
 *
 * 首次调用时加载资源文件中的iconfont.ttf字体，并配置抗锯齿渲染。
 * 后续调用直接返回已缓存的字体实例，避免重复加载。
 */
QFont* Util::getIconFont(const int& fontSize)
{
    static QFont font = []() {
        int fontId = QFontDatabase::addApplicationFont(":/Res/iconfont.ttf");
        QString fontName = QFontDatabase::applicationFontFamilies(fontId).at(0);
        QFont iconFont(fontName);
        iconFont.setStyleStrategy(QFont::PreferAntialias);
        iconFont.setHintingPreference(QFont::PreferNoHinting);
        return iconFont;
    }();
    font.setPixelSize(fontSize);
    return &font;
}

/**
 * @brief 获取文本字体
 * @param fontSize 字体像素大小
 * @return QFont* 文本字体指针（静态缓存）
 *
 * 使用系统微软雅黑字体，配置抗锯齿渲染。
 * 返回静态缓存实例，避免重复创建字体对象。
 */
QFont* Util::getTextFont(const int& fontSize)
{
    static QFont font = []() {
        QFont font("Microsoft YaHei");
        font.setStyleStrategy(QFont::PreferAntialias);
        font.setHintingPreference(QFont::PreferNoHinting);
        return font;
    }();
    font.setPixelSize(fontSize);
    return &font;
}

/**
 * @brief 截取屏幕区域
 * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param w 截图宽度
 * @param h 截图高度
 * @return QImage 截图图像
 *
 * 使用Windows GDI截取指定屏幕区域，返回ARGB格式图像。
 * 支持多显示器环境，自动处理虚拟屏幕坐标。
 * 返回的图像已预乘alpha通道。
 */
QImage Util::printScreen(const int& x, const int& y, const int& w, const int& h)
{
    HDC hScreen = GetDC(NULL);              // 获取屏幕DC
    HDC hDC = CreateCompatibleDC(hScreen);  // 创建兼容DC
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreen, w, h);
    DeleteObject(SelectObject(hDC, hBitmap)); // 选入位图到DC

    // 执行位图复制
    BitBlt(hDC, 0, 0, w, h, hScreen, x, y, SRCCOPY);

    // 创建QImage并填充数据
    QImage img(w, h, QImage::Format_ARGB32_Premultiplied);
    BITMAPINFO bmi = { sizeof(BITMAPINFOHEADER), (long)w, 0 - (long)h, 1, 32, BI_RGB, (DWORD)w * 4 * h, 0, 0, 0, 0 };
    GetDIBits(hDC, hBitmap, 0, h, img.bits(), &bmi, DIB_RGB_COLORS);

    // 清理GDI资源
    DeleteDC(hDC);
    DeleteObject(hBitmap);
    ReleaseDC(NULL, hScreen);

    return img;
}

/**
 * @brief 检查坐标是否在屏幕范围内
 * @param x X坐标
 * @param y Y坐标
 * @return bool 是否在屏幕范围内
 *
 * 遍历所有连接的显示器，检查指定坐标是否在任何屏幕几何范围内。
 * 用于验证截图区域的有效性。
 */
bool Util::posInScreen(const int& x, const int& y)
{
    QList<QScreen*> screens = QGuiApplication::screens();
    for (QScreen* screen : screens) {
        if (screen->geometry().contains(x, y)) {
            return true;
        }
    }
    return false;
}

/**
 * @brief 获取坐标所在屏幕
 * @param x X坐标
 * @param y Y坐标
 * @return QScreen* 屏幕对象指针
 *
 * 返回包含指定坐标的屏幕对象，用于获取屏幕DPI、尺寸等属性。
 * 如果坐标不在任何屏幕范围内，返回nullptr。
 */
QScreen* Util::getScreen(const int& x, const int& y)
{
    QList<QScreen*> screens = QGuiApplication::screens();
    for (QScreen* screen : screens) {
        if (screen->geometry().contains(x, y)) {
            return screen;
        }
    }
    return nullptr;
}

/**
 * @brief 设置剪贴板文本
 * @param text 要设置的文本内容
 *
 * 将Unicode文本复制到系统剪贴板，支持所有语言字符。
 * 失败时显示错误消息框。
 */
void Util::setClipboardText(const std::wstring& text)
{
    if (!OpenClipboard(NULL)) {
        QMessageBox::warning(nullptr, "Error", "Failed to open clipboard.");
        return;
    }

    EmptyClipboard();

    size_t len = (text.size() + 1) * sizeof(wchar_t);
    HANDLE copyHandle = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, len);
    if (copyHandle == NULL) {
        QMessageBox::warning(nullptr, "Error", "Failed to alloc clipboard memory.");
        CloseClipboard();
        return;
    }

    // 复制文本到全局内存
    wchar_t* copyData = reinterpret_cast<wchar_t*>(GlobalLock(copyHandle));
    if (copyData) {
        memcpy(copyData, text.data(), len);
    }
    GlobalUnlock(copyHandle);

    SetClipboardData(CF_UNICODETEXT, copyHandle);
    CloseClipboard();
}

/**
 * @brief 复制颜色值到剪贴板
 * @param key 颜色格式类型
 * 0: RGB格式 "R,G,B"
 * 1: HEX格式 "#RRGGBB"
 * 2: CMYK格式 "C,M,Y,K"
 *
 * 获取当前鼠标位置的颜色值，按指定格式复制到剪贴板。
 * 使用Windows GDI获取像素颜色，支持所有颜色空间转换。
 */
void Util::copyColor(const int& key)
{
    std::wstring tarStr;
    HDC hdcScreen = GetDC(NULL);
    POINT pos;
    GetCursorPos(&pos);

    // 获取当前鼠标位置的颜色
    COLORREF colorNative = GetPixel(hdcScreen, pos.x, pos.y);
    ReleaseDC(NULL, hdcScreen);

    int r = GetRValue(colorNative);
    int g = GetGValue(colorNative);
    int b = GetBValue(colorNative);

    switch (key) {
    case 0: // RGB格式
        tarStr = QString("%1,%2,%3").arg(r).arg(g).arg(b).toStdWString();
        break;
    case 1: // HEX格式
        tarStr = QString("#%1%2%3")
            .arg(r, 2, 16, QLatin1Char('0'))
            .arg(g, 2, 16, QLatin1Char('0'))
            .arg(b, 2, 16, QLatin1Char('0'))
            .toUpper()
            .toStdWString();
        break;
    case 2: // CMYK格式（近似转换）
        QColor color(r, g, b);
        tarStr = QString("%1,%2,%3,%4")
            .arg(color.cyan())
            .arg(color.magenta())
            .arg(color.yellow())
            .arg(color.black())
            .toStdWString();
        break;
    }

    setClipboardText(tarStr);
}

/**
 * @brief 保存图像到文件
 * @param img 要保存的图像
 * @return bool 保存是否成功
 *
 * 根据用户配置保存图像，支持：
 * - 自定义保存路径
 * - 文件对话框选择路径
 * - 图像压缩和缩放
 * - 自动生成带时间戳的文件名
 *
 * 如果用户未指定路径，显示文件对话框让用户选择。
 */
bool Util::saveToFile(const QImage& img)
{
    auto savePath = App::getSavePath();
    auto [compressQuality, compressSize] = App::getCompressVal();

    // 如果指定了完整文件路径
    if (!savePath.isEmpty() && savePath.toUpper().endsWith(".PNG")) {
        QImage image = (compressSize != 100) 
            ? img.scaled(img.width() * compressSize / 100, 
                         img.height() * compressSize / 100,
                         Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
            : img;
        return image.save(savePath, "PNG", compressQuality);
    }

    // 生成带时间戳的文件名
    auto fileName = "Img" + QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz") + ".png";

    QString filePath;
    if (savePath.isEmpty()) {
        // 显示文件保存对话框
        QFileDialog dialog(nullptr, Lang::get("saveFile"));
        dialog.setAcceptMode(QFileDialog::AcceptSave);
        dialog.setNameFilter("ScreenCapture (*.png)");
        dialog.setDefaultSuffix("png");
        dialog.setAttribute(Qt::WA_QuitOnClose, false);
        dialog.setDirectory(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation));
        dialog.selectFile(fileName);

        if (dialog.exec() != QDialog::Accepted) {
            return false; // 用户取消
        }
        filePath = dialog.selectedFiles().first();
    } else {
        filePath = QDir::cleanPath(savePath + QDir::separator() + fileName);
    }

    // 应用缩放和压缩
    QImage image = (compressSize != 100)
        ? img.scaled(img.width() * compressSize / 100,
                     img.height() * compressSize / 100,
                     Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
        : img;

    return image.save(filePath, "PNG", compressQuality);
}

/**
 * @brief 复制图像到剪贴板
 * @param image 要复制的图像
 *
 * 将图像复制到系统剪贴板，支持透明通道。
 * 自动应用用户配置的缩放设置，使用Windows CF_BITMAP格式。
 */
void Util::imgToClipboard(const QImage& image)
{
    auto [compressQuality, compressSize] = App::getCompressVal();

    // 应用缩放设置
    QImage img = (compressSize != 100)
        ? image.scaled(image.width() * compressSize / 100,
                       image.height() * compressSize / 100,
                       Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
        : image;

    int width = img.width();
    int height = img.height();

    // 创建Windows兼容位图
    HDC screenDC = GetDC(nullptr);
    HDC memoryDC = CreateCompatibleDC(screenDC);
    HBITMAP hBitmap = CreateCompatibleBitmap(screenDC, width, height);
    DeleteObject(SelectObject(memoryDC, hBitmap));

    // 设置位图数据
    BITMAPINFO bmi = { sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB,
                       static_cast<DWORD>(width * 4 * height), 0, 0, 0, 0 };
    SetDIBitsToDevice(memoryDC, 0, 0, width, height, 0, 0, 0, height,
                      img.bits(), &bmi, DIB_RGB_COLORS);

    // 复制到剪贴板
    if (!OpenClipboard(nullptr)) {
        QMessageBox::warning(nullptr, "Error", "Failed to open clipboard when save to clipboard.");
        return;
    }

    EmptyClipboard();
    SetClipboardData(CF_BITMAP, hBitmap);
    CloseClipboard();

    // 清理资源
    ReleaseDC(nullptr, screenDC);
    DeleteDC(memoryDC);
    DeleteObject(hBitmap);
}

/**
 * @brief 检查路径是否为图像文件
 * @param path 文件路径
 * @return bool 是否为支持的图像格式
 *
 * 检查文件扩展名是否为支持的图像格式：png、jpg、jpeg、bmp。
 * 同时验证文件是否存在且为普通文件。
 */
bool Util::isImagePath(const QString& path)
{
    QFileInfo fileInfo(path);
    if (!fileInfo.isFile()) {
        return false;
    }

    QString suffix = fileInfo.suffix().toLower();
    return (suffix == "png" || suffix == "jpg" || suffix == "jpeg" || suffix == "bmp");
}