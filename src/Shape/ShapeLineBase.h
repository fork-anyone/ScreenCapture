/**
 * @file ShapeLineBase.h
 * @brief 线条基类头文件
 *
 * 定义线条图形的公共基类，提供线条绘制、交互控制、
 * 路径管理和控制点机制的基础功能。
 */

#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include <QPainterPath>
#include "ShapeBase.h"

/**
 * @brief 线条基类 - 所有线条图形的抽象基类
 *
 * 提供线条绘制的基础框架，包括路径管理、笔触设置、
 * 交互控制等功能。所有具体线条类都继承自此类。
 */
class ShapeLineBase:public ShapeBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化线条基类，设置默认笔触样式和控制点。
     */
    ShapeLineBase(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理线条基类资源。
     */
    virtual ~ShapeLineBase();

    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     *
     * 绘制线条的起点和终点控制点，用于调整线条形状。
     */
    virtual void paintDragger(QPainter* painter) override;

    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 检测鼠标悬停在控制点或线条上，更新光标样式。
     */
    virtual bool mouseMove(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标拖拽事件
     * @param event 鼠标事件对象
     *
     * 根据当前状态实时更新线条路径。
     */
    virtual void mouseDrag(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 开始创建线条或进入调整模式。
     */
    virtual bool mousePress(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 完成线条创建或调整，更新控制点。
     */
    virtual bool mouseRelease(QMouseEvent* event) override;

public:
    /** @brief 线条粗细（像素） */
    qreal strokeWidth;

protected:
    /** @brief 主线条路径 */
    QPainterPath path;

    /** @brief 起始路径（用于撤销） */
    QPainterPath pathStart;

    /** @brief 描边路径（用于碰撞检测） */
    QPainterPath pathStroker;

    /** @brief 路径描边器（用于生成线条轮廓） */
    QPainterPathStroker stroker;

    /** @brief 鼠标按下时的位置（用于拖拽计算） */
    QPointF pressPos;

    /** @brief 是否强制直线模式 */
    bool isStraight{ false };

private:
};