/**
 * @file StrokeCtrl.cpp
 * @brief 线宽滑块控件实现
 *
 * 实现自定义水平滑块，包括圆形滑柄、悬停提示、滚轮与拖拽支持。
 */

#include <QPainter>
#include <QWheelEvent>
#include <QToolTip>
#include <QMouseEvent>
#include "../App/App.h"
#include "../App/State.h"
#include "../Win/WinBase.h"
#include "StrokeCtrl.h"
#include "ToolSub.h"

/**
 * @brief 构造函数
 * @param min    最小值
 * @param max    最大值
 * @param val    初始值
 * @param parent 父窗口指针
 *
 * 设置滑块范围、固定尺寸、事件过滤及样式。
 */
StrokeCtrl::StrokeCtrl(int min, int max, int val, QWidget* parent)
    : QSlider(Qt::Horizontal, parent)
{
    setAttribute(Qt::WA_NoSystemBackground); // 无系统背景
    setAttribute(Qt::WA_Hover);            // 启用悬停
    setMouseTracking(true);                // 跟踪鼠标
    setFixedSize(84, 28);                  // 固定尺寸
    setFocusPolicy(Qt::NoFocus);           // 不接受键盘焦点
    setMinimum(min);
    setMaximum(max);
    setValue(val);
}

/**
 * @brief 析构函数
 */
StrokeCtrl::~StrokeCtrl()
{
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 绘制灰色水平轨道及圆形滑柄。禁用状态下滑柄变灰。
 */
void StrokeCtrl::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(Qt::gray);

    const int y = height() / 2;
    painter.drawLine(4, y, width() - 8, y); // 水平轨道

    const qreal x = getSliderXPos();
    const QRect rect(x, y - 4, 8, 8);

    painter.setPen(Qt::NoPen);
    painter.setBrush(isEnabled() ? QColor(120, 120, 120) : QColor(220, 220, 220));
    painter.drawEllipse(rect);              // 圆形滑柄
}

/**
 * @brief 滚轮事件
 * @param event 滚轮事件对象
 *
 * 每次滚轮 ±1 微调，并即时更新提示。
 */
void StrokeCtrl::wheelEvent(QWheelEvent* event)
{
    const int delta = event->angleDelta().y() > 0 ? 1 : -1;
    setValue(value() + delta);
    setTip();
    event->accept();
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件对象
 *
 * 左键点击立即定位滑柄，右键退出程序（调试）。
 */
void StrokeCtrl::mousePressEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        setPosByMouse(event->pos());
        event->accept();
    }
    else {
        qApp->exit(2);  // 右键调试退出
    }
}

/**
 * @brief 鼠标移动事件
 * @param event 鼠标事件对象
 *
 * 拖拽时实时更新滑柄位置并显示当前值提示。
 */
void StrokeCtrl::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        setPosByMouse(event->pos());
    }

    QToolTip::showText(event->globalPosition().toPoint(),
                       tipInfo + QString::number(value()),
                       this);
    event->ignore();
}

/**
 * @brief 根据鼠标坐标更新滑块值
 * @param pos 鼠标在控件内的坐标
 *
 * 将 X 坐标映射到最小值与最大值之间，并确保边界。
 */
void StrokeCtrl::setPosByMouse(const QPoint& pos)
{
    qreal val = static_cast<qreal>(pos.x()) / (width() - 6.0) * maximum();
    val = qBound<qreal>(minimum(), val, maximum());
    setValue(val);
    setTip();
}

/**
 * @brief 计算滑柄中心 X 坐标
 * @return 当前值对应的像素坐标
 *
 * 根据当前值线性映射到控件宽度。
 */
qreal StrokeCtrl::getSliderXPos()
{
    const qreal val   = static_cast<qreal>(value());
    const qreal max   = static_cast<qreal>(maximum());
    const qreal min   = static_cast<qreal>(minimum());

    if (val == min) return 1.0;

    return (val - min) / (max - min) * (width() - 12.0) + 1.0;
}

/**
 * @brief 显示当前值的悬停提示
 *
 * 在滑柄上方显示多语言提示，附带当前数值。
 */
void StrokeCtrl::setTip()
{
    const qreal x = getSliderXPos() - 10;
    const QPoint pos = mapToGlobal(QPoint(static_cast<int>(x), -30));
    QToolTip::showText(pos, tipInfo + QString::number(value()), this);
}