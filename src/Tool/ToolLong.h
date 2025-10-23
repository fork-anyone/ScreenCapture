#pragma once

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QPoint>
#include <QHBoxLayout>
#include <QToolTip>
#include "ToolBase.h"

/**
 * @file ToolLong.h
 * @brief 长截图工具栏
 *
 * 为长截图窗口提供简洁的功能按钮栏，支持动态工具配置、
 * 多语言提示及固定/取消固定等操作。
 */
class BtnBase;
class BtnCheck;
class ToolLong : public ToolBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    ToolLong(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~ToolLong();

    /**
     * @brief 按钮点击回调
     * @param btn 被点击的按钮
     *
     * 处理固定、剪贴板、保存、关闭等功能。
     */
    void btnClick(Btn* btn) override;

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件对象
     *
     * 绘制白色背景，无边框。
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
     * @brief 根据工具名称创建按钮
     * @param toolName 工具名称
     * @return 对应按钮实例，找不到返回 nullptr
     */
    QWidget* getTool(const QString& toolName);

    /**
     * @brief 初始化默认工具栏
     * @param layout 水平布局指针
     */
    void initDefaultTool(QHBoxLayout* layout);

private:
    /** @brief 是否置顶标志（预留） */
    bool topFlag{ false };

    /** @brief 工具按钮容器（预留） */
    std::vector<BtnBase> btns;

    /** @brief 分隔符位置列表（预留） */
    QList<int> splitters;

    /** @brief 位置状态（预留） */
    int posState{ -1 };
};