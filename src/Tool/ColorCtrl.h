#pragma once
#include <QPainter>
#include <QMouseEvent>
#include <QWidget>

/**
 * @file ColorCtrl.h
 * @brief 颜色选择控件
 *
 * 提供一行预定义颜色图标的快速选择界面，支持鼠标悬停提示与选中指示。
 * 通过点击图标切换当前颜色，选中状态即时反馈。
 */
class ColorCtrl : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param selectIndex 默认选中的颜色索引（0-7）
     * @param parent      父窗口指针
     */
    ColorCtrl(int selectIndex, QWidget* parent);

    /**
     * @brief 析构函数
     */
    ~ColorCtrl();

    /**
     * @brief 获取当前选中的颜色
     * @return 对应索引的 QColor 对象
     */
    QColor getColor();

    /** @brief 当前选中的颜色索引（0-7） */
    int selectedIndex{ 0 };

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 绘制 8 个颜色图标，显示选中/悬停/普通三种状态。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件对象
     *
     * 点击图标时更新选中索引并重绘。
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标移动事件
     * @param event 鼠标事件对象
     *
     * 更新悬停索引并显示多语言颜色提示。
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标离开事件
     * @param event 离开事件对象
     *
     * 清除悬停状态并重绘。
     */
    void leaveEvent(QEvent* event) override;

private:
    /**
     * @brief 获取预定义颜色值列表
     * @return 8 个十六进制颜色字符串
     */
    std::vector<QString> getColors();

    /** @brief 单个颜色图标的宽度（px） */
    int itemWidth{ 26 };

    /** @brief 当前悬停的图标索引，-1 表示无悬停 */
    int hoverIndex{ -1 };
};