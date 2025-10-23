/**
 * @file ShapeArrow.cpp
 * @brief 箭头图形实现文件
 *
 * 实现箭头图形的绘制、交互控制和形状计算逻辑。
 * 提供箭头创建、拖拽调整、方向计算等核心功能。
 */

#include <qpainter.h>
#include <QTransform>

#include "ShapeArrow.h"
#include "../App/App.h"
#include "../Tool/ToolSub.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"

ShapeArrow::ShapeArrow(QObject* parent) : ShapeBase(parent)
{
    auto win = (WinBase*)parent;
    isFill = win->toolSub->getSelectState("arrowFill");
    color = win->toolSub->getColor();
    arrowSize = win->toolSub->getStrokeWidth();
}

ShapeArrow::~ShapeArrow()
{
}

/**
 * @brief 重置控制点
 *
 * 根据当前箭头形状重新计算和设置控制点位置。
 * 控制点位于起点和终点，用于调整箭头方向和长度。
 */
void ShapeArrow::resetDragger()
{
    prepareDraggers(2);
    auto half{ draggerSize / 2 };    
    draggers[0].setRect(shape[0].x() - half, shape[0].y() - half, draggerSize, draggerSize);
    draggers[1].setRect(shape[3].x() - half, shape[3].y() - half, draggerSize, draggerSize);
}

/**
 * @brief 重置箭头形状
 *
 * 根据起点和终点重新计算箭头路径，包括直线段和箭头头部三角形。
 * 通过几何计算确定箭头大小和方向。
 */
void ShapeArrow::resetShape()
{
    QLineF line(startPos, endPos);
    qreal length = line.length();
    auto angle = line.angle();
    qreal v1{ (qreal)arrowSize / 4.f };
    qreal v2{ (qreal)arrowSize / 3.f*2.f };
    shape.clear();
    shape.append(QPointF(0, 0));
    shape.append(QPointF(length - arrowSize, -v1));
    shape.append(QPointF(length - arrowSize - v1, -v2));
    shape.append(QPointF(length, 0));
    shape.append(QPointF(length - arrowSize - v1, v2));
    shape.append(QPointF(length - arrowSize, v1));
    shape.append(QPointF(0, 0));
    QTransform transform;
    transform.translate(startPos.x(), startPos.y());
    transform.rotate(-angle);
    shape = transform.map(shape);
}

/**
 * @brief 绘制箭头
 * @param painter Qt绘图对象
 *
 * 根据填充模式绘制箭头，支持填充和边框两种样式。
 */
void ShapeArrow::paint(QPainter* painter)
{
    if (isFill) {
        painter->setBrush(QBrush(color));
        painter->setPen(Qt::NoPen);
    }
    else {
        painter->setPen(QPen(QBrush(color), 1));
        painter->setBrush(Qt::NoBrush);
    }
    painter->drawPolygon(shape);
}

/**
 * @brief 绘制控制点
 * @param painter Qt绘图对象
 *
 * 在编辑模式下绘制起点和终点的控制点矩形。
 */
void ShapeArrow::paintDragger(QPainter* painter)
{
    if (state != ShapeState::ready) return;
    painter->setPen(QPen(QBrush(QColor(0, 0, 0)), 1));
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(draggers[0]);
    painter->drawRect(draggers[1]);
}

/**
 * @brief 处理鼠标移动事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 检测悬停在控制点或箭头本体上，更新光标样式。
 */
bool ShapeArrow::mouseMove(QMouseEvent* event)
{
    if (state != ShapeState::ready) return false;
    auto pos = event->pos();
    hoverDraggerIndex = -1;
    if (draggers[0].contains(pos)) {
        hoverDraggerIndex = 0;
    }
    else if (draggers[1].contains(pos)) {
        hoverDraggerIndex = 1;
    } 
    else if (shape.containsPoint(event->pos(), Qt::WindingFill)) {
        hoverDraggerIndex = 8;
    }
    auto win = (WinBase*)parent();
    if (hoverDraggerIndex > -1) {
        win->canvas->setHoverShape(this);
        win->setCursor(Qt::SizeAllCursor);
        return true;
    }
    else {
        return false;
    }
}

/**
 * @brief 处理鼠标按下事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 开始创建箭头或进入调整模式，记录起始位置。
 */
bool ShapeArrow::mousePress(QMouseEvent* event)
{
    if (state == ShapeState::temp) {
        startPos = event->position();
        state = (ShapeState)((int)ShapeState::sizing0 + 1);
        return true;
    }
    else if(hoverDraggerIndex >= 0) {
        if (state == ShapeState::ready) {
            auto win = (WinBase*)parent();
            win->canvas->removeShapeFromBoard(this);
        }
        pressPos = event->position();
        state = (ShapeState)((int)ShapeState::sizing0 + hoverDraggerIndex);
        return true;
    }
    return false;
}

/**
 * @brief 处理鼠标释放事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 完成箭头创建或调整，更新控制点并重置状态。
 */
bool ShapeArrow::mouseRelease(QMouseEvent* event)
{
    if (shape.isEmpty()) { //鼠标按下，没有拖拽，随即释放
        return false;
    }
    if (state >= ShapeState::sizing0) {
        resetDragger();
        state = ShapeState::ready;
        auto win = (WinBase*)parent();
        win->canvas->setHoverShape(this);
        return true;
    }
    return false;
}

/**
 * @brief 处理鼠标拖拽事件
 * @param event 鼠标事件对象
 *
 * 根据当前状态实时更新箭头起点、终点或整体位置。
 */
void ShapeArrow::mouseDrag(QMouseEvent* event)
{
    if (state == ShapeState::ready) return;
    if (state == ShapeState::sizing0) {
        startPos = event->pos();
        resetShape();
    }
    else if (state == ShapeState::sizing1) {
        endPos = event->pos();
        resetShape();
    }
    else if (state == ShapeState::moving) {
        auto pos = event->pos();
        auto span = pos - pressPos;
        shape.translate(span);
        startPos = shape[0];
        endPos = shape[3];
        pressPos = pos;
    }
    auto win = (WinBase*)parent();
    win->update();
}