/**
 * @file WinLongTip.h
 * @brief 长截图提示悬浮窗
 * @details 在 WinLong 长截图模式下，跟随鼠标显示“start”提示的圆形悬浮窗。
 */
#pragma once

#include <QMainWindow>

class WinLongTip : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针，通常为 WinLong
     */
    explicit WinLongTip(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~WinLongTip();

    /**
     * @brief 更新悬浮窗位置
     * @param nativePos 当前鼠标逻辑坐标
     */
    void mouseMove(const QPoint& nativePos);

protected:
    /**
     * @brief 绘制事件
     * @param event 绘图事件
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 关闭事件
     * @param event 关闭事件
     */
    void closeEvent(QCloseEvent* event) override;
};