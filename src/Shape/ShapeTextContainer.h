/**
 * @file ShapeTextContainer.h
 * @brief 文本容器窗口类头文件
 *
 * 定义文本输入容器的接口和功能，作为文本编辑的弹出窗口，
 * 提供文本输入、大小调整、位置移动等交互功能。
 */

#pragma once

#include <QObject>
#include <QWidget>
#include <QMouseEvent>

class ShapeText;
class ShapeTextInput;

/**
 * @brief 文本容器窗口类 - 文本编辑弹出窗口
 *
 * 提供文本输入的弹出窗口容器，支持拖拽移动、大小调整、
 * 键盘输入等交互功能，作为文本图形的编辑界面。
 */
class ShapeTextContainer : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param shapeText 关联的文本图形对象
     * @param parent 父窗口，默认为nullptr
     *
     * 初始化文本容器窗口，设置样式和布局。
     */
    ShapeTextContainer(ShapeText* shapeText, QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理文本容器窗口资源。
     */
    ~ShapeTextContainer();

    /**
     * @brief 调整容器大小
     *
     * 根据文本内容自动调整容器窗口大小，
     * 确保文本显示完整且美观。
     */
    void adjustSize();

public:
    /** @brief 文本输入控件 */
    ShapeTextInput* shapeTextInput;

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 绘制容器边框和背景，提供视觉反馈。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 鼠标移动事件
     * @param event 鼠标事件对象
     *
     * 处理容器窗口的拖拽移动。
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件对象
     *
     * 记录鼠标按下位置，用于拖拽计算。
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标释放事件
     * @param event 鼠标事件对象
     *
     * 释放鼠标后设置焦点到文本输入框。
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

    /**
     * @brief 显示事件
     * @param event 显示事件对象
     *
     * 窗口显示时激活并设置焦点。
     */
    void showEvent(QShowEvent* event) override;

private:
    /** @brief 关联的文本图形对象 */
    ShapeText* shapeText;

    /** @brief 鼠标按下时的位置（用于拖拽计算） */
    QPointF pressPos;
};