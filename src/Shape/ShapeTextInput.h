/**
 * @file ShapeTextInput.h
 * @brief 文本输入控件类头文件
 *
 * 定义文本输入控件的接口和功能，继承于 QTextEdit，
 * 提供富文本输入、样式调整、焦点管理等交互功能。
 */

#pragma once

#include <QObject>
#include <QTextEdit>

class ShapeText;

/**
 * @brief 文本输入控件类 - 文本编辑核心组件
 *
 * 提供文本输入的富文本编辑功能，支持字体样式、颜色、
 * 大小调整，以及焦点管理和键盘交互。
 */
class ShapeTextInput : public QTextEdit
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param shapeText 关联的文本图形对象
     * @param parent 父控件，默认为nullptr
     *
     * 初始化文本输入控件，设置样式和行为。
     */
    ShapeTextInput(ShapeText* shapeText, QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理文本输入控件资源。
     */
    ~ShapeTextInput();

public:
protected:
    /**
     * @brief 焦点离开事件
     * @param event 焦点事件对象
     *
     * 处理焦点离开时的文本保存和容器清理逻辑。
     */
    void focusOutEvent(QFocusEvent* event) override;

    /**
     * @brief 显示事件
     * @param event 显示事件对象
     *
     * 控件显示时设置焦点到文本输入框。
     */
    void showEvent(QShowEvent* event) override;

    /**
     * @brief 滚轮事件
     * @param event 滚轮事件对象
     *
     * 处理鼠标滚轮事件，调整字体大小。
     */
    void wheelEvent(QWheelEvent* event) override;

private:
    /** @brief 是否显示文本光标 */
    bool showTextInputCursor{ true };

    /** @brief 关联的文本图形对象 */
    ShapeText* shapeText;
};