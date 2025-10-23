/**
 * @file ShapeEraserLine.h
 * @brief 橡皮擦线条图形类头文件
 * @brief Eraser line shape class header file
 *
 * 定义橡皮擦线条图形的接口和功能，继承于 ShapeLineBase，
 * 实现橡皮擦线条的绘制和交互控制逻辑。
 * Defines eraser line shape interface and functionality, inherits from ShapeLineBase,
 * implements eraser line drawing and interaction control logic.
 */

#pragma once

#include <QPainter>
#include <QObject>
#include "ShapeLineBase.h"

/**
 * @brief 橡皮擦线条图形类 - 实现橡皮擦线条标注功能
 * @brief Eraser line shape class - implements eraser line annotation functionality
 *
 * 提供橡皮擦线条绘制功能，用于在截图上擦除或遮盖内容。
 * 支持不同粗细的线条，可调整擦除范围。
 * Provides eraser line drawing functionality for erasing or covering content on screenshots.
 * Supports different line thicknesses, adjustable erasure range.
 */
class ShapeEraserLine : public ShapeLineBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @brief Constructor
     * @param parent 父对象，默认为nullptr
     * @param parent Parent object, defaults to nullptr
     *
     * 初始化橡皮擦线条图形对象。
     * Initializes eraser line shape object.
     */
    ShapeEraserLine(QObject* parent = nullptr);
    
    /**
     * @brief 析构函数
     * @brief Destructor
     *
     * 清理橡皮擦线条图形资源。
     * Cleans up eraser line shape resources.
     */
    ~ShapeEraserLine();
    
    /**
     * @brief 绘制橡皮擦线条
     * @brief Paint eraser line
     * @param painter Qt绘图对象
     * @param painter Qt painter object
     *
     * 根据当前状态绘制橡皮擦线条，使用半透明灰色效果。
     * Paints eraser line based on current state, using semi-transparent gray effect.
     */
    void paint(QPainter* painter) override;

public:
protected:
};