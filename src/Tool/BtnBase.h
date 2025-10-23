#pragma once

#include <QWidget>

/**
 * @file BtnBase.h
 * @brief 按钮基类
 *
 * 定义所有工具按钮的公共接口与行为，包括图标显示、悬停提示、样式管理等。
 * 子类通过继承此基类即可获得统一的按钮外观与交互体验。
 */
class BtnBase : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param name   按钮名称，用于标识及多语言提示
     * @param icon   按钮图标字符（来自 iconfont.ttf）
     * @param parent 父窗口指针，默认为 nullptr
     */
    BtnBase(const QString& name, const QChar& icon, QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~BtnBase();

    /** @brief 按钮图标字符（来自图标字体） */
    QChar icon;

    /** @brief 按钮名称（用于多语言提示） */
    QString name;

    /** @brief 当前是否处于悬停状态 */
    bool isHover{ false };

protected:
    /**
     * @brief 鼠标进入事件
     * @param event 进入事件对象
     *
     * 显示悬停提示并触发重绘。
     */
    void enterEvent(QEnterEvent* event) override;

    /**
     * @brief 鼠标离开事件
     * @param event 离开事件对象
     *
     * 隐藏悬停提示并触发重绘。
     */
    void leaveEvent(QEvent* event) override;
};