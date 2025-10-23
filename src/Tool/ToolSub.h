#pragma once
#include <QWidget>
#include "ToolBase.h"

/**
 * @file ToolSub.h
 * @brief 子工具栏
 *
 * 作为 ToolMain 的二级工具栏，随当前选中的图形工具动态生成，
 * 提供线宽、颜色、填充等额外设置项，并带小三角指向主工具栏按钮。
 */
class StrokeCtrl;
class ColorCtrl;

class ToolSub : public ToolBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    ToolSub(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~ToolSub();

    /**
     * @brief 获取指定复选按钮的选中状态
     * @param btnName 按钮名称
     * @return true 选中，false 未选中
     */
    bool getSelectState(const QString& btnName);

    /**
     * @brief 获取当前选中的颜色
     * @return 当前 ColorCtrl 选中的 QColor
     */
    QColor getColor();

    /**
     * @brief 获取当前线宽
     * @return 当前 StrokeCtrl 的值
     */
    int getStrokeWidth();

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 绘制带小三角的白色背景，指向主工具栏按钮。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 关闭事件
     * @param event 关闭事件对象
     *
     * 清理自身并通知父窗口。
     */
    void closeEvent(QCloseEvent* event) override;

private:
    /**
     * @brief 计算并设置子工具栏的初始位置
     *
     * 根据主工具栏按钮位置计算最佳显示位置，确保小三角指向准确。
     */
    void initPos();

private:
    /** @brief 线宽滑块控件 */
    StrokeCtrl* strokeCtrl{ nullptr };

    /** @brief 颜色选择控件 */
    ColorCtrl* colorCtrl{ nullptr };

    /** @brief 小三角水平偏移（px） */
    int triangleX{ 0 };
};