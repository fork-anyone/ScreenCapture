/**
 * @file ShapeLine.h
 * @brief 线条图形类头文件
 *
 * 定义线条图形的接口和功能，继承于 ShapeLineBase，
 * 实现直线和自由曲线绘制功能。
 */

#pragma once

#include <QPainter>
#include <QObject>
#include "ShapeLineBase.h"

/**
 * @brief 线条图形类 - 实现直线和自由曲线绘制功能
 *
 * 提供线条绘制功能，支持直线和自由曲线两种模式。
 * 用户可以通过拖拽创建线条，调整粗细和透明度。
 */
class ShapeLine:public ShapeLineBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化线条图形对象，设置默认颜色和样式。
     */
    ShapeLine(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理线条图形资源。
     */
    ~ShapeLine();

    /**
     * @brief 绘制线条
     * @param painter Qt绘图对象
     *
     * 根据当前状态绘制线条，包括：
     * - 自由曲线（手绘）
     * - 直线（Shift键约束）
     * - 粗细控制
     * - 透明度控制
     */
    virtual void paint(QPainter* painter) override;

private:
    /** @brief 线条颜色，默认为红色 */
    QColor color{ Qt::red };
};