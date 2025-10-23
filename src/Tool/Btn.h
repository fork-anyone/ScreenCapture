#pragma once

#include "BtnBase.h"

/**
 * @file Btn.h
 * @brief 普通按钮控件
 *
 * 提供可点击的普通按钮，支持启用/禁用状态切换。
 * 继承自BtnBase，实现禁用状态下的样式和行为调整。
 */
class Btn : public BtnBase
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param name   按钮名称（用于内部识别）
     * @param icon   图标字符（字体图标）
     * @param isEnable 是否启用，默认为true
     * @param parent 父窗口指针，默认为nullptr
     */
    Btn(const QString& name, const QChar& icon, bool isEnable = true, QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~Btn();

    /**
     * @brief 设置按钮启用状态
     * @param flag true启用，false禁用
     */
    void setEnable(bool flag);

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 根据启用/禁用状态绘制不同样式。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件对象
     *
     * 左键点击向上传递，右键点击退出程序。
     */
    void mousePressEvent(QMouseEvent* event) override;

private:
    /** @brief 是否启用 */
    bool isEnable;
};