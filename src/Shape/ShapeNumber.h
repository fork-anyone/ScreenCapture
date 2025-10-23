#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include <QPainterPath>
#include "ShapeBase.h"

/**
 * @brief 数字图形类 - 实现带指引线的数字标注功能
 * 
 * 提供带有数字标识和指引线的标注功能，支持自动编号、
 * 方向调整和大小缩放。数字图形包含圆形标识和指向箭头，
 * 适用于步骤说明和重点标记。
 */
class ShapeNumber : public ShapeBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     * 
     * 初始化数字图形对象，设置默认样式和属性。
     * 自动分配下一个可用的数字编号。
     */
    ShapeNumber(QObject* parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 清理数字图形资源。
     */
    ~ShapeNumber();
    
    /**
     * @brief 重置全局数字计数器
     * @param num 新的起始数字
     * 
     * 静态方法，用于重置所有数字图形的编号起始值。
     * 影响后续创建的数字图形的初始编号。
     */
    static void resetValBy(const int& num);
    
    /**
     * @brief 绘制数字图形
     * @param painter Qt绘图对象
     * 
     * 绘制数字标识，包括：
     * - 圆形数字背景
     * - 数字文本显示
     * - 指引线箭头
     * - 控制点（编辑模式下显示）
     */
    virtual void paint(QPainter* painter) override;
    
    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     * 
     * 绘制数字图形的控制点，包括：
     * - 圆心位置控制点
     * - 箭头方向控制点
     * - 大小调整控制点
     */
    void paintDragger(QPainter* painter) override;
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 处理鼠标悬停效果和预览更新。
     * 显示数字编辑工具提示。
     */
    bool mouseMove(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标拖拽事件
     * @param event 鼠标事件对象
     * 
     * 处理数字位置和方向的拖拽调整。
     * 实时更新数字图形形状和指引线方向。
     */
    void mouseDrag(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 处理数字创建的开始操作，记录中心位置。
     */
    bool mousePress(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 完成数字创建，确认位置和方向。
     * 更新全局数字计数器。
     */
    bool mouseRelease(QMouseEvent* event) override;

public:
    /** @brief 数字图形路径（包含圆形和指引线） */
    QPainterPath shape;
    
    /** @brief 是否填充圆形背景，false为仅边框 */
    bool isFill{ false };
    
    /** @brief 数字颜色，默认为红色 */
    QColor color{ Qt::red };

protected:
private:
    /**
     * @brief 重置数字形状
     * 
     * 根据中心位置、半径和角度重新计算数字图形路径。
     * 包括圆形背景和指引线箭头。
     */
    void resetShape();
    
    /**
     * @brief 重置控制点
     * 
     * 根据当前数字形状重新计算控制点位置。
     * 控制点位于圆心、箭头方向和大小调整位置。
     */
    void resetDraggers();

private:
    /** @brief 圆心坐标 */
    QPointF centerPos;
    
    /** @brief 鼠标按下时的位置（用于拖拽计算） */
    QPointF pressPos;
    
    /** @brief 箭头位置坐标 */
    QPointF arrowPos;
    
    /** @brief 大小调整位置坐标 */
    QPointF sizePos;
    
    /** @brief 当前数字值 */
    unsigned int val;
    
    /** @brief 圆形半径（像素） */
    qreal r{18.f};
    
    /** @brief 指引线角度（度） */
    qreal angle{ 270.0 };
};
