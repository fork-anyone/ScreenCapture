/**
 * @file ShapeEraserRect.cpp
 * @brief 橡皮擦矩形图形实现文件
 *
 * 实现橡皮擦矩形图形的绘制、交互控制和擦除逻辑。
 * 提供矩形区域擦除功能，使用透明模式擦除底层图像。
 */

#include <qpainter.h>
#include <QTransform>
#include <numbers>

#include "ShapeEraserRect.h"
#include "../App/App.h"
#include "../Tool/ToolSub.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"

ShapeEraserRect::ShapeEraserRect(QObject* parent) : ShapeRectBase(parent)
{
}

ShapeEraserRect::~ShapeEraserRect()
{
}

/**
 * @brief 绘制橡皮擦矩形
 * @param painter Qt绘图对象
 *
 * 使用 CompositionMode_Clear 模式绘制擦除矩形，
 * 实现透明擦除效果，保持底层图像可见。
 */
void ShapeEraserRect::paint(QPainter* painter)
{
    if (shape.isEmpty()) return;
    painter->setPen(Qt::NoPen);
    if (state == ShapeState::ready) {
        painter->save();
        // 使用清除模式实现橡皮擦效果
        painter->setCompositionMode(QPainter::CompositionMode_Clear);
        painter->setBrush(Qt::transparent);
    }
    else {
        // 预览模式使用半透明橙色
        painter->setBrush(QColor(220, 80, 0, 120));
    }
    painter->drawRect(shape);
    if (state == ShapeState::ready) {
        painter->restore();
    }
}

/**
 * @brief 绘制控制点
 * @param painter Qt绘图对象
 *
 * 绘制橡皮擦矩形的控制点和虚线边框，
 * 用于调整矩形区域的大小和位置。
 */
void ShapeEraserRect::paintDragger(QPainter* painter)
{
    ShapeRectBase::paintDragger(painter);
    QPen pen;
    pen.setColor(Qt::black);
    pen.setWidth(1);
    pen.setStyle(Qt::CustomDashLine);
    pen.setDashPattern({ 3,3 });
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(shape);
}