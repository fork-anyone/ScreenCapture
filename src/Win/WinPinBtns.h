/**
 * @file WinPinBtns.h
 * @brief 钉图窗口顶部按钮控件
 * @details 提供关闭与工具栏切换按钮的悬浮控件，支持悬停高亮。
 */
#pragma once
#include <QPainter>
#include <QWidget>

class WinPinBtns : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针，通常为 WinPin
     */
    explicit WinPinBtns(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~WinPinBtns();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    /** @brief 当前悬停按钮索引，-1 表示无悬停 */
    int hoverIndex{ -1 };
};