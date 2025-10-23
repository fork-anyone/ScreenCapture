/**
 * @file WinLongTip.cpp
 * @brief WinLongTip 类的实现
 * @details 实现长截图提示悬浮窗的绘制与位置更新
 */

#include <Windows.h>
#include <QPainter>
#include "App/Lang.h"
#include "App/Util.h"
#include "WinLongTip.h"
#include "WinLong.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针，通常为 WinLong
 */
WinLongTip::WinLongTip(QWidget* parent) : QMainWindow(parent)
{
    setAutoFillBackground(false);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_QuitOnClose, false);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    setFixedSize(60, 60);
    setFocusPolicy(Qt::NoFocus);

    HWND hwnd = reinterpret_cast<HWND>(winId());
    LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
    SetWindowLong(hwnd, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
}

/**
 * @brief 析构函数
 */
WinLongTip::~WinLongTip()
{
}

/**
 * @brief 更新悬浮窗位置
 * @param nativePos 当前鼠标逻辑坐标
 */
void WinLongTip::mouseMove(const QPoint& nativePos)
{
    Q_UNUSED(nativePos);
    QPoint pos = QCursor::pos();
    move(pos.x() - 30, pos.y() - 30);
}

/**
 * @brief 绘制事件：绘制圆形提示
 * @param event 绘图事件
 */
void WinLongTip::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // 绘制黑色半透明圆形背景
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 120));
    QRect r = rect();
    p.drawEllipse(r);

    // 绘制白色“start”文字
    p.setPen(QColor(255, 255, 255));
    p.setBrush(Qt::NoBrush);
    auto font = Util::getTextFont(16);
    p.setFont(*font);
    p.drawText(r, Qt::AlignCenter, Lang::get("start"));
}

/**
 * @brief 关闭事件：清理指针
 * @param event 关闭事件
 */
void WinLongTip::closeEvent(QCloseEvent* event)
{
    Q_UNUSED(event);
    auto win = reinterpret_cast<WinLong*>(parent());
    deleteLater();
    win->winLongTip = nullptr;
}