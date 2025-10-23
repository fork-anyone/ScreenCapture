#pragma once
#include "BtnBase.h"
#include "../App/State.h"

/**
 * @file BtnCheck.h
 * @brief 复选按钮控件
 *
 * 提供可选中/取消选中的按钮，支持三种状态：未选中、悬停、选中。
 * 常用于切换工具模式或功能开关。
 */
class BtnCheck : public BtnBase
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param name      按钮名称
     * @param icon      图标字符
     * @param parent    父窗口指针，默认为 nullptr
     * @param state     关联的状态枚举，默认为 State::noState
     * @param isChecked 初始是否选中，默认为 false
     */
    BtnCheck(const QString& name,
             const QChar& icon,
             QWidget* parent = nullptr,
             const State state = State::noState,
             bool isChecked = false);

    /**
     * @brief 析构函数
     */
    ~BtnCheck();

    /** @brief 关联的状态枚举，用于标识按钮所代表的功能或模式 */
    State state;

    /** @brief 当前是否选中 */
    bool isChecked{ false };

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 根据选中/悬停状态绘制不同背景色与图标颜色。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件对象
     *
     * 左键点击时切换选中状态，并通知父ToolBase处理状态变更。
     */
    void mousePressEvent(QMouseEvent* event) override;
};