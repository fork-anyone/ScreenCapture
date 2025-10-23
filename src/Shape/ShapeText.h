#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include <QWindow>

#include "ShapeBase.h"
#include "ShapeTextContainer.h"

/**
 * @brief 文本图形类 - 实现文本标注功能
 * 
 * 提供文本输入和显示功能，支持自定义字体、大小、颜色和样式。
 * 用户可以在截图上添加文字说明，支持拖拽调整文本位置和大小。
 */
class ShapeText : public ShapeBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     * 
     * 初始化文本图形对象，设置默认样式和属性。
     */
    ShapeText(QObject* parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 清理文本图形资源，包括文本容器和字体资源。
     */
    ~ShapeText();
    
    /** @brief 文本颜色，默认为红色 */
    QColor color{ Qt::red };
    
    /** @brief 字体大小 */
    qreal fontSize;
    
    /** @brief 是否加粗 */
    bool bold;
    
    /** @brief 是否斜体 */
    bool italic;
    
    /** @brief 文本容器矩形区域 */
    QRect containerRect;
    
    /** @brief 文本容器对象，用于管理文本输入和显示 */
    ShapeTextContainer* container;
    
    /** @brief 文本内容 */
    QString text;

protected:
    /**
     * @brief 绘制文本
     * @param painter Qt绘图对象
     * 
     * 根据当前属性绘制文本，包括：
     * - 文本内容渲染
     * - 字体样式应用
     * - 颜色设置
     * - 文本背景（可选）
     * - 控制点（编辑模式下显示）
     */
    void paint(QPainter* painter) override;
    
    /**
     * @brief 绘制文本控制点
     * @param painter Qt绘图对象
     * 
     * 绘制文本框的控制点和边框，用于调整文本位置和大小。
     * 包括文本框的角点和边中点控制手柄。
     */
    void paintDragger(QPainter* painter) override;
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 处理鼠标悬停效果和文本预览更新。
     * 显示文本编辑光标和工具提示。
     */
    bool mouseMove(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 处理文本创建或编辑的开始操作。
     * 激活文本输入框或开始文本拖拽。
     */
    bool mousePress(QMouseEvent* event) override;
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     * 
     * 完成文本创建或编辑，确认文本位置和大小。
     * 保存文本内容到图形对象。
     */
    bool mouseRelease(QMouseEvent* event) override;

private:
private:
};
