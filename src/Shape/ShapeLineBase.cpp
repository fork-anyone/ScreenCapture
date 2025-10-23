/**
 * @file ShapeLineBase.cpp
 * @brief 线条基类实现文件
 *
 * 实现线条基类的绘制、交互控制和路径管理逻辑。
 * 提供线条创建、拖拽调整、笔触样式控制等核心功能。
 */

#include <qpainter.h>
#include <QTransform>
#include <numbers>

#include "ShapeLineBase.h"
#include "../App/App.h"
#include "../Tool/ToolSub.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"

ShapeLineBase::ShapeLineBase(QObject* parent) : ShapeBase(parent)
{
    auto win = (WinBase*)(parent);
    strokeWidth = win->toolSub->getStrokeWidth();
    stroker.setWidth(strokeWidth);
    stroker.setCapStyle(Qt::RoundCap);
    stroker.setJoinStyle(Qt::RoundJoin);
    prepareDraggers(2);
}

ShapeLineBase::~ShapeLineBase()
{
}

/**
 * @brief 绘制控制点
 * @param painter Qt绘图对象
 *
 * 绘制线条的起点和终点控制点矩形。
 */
void ShapeLineBase::paintDragger(QPainter* painter)
{
    if (state != ShapeState::ready) return;
    QPen pen;
    pen.setColor(Qt::black);
    pen.setWidth(1);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(pen);
    painter->drawRect(draggers[0]);
    painter->drawRect(draggers[1]);
}

/**
 * @brief 处理鼠标移动事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 检测鼠标悬停在控制点或线条上，更新光标样式。
 */
bool ShapeLineBase::mouseMove(QMouseEvent* event)
{
    if (state != ShapeState::ready) return false; //!isStraight ||
    auto pos = event->pos();
    hoverDraggerIndex = -1;
    if (draggers[0].contains(pos)) {
        hoverDraggerIndex = 0;
    }
    else if (draggers[1].contains(pos)) {
        hoverDraggerIndex = 1;
    }
    else if(pathStroker.contains(pos)){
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
 * 开始创建线条或进入调整模式，记录起始位置。
 */
bool ShapeLineBase::mousePress(QMouseEvent* event)
{
    if (state == ShapeState::temp) {
        pressPos = event->position();
        isStraight = event->modifiers() & Qt::ShiftModifier;
        state = (ShapeState)((int)ShapeState::sizing0 + 1);
        path.moveTo(pressPos);
        return true;
    }
    else if (hoverDraggerIndex >= 0) {
        if (state == ShapeState::ready) {
            auto win = (WinBase*)parent();
            win->canvas->removeShapeFromBoard(this);
        }
        pressPos = event->position();
        state = (ShapeState)((int)ShapeState::sizing0 + hoverDraggerIndex);
        if (hoverDraggerIndex == 0) {
            pathStart.moveTo(pressPos);
        }
        return true;
    }
    return false;
}

/**
 * @brief 处理鼠标释放事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 完成线条创建或调整，更新控制点和描边路径。
 */
bool ShapeLineBase::mouseRelease(QMouseEvent* event)
{
    if (state < ShapeState::sizing0) return false;
    if (path.isEmpty()) {
        return false;
    }
    if (state == ShapeState::sizing0) {
        QPainterPath tempPath;
        auto ele = pathStart.elementAt(pathStart.elementCount() - 1);
        tempPath.moveTo(ele.x, ele.y);
        for (int i = pathStart.elementCount() - 2; i >= 0; --i)
        {
            auto ele = pathStart.elementAt(i);
            tempPath.lineTo(ele.x, ele.y);
        }
        pathStart.clear();
        for (int i = 0; i < path.elementCount(); i++)
        {
            auto ele = path.elementAt(i);
            tempPath.lineTo(ele.x, ele.y);
        }
        path = tempPath;
    }
    auto startPos = path.elementAt(0);
    auto endPos = path.elementAt(path.elementCount()-1);
    auto half{ draggerSize / 2 };
    draggers[0].setRect(startPos.x - half, startPos.y - half, draggerSize, draggerSize);
    draggers[1].setRect(endPos.x - half, endPos.y - half, draggerSize, draggerSize);
    pathStroker = stroker.createStroke(path);
    state = ShapeState::ready;
    auto win = (WinBase*)parent();
    win->canvas->setHoverShape(this);
    return true;
}

/**
 * @brief 处理鼠标拖拽事件
 * @param event 鼠标事件对象
 *
 * 根据当前状态实时更新线条路径，支持直线和自由曲线模式。
 */
void ShapeLineBase::mouseDrag(QMouseEvent* event)
{
    if (state == ShapeState::ready) return;
    auto pos = event->position();
    if (isStraight) {
        if (state == ShapeState::sizing0) {
            path.setElementPositionAt(0, pos.x(), pos.y());
        }
        else if (state == ShapeState::sizing1) {
            if (path.elementCount() < 2) {
                path.lineTo(pos);
            }
            else {
                path.setElementPositionAt(1, pos.x(), pos.y());
            }            
        }
        else if (state == ShapeState::moving) {
            auto span = pos - pressPos;
            auto startPos = path.elementAt(0);
            auto endPos = path.elementAt(1);
            path.setElementPositionAt(0, startPos.x+span.x(), startPos.y+span.y());
            path.setElementPositionAt(1, endPos.x+span.x(), endPos.y+span.y());
            pressPos = pos;
        }
    }
    else {
        if (state == ShapeState::sizing0) {
            pathStart.lineTo(pos);
        }
        else if (state == ShapeState::sizing1) {
            path.lineTo(pos);
        }
        else {
            auto span = pos - pressPos;
            path.translate(span);
            pressPos = pos;
        }
    }
    auto win = (WinBase*)parent();
    win->update();
}