/**
 * @file ToolBase.cpp
 * @brief 工具栏基类实现
 *
 * 实现工具栏基类的通用功能，包括窗口初始化、事件处理和按钮交互。
 * 为所有具体工具栏提供基础的行为框架。
 */

#include <QVBoxLayout>
#include <QPushButton>
#include <QToolTip>
#include <QKeyEvent>
#include <QShowEvent>
#include <QWidget>
#include <Windows.h>

#include "App/Util.h"
#include "App/App.h"
#include "Win/WinBase.h"
#include "Win/Canvas.h"
#include "ToolBase.h"
#include "ToolSub.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 *
 * 初始化工具栏对象，设置默认属性。
 * 实际窗口初始化在initWindow()中完成。
 */
ToolBase::ToolBase(QWidget* parent) : QWidget(parent)
{
}

/**
 * @brief 析构函数
 *
 * 清理工具栏资源，确保正确释放内存。
 */
ToolBase::~ToolBase()
{
}

/**
 * @brief 处理复选按钮状态变化
 * @param btn 状态变化的按钮指针
 *
 * 虚函数实现，子类可重写以处理复选按钮的选中/取消选中事件。
 * 默认实现为空，不执行任何操作。
 */
void ToolBase::btnCheckChange(BtnCheck* btn)
{
    // 子类重写实现具体逻辑
}

/**
 * @brief 处理普通按钮点击
 * @param btn 被点击的按钮指针
 *
 * 虚函数实现，子类可重写以处理普通按钮的点击事件。
 * 默认实现为空，不执行任何操作。
 */
void ToolBase::btnClick(Btn* btn)
{
    // 子类重写实现具体逻辑
}

/**
 * @brief 初始化窗口属性
 *
 * 设置工具栏窗口的基本属性，包括：
 * - 鼠标跟踪启用
 * - 透明背景
 * - 无边框窗口
 * - 置顶显示
 * - 自定义光标
 * - 强焦点策略
 */
void ToolBase::initWindow()
{
    setMouseTracking(true);                 // 启用鼠标跟踪
    setVisible(false);                      // 初始隐藏
    setAutoFillBackground(false);           // 不自动填充背景
    setAttribute(Qt::WA_TranslucentBackground, true); // 透明背景
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool); // 无边框置顶
    setAttribute(Qt::WA_QuitOnClose, false); // 不退出程序
    setAttribute(Qt::WA_OpaquePaintEvent);   // 不透明绘制
    setAttribute(Qt::WA_NoSystemBackground); // 无系统背景
    setAttribute(Qt::WA_Hover);              // 启用悬停事件
    setCursor(Qt::PointingHandCursor);      // 手型光标
    setFocusPolicy(Qt::StrongFocus);        // 强焦点策略
}

/**
 * @brief 窗口显示事件处理
 * @param event 显示事件对象
 *
 * 重写QWidget::showEvent，在工具栏显示时执行必要的初始化操作。
 * 使用Windows API强制设置焦点，解决Qt setFocus无法使ToolSub聚焦的问题。
 */
void ToolBase::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);

    // 使用Windows API强制设置焦点
    auto wid = (HWND)winId();
    SetFocus(wid);
}

/**
 * @brief 键盘按键事件处理
 * @param event 键盘事件对象
 *
 * 重写QWidget::keyPressEvent，将键盘事件转发给父窗口处理。
 * 支持的快捷键包括：Ctrl+Z(撤销)、Ctrl+Y(重做)、ESC(取消)等。
 */
void ToolBase::keyPressEvent(QKeyEvent* event)
{
    auto win = (WinBase*)parent();
    if (win) {
        win->keyPressEvent(event);
    }
}