/**
 * @file WinPinBtns.cpp
 * @brief WinPinBtns 类的实现
 * @details 实现钉图窗口顶部按钮控件的绘制与交互逻辑
 */

#include <QMouseEvent>
#include "App/Util.h"
#include "Tool/ToolMain.h"
#include "WinPinBtns.h"
#include "WinBase.h"
#include "WinPin.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针，通常为 WinPin
 */
WinPinBtns::WinPinBtns(QWidget* parent) : QWidget(parent)
{
    setFixedSize(66, 30);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setMouseTracking(true);
    setCursor(Qt::PointingHandCursor);

    // 定位到父窗口右上角
    int x = parent->width() - width();
    move(x, 0);
    show();
}

/**
 * @brief 析构函数
 */
WinPinBtns::~WinPinBtns()
{
}

/**
 * @brief 绘制事件：绘制两个按钮（工具/关闭）
 * @param event 绘图事件
 */
void WinPinBtns::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 120));
    p.drawRect(rect());

    QRect r1(0, 0, 33, 30);
    QRect r2(33, 0, 33, 30);

    auto font = Util::getIconFont(13);
    p.setFont(*font);

    // 高亮悬停按钮
    if (hoverIndex == 0) {
        p.setBrush(QColor(0, 0, 0, 220));
        p.drawRect(r1);
        p.setPen(QColor(255, 255, 255));
    } else if (hoverIndex == 1) {
        p.setBrush(QColor(0, 0, 0, 220));
        p.drawRect(r2);
        p.setPen(QColor(255, 255, 255));
    } else {
        p.setPen(QColor(255, 255, 255, 188));
    }

    p.setBrush(Qt::NoBrush);
    p.drawText(r1, Qt::AlignCenter, QChar(0xe601)); // 工具图标
    p.drawText(r2, Qt::AlignCenter, QChar(0xe6e7)); // 关闭图标
}

/**
 * @brief 鼠标按下事件：执行对应操作
 * @param event 鼠标事件
 */
void WinPinBtns::mousePressEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    auto winPin = reinterpret_cast<WinPin*>(parent());

    if (hoverIndex == 0) {
        winPin->resetTool(); // 切换工具栏
    } else if (hoverIndex == 1) {
        winPin->close();     // 关闭钉图
    }
}

/**
 * @brief 鼠标移动事件：更新悬停索引
 * @param event 鼠标事件
 */
void WinPinBtns::mouseMoveEvent(QMouseEvent* event)
{
    int tempIndex = -1;
    if (event->pos().x() < width() / 2) {
        tempIndex = 0;
    } else {
        tempIndex = 1;
    }

    if (tempIndex != hoverIndex) {
        hoverIndex = tempIndex;
        update();
    }
}

/**
 * @brief 鼠标释放事件（无操作）
 * @param event 鼠标事件
 */
void WinPinBtns::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
}

/**
 * @brief 鼠标离开事件：取消高亮
 * @param event 离开事件
 */
void WinPinBtns::leaveEvent(QEvent* event)
{
    Q_UNUSED(event);
    if (hoverIndex >= 0) {
        hoverIndex = -1;
        update();
    }
}