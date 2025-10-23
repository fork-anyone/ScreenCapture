/**
 * @file ShapeEllipse.cpp
 * @brief 椭圆图形实现文件
 *
 * 实现椭圆图形的绘制、交互控制和形状计算逻辑。
 * 提供椭圆创建、拖拽调整、填充/边框切换等功能。
 */

#include <qpainter.h>
#include <QPen>

#include "ShapeEllipse.h"
#include "../App/App.h"
#include "../Win/WinBase.h"
#include "../Tool/ToolSub.h"

ShapeEllipse::ShapeEllipse(QObject* parent) : ShapeRectBase(parent)
{
    auto win = (WinBase*)parent;
    isFill = win->toolSub->getSelectState("ellipseFill");
    color = win->toolSub->getColor();
    strokeWidth = win->toolSub->getStrokeWidth();
}

ShapeEllipse::~ShapeEllipse()
{
}

/**
 * @brief 绘制椭圆
 * @param painter Qt绘图对象
 *
 * 根据填充模式绘制椭圆，支持填充和边框两种样式。
 */
void ShapeEllipse::paint(QPainter* painter)
{
    if (isFill) {
        painter->setBrush(QBrush(color));
        painter->setPen(Qt::NoPen);
    }
    else {
        QPen pen(color);
        pen.setWidthF(strokeWidth);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);
    }
    painter->drawEllipse(shape);
}

/**
 * @brief 鼠标悬停检测
 * @param event 鼠标事件对象
 *
 * 检测鼠标是否悬停在椭圆边缘，用于触发调整光标。
 * 计算鼠标与椭圆边缘的距离，判断是否进入悬停状态。
 */
void ShapeEllipse::mouseOnShape(QMouseEvent* event)
{
    auto pos = event->position();
    auto center = shape.center();
    float half{ strokeWidth / 2.f };
    QRectF outerRect = shape.adjusted(-half, -half, half, half);
    qreal spanX{ pos.x() - center.x() }, spanY{ pos.y() - center.y() };
    float normalizedX = spanX / static_cast<double>(outerRect.width() / 2);
    float normalizedY = spanY / static_cast<double>(outerRect.height() / 2);
    auto flag = (normalizedX * normalizedX + normalizedY * normalizedY <= 1.0);
    if (flag) {
        QRectF innerRect = shape.adjusted(half, half, -half, -half);
        normalizedX = spanX / static_cast<double>(innerRect.width() / 2);
        normalizedY = spanY / static_cast<double>(innerRect.height() / 2);
        flag = (normalizedX * normalizedX + normalizedY * normalizedY <= 1.0);
        if (!flag) {
            hoverDraggerIndex = 8;
            auto win = (WinBase*)parent();
            win->setCursor(Qt::SizeAllCursor);
        }
    }
}