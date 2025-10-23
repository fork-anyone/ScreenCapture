#pragma once

#include <QWidget>
#include <QPainter>

class BtnCheck;
class Btn;

/**
 * @brief 工具栏基类 - 所有工具栏的抽象基类
 * 
 * 提供工具栏的基础功能框架，包括按钮管理、事件处理、界面初始化等。
 * 实现了工具栏的通用行为，如按钮状态管理、键盘事件处理等。
 */
class ToolBase : public QWidget
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父窗口，默认为nullptr
     * 
     * 初始化工具栏窗口，设置基础样式和事件过滤器。
     */
    ToolBase(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 清理工具栏资源，确保正确释放内存。
     */
    virtual ~ToolBase();
    
    /**
     * @brief 处理复选按钮状态变化
     * @param btn 状态变化的按钮指针
     * 
     * 虚函数，子类可重写以处理复选按钮的选中/取消选中事件。
     * 通常用于切换工具模式或激活特定功能。
     */
    virtual void btnCheckChange(BtnCheck* btn);
    
    /**
     * @brief 处理普通按钮点击
     * @param btn 被点击的按钮指针
     * 
     * 虚函数，子类可重写以处理普通按钮的点击事件。
     * 通常用于执行即时操作，如撤销、保存、复制等。
     */
    virtual void btnClick(Btn* btn);

public:
    /** @brief 当前选中的按钮索引，-1表示未选中 */
    int selectIndex{ -1 };

protected:
    /**
     * @brief 初始化窗口
     * 
     * 设置工具栏窗口的基本属性，包括样式、布局、透明度等。
     * 确保工具栏具有良好的用户体验和视觉效果。
     */
    void initWindow();
    
    /**
     * @brief 窗口显示事件处理
     * @param event 显示事件对象
     * 
     * 重写QWidget::showEvent，在工具栏显示时执行必要的初始化操作。
     * 如调整位置、设置焦点等。
     */
    void showEvent(QShowEvent* event) override;
    
    /**
     * @brief 键盘按键事件处理
     * @param event 键盘事件对象
     * 
     * 重写QWidget::keyPressEvent，处理工具栏的键盘快捷键。
     * 支持的快捷键包括：Ctrl+Z(撤销)、Ctrl+Y(重做)、ESC(取消)等。
     */
    void keyPressEvent(QKeyEvent* event) override;

protected:
    /** @brief 当前悬停的按钮索引，-1表示没有悬停 */
    int hoverIndex{ -1 };
    
    /** @brief 按钮宽度（像素） */
    qreal btnW{ 32 };
    
    /** @brief 边框宽度（像素） */
    qreal border{ 0.8 };

private:
};
