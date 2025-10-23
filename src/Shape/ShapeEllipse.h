/**
 * @file ShapeEllipse.h
 * @brief 椭圆图形类头文件
 *
 * 定义椭圆图形的接口和功能，继承于 ShapeRectBase，
 * 实现椭圆绘制和交互控制逻辑。
 */

#pragma once
#include <QMouseEvent>
#include "ShapeRectBase.h"

/**
 * @brief 椭圆图形类 - 实现椭圆标注功能
 *
 * 提供椭圆绘制功能，支持填充和边框两种绘制模式。
 * 用户可以通过拖拽创建椭圆，调整大小和位置。
 */
class ShapeEllipse: public ShapeRectBase
{
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化椭圆图形对象，设置默认颜色和样式。
     */
    ShapeEllipse(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理椭圆图形资源。
     */
    ~ShapeEllipse();

    /**
     * @brief 绘制椭圆
     * @param painter Qt绘图对象
     *
     * 根据当前状态绘制椭圆，包括：
     * - 边框椭圆（未填充）
     * - 填充椭圆（半透明填充）
     * - 控制点（编辑模式下显示）
     * - 高亮效果（悬停状态）
     */
    void paint(QPainter* painter) override;

private:
    /**
     * @brief 鼠标悬停检测
     * @param event 鼠标事件对象
     *
     * 检测鼠标是否悬停在椭圆边缘，用于触发调整光标。
     */
    void mouseOnShape(QMouseEvent* event) override;

private:
    /** @brief 椭圆颜色，默认为红色 */
    QColor color{ Qt::red };
};