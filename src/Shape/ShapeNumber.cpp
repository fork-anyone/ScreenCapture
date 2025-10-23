/**
 * @file ShapeNumber.cpp
 * @brief 数字图形实现文件
 *
 * 实现数字图形的绘制、交互控制和编号管理逻辑。
 * 提供带指引线的数字标注功能，支持自动编号、方向调整和大小缩放。
 */

#include <qpainter.h>
#include <QTransform>
#include <numbers>

#include "ShapeNumber.h"
#include "../App/App.h"
#include "../Tool/ToolSub.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"

namespace {
    static int numVal{ 0 };
    static qreal defalutR{ 18.f };
}

ShapeNumber::ShapeNumber(QObject* parent) : ShapeBase(parent)
{
    auto win = (WinBase*)parent;
    prepareDraggers(3);
    isFill = win->toolSub->getSelectState("numberFill");
    color = win->toolSub->getColor();
    val = ++numVal;
    r = defalutR;
}

ShapeNumber::~ShapeNumber()
{
}

/**
 * @brief 重置全局数字计数器
 * @param num 新的起始数字
 *
 * 静态方法，用于重置所有数字图形的编号起始值。
 * 影响后续创建的数字图形的初始编号。
 */
void ShapeNumber::resetValBy(const int& num)
{
    numVal += num;
}

/**
 * @brief 重置数字形状
 *
 * 根据中心位置、半径和角度重新计算数字图形路径，
 * 包括圆形背景和指引线箭头。
 */
void ShapeNumber::resetShape()
{
    shape.clear();
    auto x1{ r * qCos(qDegreesToRadians(12.0)) }, y1{ -r * qSin(qDegreesToRadians(12.0)) };
    shape.moveTo(x1,y1);
    QRectF rect(-r, -r, 2 * r, 2 * r);
    shape.arcTo(rect, 12, 338);
    shape.lineTo(r+r/3, 0); //三角形箭头的高度为r/3
    shape.lineTo(x1, y1);
    QTransform transform;
    transform.translate(centerPos.x(), centerPos.y());
    transform.rotate(-angle);
    shape = transform.map(shape);
    sizePos = transform.map(QPointF(-r,0));
    arrowPos = transform.map(QPointF(r + r / 3, 0));
}

/**
 * @brief 重置控制点
 *
 * 根据当前数字形状重新计算控制点位置：
 * - 圆心位置控制点
 * - 箭头方向控制点
 * - 大小调整控制点
 */
void ShapeNumber::resetDraggers()
{
    auto half{ draggerSize / 2 };
    draggers[0].setRect(centerPos.x() - half, centerPos.y() - half, draggerSize, draggerSize);
    draggers[1].setRect(sizePos.x() - half, sizePos.y() - half, draggerSize, draggerSize);
    draggers[2].setRect(arrowPos.x() - half, arrowPos.y() - half, draggerSize, draggerSize);
}

/**
 * @brief 绘制数字
 * @param painter Qt绘图对象
 *
 * 绘制数字图形，包括圆形背景和数字文本显示。
 * 根据填充模式选择边框或填充样式。
 */
void ShapeNumber::paint(QPainter* painter)
{
    if (isFill) {
        painter->setBrush(QBrush(color));
        painter->setPen(Qt::NoPen);
        painter->drawPath(shape);
        painter->setPen(QColor(255, 255, 255));
    }
    else {
        painter->setPen(QPen(QBrush(color), 1));
        painter->setBrush(Qt::NoBrush);
        painter->drawPath(shape);
        painter->setPen(color);
    }
    QRectF rect(centerPos.x() - r, centerPos.y() - r, 2 * r, 2 * r);
    auto font = painter->font();
    font.setPointSizeF(r / 4 * 3);
    painter->setFont(font);
    painter->drawText(rect, Qt::AlignCenter, QString::number(val));
}

/**
 * @brief 绘制控制点
 * @param painter Qt绘图对象
 *
 * 绘制数字图形的控制点矩形，用于调整位置和方向。
 */
void ShapeNumber::paintDragger(QPainter* painter)
{
    if (state != ShapeState::ready) return;
    painter->setPen(QPen(QBrush(QColor(0, 0, 0)), 1));
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(draggers[0]);
    painter->drawRect(draggers[1]);
    painter->drawRect(draggers[2]);
}

/**
 * @brief 处理鼠标移动事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 检测鼠标悬停在控制点上，更新光标样式和悬停索引。
 */
bool ShapeNumber::mouseMove(QMouseEvent* event)
{
    if (state != ShapeState::ready) return false;
    auto pos = event->pos();
    hoverDraggerIndex = -1;
    if (draggers[0].contains(pos)) {
        hoverDraggerIndex = 8; //移动
    }
    else if(draggers[1].contains(pos)) {
        hoverDraggerIndex = 0; //改变大小
    }
    else if(draggers[2].contains(pos)) {
        hoverDraggerIndex = 1;
    }
    auto win = (WinBase*)parent();
    if (hoverDraggerIndex > -1) {
        win->canvas->setHoverShape(this);
        win->setCursor(Qt::SizeAllCursor);
        return true;
    }
    return false;
}

/**
 * @brief 处理鼠标按下事件
 * @param event 鼠标事件对象
 * @return bool 事件是否被处理
 *
 * 开始创建数字或进入调整模式，记录起始位置。
 */
bool ShapeNumber::mousePress(QMouseEvent* event)
{
    if (state == ShapeState::temp) {
        centerPos = event->position();
        pressPos = centerPos;
        state = ShapeState::moving;
        resetShape();
        auto win = (WinBase*)parent();
        win->update();
        return true;
    }
    else if (hoverDraggerIndex >= 0) {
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
 * 完成数字创建或调整，更新控制点和状态。
 */
bool ShapeNumber::mouseRelease(QMouseEvent* event)
{
    if (shape.isEmpty()) { //鼠标按下，没有拖拽，随即释放
        return false;
    }
    if (state >= ShapeState::sizing0) {
        resetDraggers();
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
 * 根据当前状态实时更新数字位置、大小或方向。
 */
void ShapeNumber::mouseDrag(QMouseEvent* event)
{
    if (state == ShapeState::ready) {
        return;
    }
    if (state == ShapeState::sizing0) {
        QLineF line(centerPos, event->pos());
        r = line.length();
        defalutR = r;
        resetShape();
    }
    else if (state == ShapeState::sizing1) {
        QLineF line(centerPos, event->pos());
        angle = line.angle();
        resetShape();
    }
    else if (state == ShapeState::moving) {
        auto pos = event->pos();
        auto span = pos - pressPos;
        shape.translate(span);
        centerPos += span;
        arrowPos += span;
        sizePos += span;
        pressPos = pos;
    }
    auto win = (WinBase*)parent();
    win->update();
}