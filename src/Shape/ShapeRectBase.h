/**
 * @file ShapeRectBase.h
 * @brief 矩形基类头文件
 *
 * 定义矩形图形的公共基类，提供矩形绘制、交互控制、
 * 大小调整和位置管理的基础功能。
 */

#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include "ShapeBase.h"

/**
 * @brief 矩形基类 - 所有矩形图形的抽象基类
 *
 * 提供矩形绘制的基础框架，包括大小调整、位置管理、
 * 交互控制等功能。所有具体矩形类都继承自此类。
 */
class ShapeRectBase:public ShapeBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化矩形基类，设置默认样式和控制点。
     */
    ShapeRectBase(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理矩形基类资源。
     */
    virtual ~ShapeRectBase();

    /**
     * @brief 绘制矩形（纯虚函数）
     * @param painter Qt绘图对象
     *
     * 纯虚函数，子类必须实现具体的矩形绘制逻辑。
     */
    virtual void paint(QPainter* painter) = 0;

    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     *
     * 绘制矩形的8个控制点，用于调整大小和位置。
     */
    virtual void paintDragger(QPainter* painter) override;

    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 检测鼠标悬停在控制点或矩形边缘上，更新光标样式。
     */
    virtual bool mouseMove(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标拖拽事件
     * @param event 鼠标事件对象
     *
     * 根据当前状态实时更新矩形大小和位置。
     */
    virtual void mouseDrag(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 开始创建矩形或进入调整模式。
     */
    virtual bool mousePress(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 完成矩形创建或调整，更新控制点和状态。
     */
    virtual bool mouseRelease(QMouseEvent* event) override;

    /**
     * @brief 鼠标悬停检测
     * @param event 鼠标事件对象
     *
     * 检测鼠标是否悬停在矩形边缘，用于触发调整光标。
     */
    virtual void mouseOnShape(QMouseEvent* event);

    /**
     * @brief 重置控制点
     *
     * 根据当前矩形形状重新计算8个控制点位置。
     * 控制点位于矩形的角点和边中点。
     */
    void resetDragger();

public:
    /** @brief 矩形区域 */
    QRectF shape;

    /** @brief 是否填充矩形，false为仅边框 */
    bool isFill{ false };

    /** @brief 边框粗细（像素） */
    int strokeWidth{ 2 };

protected:
    /** @brief 左上角坐标 */
    QPointF topLeft;

    /** @brief 右下角坐标 */
    QPointF rightBottom;

    /** @brief 鼠标按下时的位置（用于拖拽计算） */
    QPointF pressPos;

private:
};