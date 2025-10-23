#pragma once

#include <QObject>
#include <QMouseEvent>
#include <QPainter>
#include "ShapeState.h"

/**
 * @brief 图形基类 - 所有标注图形的抽象基类
 * 
 * 提供图形绘制的基本框架，定义了图形的生命周期状态、交互接口和控制点机制。
 * 所有具体的图形类都继承自此类，实现各自的绘制逻辑和交互行为。
 */
class ShapeBase : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     * 
     * 初始化图形对象，设置默认的拖拽控制点大小为8像素。
     */
    ShapeBase(QObject* parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 清理图形对象占用的资源，确保正确释放内存。
     */
    virtual ~ShapeBase();
    
    /**
     * @brief 绘制图形
     * @param painter Qt绘图对象
     * 
     * 纯虚函数，子类必须实现具体的图形绘制逻辑。
     * 根据当前状态绘制图形本体，包括边框、填充等。
     */
    virtual void paint(QPainter* painter) = 0;
    
    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     * 
     * 虚函数，子类可选择性重写。
     * 绘制图形的控制点（拖拽手柄），用于图形编辑和调整大小。
     */
    virtual void paintDragger(QPainter* painter) {};
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 虚函数，子类可选择性重写。
     * 处理鼠标悬停、预览等移动相关行为。
     */
    virtual bool mouseMove(QMouseEvent* event) { return false; };
    
    /**
     * @brief 处理鼠标拖拽事件
     * @param event 鼠标事件对象
     * 
     * 虚函数，子类可选择性重写。
     * 处理鼠标拖拽图形或控制点的行为。
     */
    virtual void mouseDrag(QMouseEvent* event) {};
    
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 虚函数，子类可选择性重写。
     * 处理鼠标按下时的选择、创建等操作。
     */
    virtual bool mousePress(QMouseEvent* event) { return false; };
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 虚函数，子类可选择性重写。
     * 处理鼠标释放时的图形确认、状态转换等操作。
     */
    virtual bool mouseRelease(QMouseEvent* event) { return false; };

public:
    /** @brief 控制点大小（像素） */
    int draggerSize{ 8 };
    
    /** @brief 图形当前状态（临时/固定） */
    ShapeState state{ ShapeState::temp };
    
    /** @brief 当前悬停的控制点索引，-1表示没有悬停 */
    int hoverDraggerIndex{ -1 };
    
    /** @brief 控制点矩形列表，用于拖拽调整图形 */
    std::vector<QRect> draggers;

protected:
    /**
     * @brief 准备控制点
     * @param size 控制点数量
     * 
     * 根据图形类型和大小生成相应数量的控制点矩形。
     * 控制点通常位于图形的角点、中点等关键位置。
     */
    void prepareDraggers(const int& size);
};
