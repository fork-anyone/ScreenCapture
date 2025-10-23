#pragma once

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QPoint>
#include <QHBoxLayout>
#include <QToolTip>
#include "ToolBase.h"

/**
 * @file ToolMain.h
 * @brief 主工具栏
 *
 * 提供截图标注主窗口的完整工具栏，包括图形工具选择、撤销/重做、
 * 保存/复制、固定等功能按钮，支持动态工具配置及智能定位。
 */
class BtnBase;
class BtnCheck;

class ToolMain : public ToolBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    ToolMain(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~ToolMain();

    /**
     * @brief 设置按钮可用状态
     * @param name 按钮名称
     * @param flag true 启用，false 禁用
     */
    void setBtnEnable(const QString& name, bool flag);

    /**
     * @brief 确认并调整工具栏最佳显示位置
     *
     * 根据截图窗口及屏幕边界，自动决定工具栏显示在截图区域
     * 右下、右上或内部，避免超出屏幕。
     */
    void confirmPos();

    /**
     * @brief 复选按钮状态变化回调
     * @param btn 状态变化的按钮
     *
     * 切换当前绘图工具，并打开/关闭对应子工具栏。
     */
    void btnCheckChange(BtnCheck* btn) override;

    /**
     * @brief 普通按钮点击回调
     * @param btn 被点击的按钮
     *
     * 处理撤销、重做、保存、复制、固定、关闭等操作。
     */
    void btnClick(Btn* btn) override;

public:
    /** @brief 当前选中按钮的中心 X 坐标，用于子工具栏定位 */
    int btnCheckedCenterX{ 0 };

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 绘制白色背景、蓝色边框及分隔线。
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 关闭事件
     * @param event 关闭事件对象
     *
     * 关闭子工具栏并清理自身。
     */
    void closeEvent(QCloseEvent* event) override;

private:
    /**
     * @brief 根据工具名称获取按钮实例
     * @param toolName 工具名称
     * @return 对应按钮指针，未识别返回 nullptr
     */
    QWidget* getTool(const QString& toolName);

    /**
     * @brief 初始化默认工具栏
     * @param layout 水平布局指针
     *
     * 添加默认图形工具及操作按钮到布局。
     */
    void initDefaultTool(QHBoxLayout* layout);

private:
    /** @brief 工具栏是否置顶（预留） */
    bool topFlag{ false };

    /** @brief 所有按钮容器（预留） */
    std::vector<BtnBase> btns;

    /** @brief 分隔符索引列表 */
    QList<int> splitters;

    /** @brief 工具栏位置状态（-1 未确定） */
    int posState{ -1 };
};