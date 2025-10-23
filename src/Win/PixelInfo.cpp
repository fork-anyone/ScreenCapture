/**
 * @file PixelInfo.cpp
 * @brief PixelInfo 类的实现
 * @details 实现像素信息悬浮窗的创建、坐标跟随、颜色提取与绘制
 */

#include <QMouseEvent>
#include <QWindow>
#include <QPainter>
#include <QScreen>
#include <QPainterPath>
#include <QFontDatabase>
#include <Windows.h>

#include "WinFull.h"
#include "PixelInfo.h"
#include "Canvas.h"
#include "App/Util.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针，通常传入 WinFull
 */
PixelInfo::PixelInfo(QWidget* parent) : QWidget(parent)
{
    setAutoFillBackground(false);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_QuitOnClose, false);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    setFixedSize(180, 170);
    setFocusPolicy(Qt::NoFocus);

    // 设置窗口穿透，不影响鼠标事件
    HWND hwnd = reinterpret_cast<HWND>(winId());
    LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
    SetWindowLong(hwnd, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
}

/**
 * @brief 析构函数
 */
PixelInfo::~PixelInfo()
{
}

/**
 * @brief 处理鼠标移动，更新悬浮窗位置与内容
 * @param nativePos 当前鼠标在原始截图中的逻辑坐标
 */
void PixelInfo::mouseMove(const QPoint& nativePos)
{
    QPoint pos = QCursor::pos();
    int span = 10;

    // 智能避开屏幕边缘，确保悬浮窗完整可见
    if (Util::posInScreen(pos.x() + width() + span, pos.y() + height() + span)) {
        move(pos.x() + span, pos.y() + span);
    } else if (Util::posInScreen(pos.x() - width() - span, pos.y() + height() + span)) {
        move(pos.x() - span - width(), pos.y() + span);
    } else if (Util::posInScreen(pos.x() + width() + span, pos.y() - height() - span)) {
        move(pos.x() + span, pos.y() - height() - span);
    } else if (Util::posInScreen(pos.x() - width() - span, pos.y() - height() - span)) {
        move(pos.x() - span - width(), pos.y() - height() - span);
    }

    this->nativePos = nativePos;
    update();
    if (!isVisible()) show();
}

/**
 * @brief 绘制悬浮窗内容
 * @param event 绘图事件
 */
void PixelInfo::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 黑色半透明背景
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 168));
    painter.drawRect(rect());

    // 放大后的图像预览（5倍放大）
    auto win = reinterpret_cast<WinFull*>(parent());
    auto dpr = win->devicePixelRatio();
    QImage img = win->canvas->imgBg.copy(
        nativePos.x() * dpr - 20,
        nativePos.y() * dpr - 10,
        36, 20
    );
    painter.drawImage(QRect(0, 0, 180, 100), img);

    // 十字架准星
    QPainterPath path;
    path.addRect(QRect(0, 46, 180, 8));
    path.addRect(QRect(86, 0, 8, 100));
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(22, 119, 255, 110));
    painter.drawPath(path);

    // 颜色与坐标信息文本
    painter.setBrush(Qt::NoBrush);
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPointSizeF(7.0);
    painter.setFont(font);

    QColor tarColor = img.pixelColor(img.rect().center());
    painter.drawText(QPoint(8, 114), QString("HEX (Ctrl+H) : %1").arg(tarColor.name().toUpper()));
    painter.drawText(QPoint(8, 130), QString("RGB (Ctrl+R) : %1,%2,%3")
                                        .arg(tarColor.red()).arg(tarColor.green()).arg(tarColor.blue()));
    QColor cmyk = tarColor.toCmyk();
    painter.drawText(QPoint(8, 146), QString("CMYK (Ctrl+K) : %1,%2,%3,%4")
                                        .arg(cmyk.cyan()).arg(cmyk.magenta()).arg(cmyk.yellow()).arg(cmyk.black()));
    painter.drawText(QPoint(8, 162), QString("POS (Ctrl+P) : X:%1 Y:%2")
                                        .arg(nativePos.x()).arg(nativePos.y()));

    // 边框
    painter.setPen(QPen(QColor(0, 0, 0, 168), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(rect());
}

/**
 * @brief 窗口关闭事件，清理资源
 * @param event 关闭事件
 */
void PixelInfo::closeEvent(QCloseEvent* event)
{
    Q_UNUSED(event);
    auto win = reinterpret_cast<WinFull*>(parent());
    deleteLater();
    win->pixelInfo = nullptr;
}