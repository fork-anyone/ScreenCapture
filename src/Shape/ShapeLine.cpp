/**
 * @file ShapeLine.cpp
 * @brief 线条图形实现文件
 *
 * 实现线条图形的绘制、交互控制和路径计算逻辑。
 * 提供直线和自由曲线绘制功能，支持粗细和透明度调整。
 */

#include <qpainter.h>
#include <QTransform>
#include <numbers>

#include "ShapeLine.h"
#include "../App/App.h"
#include "../Tool/ToolSub.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"

ShapeLine::ShapeLine(QObject* parent) : ShapeLineBase(parent)
{
    auto win = (WinBase*)parent;
    auto isTransparent = win->toolSub->getSelectState("lineTransparent");
    color = win->toolSub->getColor();
    if (isTransparent) {
        color.setAlpha(128);
    }
}

ShapeLine::~ShapeLine()
{
}

/**
 * @brief 绘制线条
 * @param painter Qt绘图对象
 *
 * 根据当前状态绘制线条，支持自由曲线和直线模式。
 * 使用 QPainterPathStroker 实现平滑的线条效果。
 */
void ShapeLine::paint(QPainter* painter)
{
    QPainterPath path1 = stroker.createStroke(path);
    painter->setPen(Qt::NoPen);
    painter->setBrush(color);
    painter->drawPath(path1);
    if (state == ShapeState::sizing0) {
        QPainterPath path2 = stroker.createStroke(pathStart);
        painter->drawPath(path2);
    }
}