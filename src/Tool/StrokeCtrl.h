#pragma once

#include <QObject>
#include <QSlider>

/**
 * @file StrokeCtrl.h
 * @brief 线宽滑块控件
 *
 * 自定义水平滑块，用于调整绘制线宽。提供圆形滑柄、悬停提示、滚轮支持，
 * 并集成多语言提示文字。
 */
class StrokeCtrl : public QSlider
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param min    最小值
     * @param max    最大值
     * @param val    初始值
     * @param parent 父窗口指针
     */
    StrokeCtrl(int min, int max, int val, QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~StrokeCtrl();

    /** @brief 提示文字前缀，例如 "线宽：" */
    QString tipInfo;

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 绘制水平轨道与圆形滑柄，禁用状态下灰化。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 滚轮事件
     * @param event 滚轮事件对象
     *
     * 支持滚轮微调，每次 ±1。
     */
    void wheelEvent(QWheelEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件对象
     *
     * 左键点击定位滑柄，右键退出程序（调试）。
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标移动事件
     * @param event 鼠标事件对象
     *
     * 拖拽时实时更新滑柄位置与提示。
     */
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    /**
     * @brief 根据鼠标坐标设置滑块值
     * @param pos 鼠标在控件内的坐标
     */
    void setPosByMouse(const QPoint& pos);

    /**
     * @brief 计算滑柄中心 X 坐标
     * @return 当前值对应的 X 坐标
     */
    qreal getSliderXPos();

    /**
     * @brief 显示当前值的悬停提示
     */
    void setTip();
};
