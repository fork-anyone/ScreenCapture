/**
 * @file CutMask.cpp
 * @brief CutMask 类的实现
 * @details 实现窗口枚举、遮罩绘制、区域调整逻辑
 */

#include <QWindow>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <QApplication>
#include <QTimer>
#include <QPainterPath>

#include "CutMask.h"
#include "WinFull.h"
#include "../App/Util.h"
#include "../Tool/ToolMain.h"
#include "../Tool/ToolSub.h"
#include "PixelInfo.h"

/**
 * @brief 构造函数
 * @param parent 父对象指针，通常为 WinFull
 */
CutMask::CutMask(QObject* parent) : QObject(parent)
{
    initWinRect();  // 初始化当前所有可见窗口矩形
}

/**
 * @brief 析构函数
 */
CutMask::~CutMask()
{
}

/**
 * @brief 初始化所有可见窗口矩形列表
 * @details 通过 Windows API 枚举当前屏幕上所有可见窗口，
 * 计算其边界矩形，并存储到 rectWins 列表中，用于快速识别窗口。
 */
void CutMask::initWinRect()
{
    rectWins.clear();
    hwnds.clear();

    EnumWindows([](HWND hwnd, LPARAM lparam) -> BOOL {
        if (!hwnd) return TRUE;
        if (!IsWindowVisible(hwnd)) return TRUE;
        if (IsIconic(hwnd)) return TRUE;
        if (GetWindowTextLength(hwnd) < 1) return TRUE;

        RECT rect;
        DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(RECT));

        // 过滤掉过小的窗口
        if (rect.right - rect.left <= 6 || rect.bottom - rect.top <= 6) {
            return TRUE;
        }

        auto self = reinterpret_cast<CutMask*>(lparam);
        auto win = reinterpret_cast<WinFull*>(self->parent());

        // 裁剪超出屏幕的部分
        if (rect.left < win->x) rect.left = win->x;
        if (rect.top < win->y) rect.top = win->y;
        if (rect.right > win->x + win->w) rect.right = win->x + win->w;
        if (rect.bottom > win->y + win->h) rect.bottom = win->y + win->h;

        // 转换为相对于截图窗口的坐标
        auto dpr = win->devicePixelRatio();
        QRect r;
        r.setCoords(
            (rect.left - win->x) / dpr,
            (rect.top - win->y) / dpr,
            (rect.right - win->x) / dpr,
            (rect.bottom - win->y) / dpr
        );

        self->rectWins.append(r);
        self->hwnds.append(hwnd);
        return TRUE;
    }, reinterpret_cast<LPARAM>(this));
}

/**
 * @brief 鼠标按下事件处理
 * @param event 鼠标事件对象
 */
void CutMask::mousePress(QMouseEvent* event)
{
    auto win = reinterpret_cast<WinFull*>(parent());
    posPress = event->pos();
    changeRectMask(posPress);
}

/**
 * @brief 鼠标拖拽事件处理
 * @param event 鼠标事件对象
 */
void CutMask::mouseDrag(QMouseEvent* event)
{
    auto pos = event->pos();
    auto win = reinterpret_cast<WinFull*>(parent());

    if (win->state == State::start) {
        if (pos == posPress) return;

        rectMask.setCoords(posPress.x(), posPress.y(), pos.x(), pos.y());
        rectMask = rectMask.normalized();
    } else if (win->state == State::tool) {
        if (mouseState == 0) {
            moveMaskRect(pos);
        } else {
            changeRectMask(pos);
        }
    }

    win->update();
}

/**
 * @brief 鼠标移动事件处理
 * @param event 鼠标事件对象
 */
void CutMask::mouseMove(QMouseEvent* event)
{
    auto pos = event->pos();
    auto win = reinterpret_cast<WinFull*>(parent());

    if (win->state == State::start) {
        // 自动识别窗口
        for (const auto& rect : rectWins) {
            if (rect.contains(pos)) {
                if (rectMask == rect) return;
                rectMask = rect;
                win->update();
                return;
            }
        }
    } else if (win->state <= State::tool) {
        changeMouseState(pos.x(), pos.y());
    }
}

/**
 * @brief 移动截图区域
 * @param pos 当前鼠标位置
 */
void CutMask::moveMaskRect(const QPoint& pos)
{
    auto span = pos - posPress;
    posPress = pos;

    auto target = rectMask.topLeft() + span;
    auto win = reinterpret_cast<WinFull*>(parent());

    // 边界检测与修正
    if (target.x() < 0) target.setX(0);
    if (target.y() < 0) target.setY(0);

    if (target.x() + rectMask.width() > win->width()) {
        target.setX(win->width() - rectMask.width());
    }
    if (target.y() + rectMask.height() > win->height()) {
        target.setY(win->height() - rectMask.height());
    }

    rectMask.moveTo(target);
}

/**
 * @brief 绘制遮罩与区域信息
 * @param p Qt 绘图对象
 */
void CutMask::paint(QPainter& p)
{
    auto win = reinterpret_cast<WinFull*>(parent());

    // 绘制半透明遮罩
    p.setBrush(QColor(0, 0, 0, 120));
    QColor borderColor(22, 118, 255);
    p.setPen(QPen(QBrush(borderColor), maskStroke));

    QPainterPath path;
    path.addRect(-1, -1, win->w + 1, win->h + 1);
    path.addRect(rectMask);
    p.drawPath(path);

    // 绘制当前截图区域信息文本
    auto text = QString("X:%1 Y:%2 R:%3 B:%4 W:%5 H:%6")
                    .arg(rectMask.x()).arg(rectMask.y())
                    .arg(rectMask.right()).arg(rectMask.bottom())
                    .arg(rectMask.width()).arg(rectMask.height());

    auto font = Util::getTextFont(10);
    QFontMetrics fm(*font);
    p.setFont(*font);

    int w = fm.horizontalAdvance(text);
    QRect rect;
    if (rectMask.y() - 25 >= 0) {
        rect = QRect(rectMask.x(), rectMask.y() - 25, w + 14, 22);
    } else {
        rect = QRect(rectMask.x() + 2, rectMask.y() + 2, w + 14, 22);
    }

    p.setBrush(QColor(0, 0, 0, 120));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(rect, 3, 3);

    p.setPen(QPen(QBrush(Qt::white), 1));
    p.setBrush(Qt::NoBrush);
    p.drawText(rect, Qt::AlignCenter, text);
}

/**
 * @brief 根据鼠标位置调整截图区域
 * @param pos 鼠标位置
 */
void CutMask::changeRectMask(const QPoint& pos)
{
    switch (mouseState) {
    case 1: rectMask.setTopLeft(pos); break;
    case 2: rectMask.setTop(pos.y()); break;
    case 3: rectMask.setTopRight(pos); break;
    case 4: rectMask.setRight(pos.x()); break;
    case 5: rectMask.setBottomRight(pos); break;
    case 6: rectMask.setBottom(pos.y()); break;
    case 7: rectMask.setBottomLeft(pos); break;
    case 8: rectMask.setLeft(pos.x()); break;
    default: break;
    }

    auto win = reinterpret_cast<WinFull*>(parent());
    win->update();
}

/**
 * @brief 根据坐标更新鼠标状态（边缘/角落调整）
 * @param x 横坐标
 * @param y 纵坐标
 */
void CutMask::changeMouseState(const int& x, const int& y)
{
    auto left = rectMask.left(), top = rectMask.top();
    auto right = rectMask.right(), bottom = rectMask.bottom();
    auto win = reinterpret_cast<WinFull*>(parent());

    // 根据坐标位置设置鼠标状态和光标形状
    if (x > left + 1 && y > top + 1 && x < right - 1 && y < bottom - 1) {
        win->setCursor(Qt::SizeAllCursor);
        mouseState = 0;
    } else if (x <= left && y <= top) {
        win->setCursor(Qt::SizeFDiagCursor);
        mouseState = 1;
    } else if (x >= left && x <= right && y <= top) {
        win->setCursor(Qt::SizeVerCursor);
        mouseState = 2;
    } else if (x >= right && y <= top) {
        win->setCursor(Qt::SizeBDiagCursor);
        mouseState = 3;
    } else if (x >= right && y >= top && y <= bottom) {
        win->setCursor(Qt::SizeHorCursor);
        mouseState = 4;
    } else if (x >= right && y >= bottom) {
        win->setCursor(Qt::SizeFDiagCursor);
        mouseState = 5;
    } else if (x >= left && x <= right && y >= bottom) {
        win->setCursor(Qt::SizeVerCursor);
        mouseState = 6;
    } else if (x <= left && y >= bottom) {
        win->setCursor(Qt::SizeBDiagCursor);
        mouseState = 7;
    } else if (x <= left && y >= top && y <= bottom) {
        win->setCursor(Qt::SizeHorCursor);
        mouseState = 8;
    }
}

/**
 * @brief 根据坐标获取窗口句柄
 * @param pos 屏幕坐标
 * @return 对应窗口的 HWND，若无匹配返回 NULL
 */
HWND CutMask::getHwndByPos(const QPoint& pos)
{
    for (int i = 0; i < rectWins.size(); ++i) {
        if (rectWins[i].contains(pos)) {
            return hwnds[i];
        }
    }
    return NULL;
}