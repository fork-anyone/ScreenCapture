#pragma once

#include <QPainter>
#include <QObject>
#include "ShapeRectBase.h"

/**
 * @brief 矩形图形类 - 实现矩形标注功能
 * 
 * 提供矩形框选和标注功能，支持填充和边框两种绘制模式。
 * 用户可以通过拖拽创建矩形，调整大小和位置。
 */
class ShapeRect : public ShapeRectBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     * 
     * 初始化矩形图形对象，设置默认颜色和样式。
     */
    ShapeRect(QObject* parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 清理矩形图形资源。
     */
    virtual ~ShapeRect();
    
    /**
     * @brief 绘制矩形
     * @param painter Qt绘图对象
     * 
     * 根据当前状态绘制矩形，包括：
     * - 边框矩形（未填充）
     * - 填充矩形（半透明填充）
     * - 控制点（编辑模式下显示）
     * - 高亮效果（悬停状态）
     */
    void paint(QPainter* painter) override;

private:
    /** @brief 矩形颜色，默认为红色 */
    QColor color{ Qt::red };
};
