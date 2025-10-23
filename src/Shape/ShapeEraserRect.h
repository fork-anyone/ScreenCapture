/**
 * @file ShapeEraserRect.h
 * @brief 橡皮擦矩形图形类头文件
 *
 * 定义橡皮擦矩形图形的接口和功能，继承于 ShapeRectBase，
 * 实现矩形区域的擦除和橡皮擦模式绘制功能。
 */

#pragma once

#include <QPainter>
#include <QObject>
#include "ShapeRectBase.h"

/**
 * @brief 橡皮擦矩形图形类 - 实现矩形区域擦除功能
 *
 * 提供矩形区域擦除功能，支持在截图上进行局部矩形擦除。
 * 使用 CompositionMode_Clear 实现橡皮擦效果，保持底层图像透明。
 */
class ShapeEraserRect:public ShapeRectBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化橡皮擦矩形图形对象。
     */
    ShapeEraserRect(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理橡皮擦矩形图形资源。
     */
    ~ShapeEraserRect();

    /**
     * @brief 绘制橡皮擦矩形
     * @param painter Qt绘图对象
     *
     * 使用 CompositionMode_Clear 模式绘制擦除矩形，
     * 实现透明擦除效果，保持底层图像可见。
     */
    void paint(QPainter* painter) override;

    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     *
     * 绘制橡皮擦矩形的控制点和虚线边框，
     * 用于调整矩形区域的大小和位置。
     */
    void paintDragger(QPainter* painter) override;

protected:
};