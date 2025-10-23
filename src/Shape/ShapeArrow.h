#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include <QPolygon>
#include "ShapeBase.h"

/**
 * @brief 箭头图形类 - 实现箭头标注功能
 * 
 * 提供箭头绘制功能，支持直线箭头和填充箭头两种模式。
 * 箭头具有自动计算方向、大小调整和视觉优化功能。
 */
class ShapeArrow : public ShapeBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     * 
     * 初始化箭头图形对象，设置默认颜色和箭头大小。
     */
    ShapeArrow(QObject* parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 清理箭头图形资源。
     */
    ~ShapeArrow();
    
    /**
     * @brief 绘制箭头
     * @param painter Qt绘图对象
     * 
     * 绘制箭头主体和箭头头部，包括：
     * - 箭头线条（直线段）
     * - 箭头头部（三角形）
     * - 控制点（编辑模式下显示）
     * - 高亮效果（悬停状态）
     */
    virtual void paint(QPainter* painter) override;
    
    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     * 
     * 绘制箭头的起点、终点和路径上的控制点，
     * 用于调整箭头方向和长度。
     */
    void paintDragger(QPainter* painter) override;
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 处理鼠标悬停效果和预览箭头的实时更新。
     */
    bool mouseMove(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标拖拽事件
     * @param event 鼠标事件对象
     * 
     * 处理箭头起点、终点或控制点的拖拽调整。
     * 实时更新箭头形状和方向。
     */
    void mouseDrag(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 处理箭头创建的开始操作，记录起点位置。
     */
    bool mousePress(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 完成箭头创建，确认终点位置，将箭头添加到画布。
     */
    bool mouseRelease(QMouseEvent* event) override;

public:
    /** @brief 箭头形状路径（包含线条和箭头头部） */
    QPolygonF shape;
    
    /** @brief 是否填充箭头，false为仅边框 */
    bool isFill{ false };
    
    /** @brief 箭头头部大小（像素） */
    int arrowSize{ 22 };
    
    /** @brief 箭头颜色，默认为红色 */
    QColor color{ Qt::red };

protected:
private:
    /**
     * @brief 重置控制点
     * 
     * 根据当前箭头形状重新计算和设置控制点位置。
     * 控制点位于起点、终点和路径关键点。
     */
    void resetDragger();
    
    /**
     * @brief 重置箭头形状
     * 
     * 根据起点和终点重新计算箭头路径，
     * 包括直线部分和箭头头部的三角形。
     */
    void resetShape();

private:
    /** @brief 箭头起点坐标 */
    QPointF startPos;
    
    /** @brief 箭头终点坐标 */
    QPointF endPos;
    
    /** @brief 鼠标按下时的位置（用于拖拽计算） */
    QPointF pressPos;
};
