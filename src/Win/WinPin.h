/**
 * @file WinPin.h
 * @brief 钉图窗口类
 * @details 将截图结果以置顶窗口形式展示，支持标注、缩放、移动、保存等功能。
 */
#pragma once

#include <QWidget>
#include <QMenu>
#include <QAction>
#include "WinBase.h"

class WinPinBtns;

class WinPin : public WinBase
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param pos 初始位置
     * @param img 待展示图像
     * @param parent 父窗口指针
     */
    WinPin(const QPoint& pos, QImage& img, QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~WinPin() override;

    /**
     * @brief 重置工具栏状态或缩放
     */
    void resetTool();

    /** @brief 当前缩放比例 */
    qreal scaleNum{ 1.0 };

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void moveEvent(QMoveEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

    /**
     * @brief 获取当前展示图像（用于保存或复制）
     * @return 合成后的图像
     */
    QImage getTargetImg() override;

private:
    /**
     * @brief 初始化窗口属性与样式
     */
    void initWindow();

private:
    /** @brief 鼠标按下时的窗口偏移 */
    QPointF posPress;

    /** @brief 控制按钮面板 */
    WinPinBtns* btns{ nullptr };

    /** @brief 初始尺寸，用于缩放计算 */
    QSize initSize;
};