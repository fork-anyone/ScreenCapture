/**
 * @file WinBase.h
 * @brief 截图窗口基类
 *
 * 定义所有截图窗口的公共接口与行为，包括坐标管理、工具栏集成、
 * 截图处理、键盘快捷键响应等。作为 WinFull、WinLong、WinPin 等
 * 具体窗口类的抽象基类。
 */

#pragma once
#include <Windows.h>
#include <QMainWindow>
#include <QMouseEvent>
#include <QImage>
#include "../App/State.h"

// 前向声明
class ToolMain;
class ToolSub;
class Canvas;

/**
 * @brief 截图窗口基类
 *
 * 提供截图窗口的通用框架，负责：
 * - 维护截图区域坐标
 * - 管理主/子工具栏
 * - 处理键盘快捷键
 * - 定义截图获取接口
 */
class WinBase : public QMainWindow
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父窗口，默认为 nullptr
     *
     * 初始化窗口属性、创建工具栏与画布，并设置事件过滤器。
     */
    explicit WinBase(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理窗口资源，释放 GDI 对象和子控件。
     */
    ~WinBase() override;

    /**
     * @brief 将当前选区复制到剪贴板
     *
     * 根据 getTargetImg() 返回的图像，写入系统剪贴板。
     * 完成后自动关闭窗口并退出事件循环。
     */
    void saveToClipboard();

    /**
     * @brief 将当前选区保存为文件
     *
     * 弹出“另存为”对话框，让用户选择路径并以 PNG 格式保存截图。
     * 完成后自动关闭窗口。
     */
    void saveToFile();

    /**
     * @brief 键盘事件处理
     * @param event 键盘事件对象
     *
     * 重写以支持以下快捷键：
     * - ESC：取消截图
     * - Ctrl+C：复制到剪贴板
     * - Ctrl+S：保存到文件
     * - Ctrl+Z：撤销
     * - Ctrl+Y：重做
     */
    void keyPressEvent(QKeyEvent* event) override;

public:
    int x{ 0 };      ///< 选区左上角 X 坐标（屏幕坐标）
    int y{ 0 };      ///< 选区左上角 Y 坐标（屏幕坐标）
    int w{ 0 };      ///< 选区宽度
    int h{ 0 };      ///< 选区高度

    HWND hwnd{ nullptr };   ///< 当前窗口的 Win32 句柄
    State state;            ///< 当前应用状态机
    ToolMain* toolMain{ nullptr }; ///< 主工具栏
    ToolSub* toolSub{ nullptr };   ///< 子工具栏
    Canvas* canvas{ nullptr };     ///< 绘制画布

protected:
    /**
     * @brief 获取目标截图图像
     * @return QImage 截图图像（ARGB32）
     *
     * 纯虚函数，子类必须实现。根据 x/y/w/h 计算对应屏幕区域并返回图像。
     */
    virtual QImage getTargetImg() = 0;

    /**
     * @brief 将系统光标移动到指定屏幕坐标
     * @param pos 目标坐标（屏幕坐标）
     *
     * 使用 Win32 API SetCursorPos 实现，用于精确选区或钉图定位。
     */
    void moveCursor(const QPoint& pos);

    /**
     * @brief 鼠标双击事件处理
     * @param event 鼠标事件对象
     *
     * 重写以支持双击确认选区并保存截图到剪贴板。
     */
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private:
};