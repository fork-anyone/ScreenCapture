/**
 * @file ShapeEraserLine.cpp
 * @brief 橡皮擦线条图形实现文件
 *
 * 实现橡皮擦线条图形的绘制、交互控制和擦除逻辑。
 * 提供自由曲线擦除功能，使用透明模式擦除底层图像。
 */

#include <qpainter.h>
#include <QTransform>
#include <numbers>

#include "ShapeEraserLine.h"
#include "../App/App.h"
#include "../Tool/ToolSub.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"

ShapeEraserLine::ShapeEraserLine(QObject* parent) : ShapeLineBase(parent)
{
}

ShapeEraserLine::~ShapeEraserLine()
{
}

/**
 * @brief 绘制橡皮擦线条
 * @param painter Qt绘图对象
 *
 * 使用 CompositionMode_Clear 模式绘制擦除路径，
 * 实现透明擦除效果，保持底层图像可见。
 */
void ShapeEraserLine::paint(QPainter* painter)
{
    if (path.isEmpty()) return;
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
    QPainterPath path1 = stroker.createStroke(path);
    painter->drawPath(path1);
    if (state == ShapeState::ready) {
        painter->restore();
    }
}