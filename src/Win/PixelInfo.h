/**
 * @file PixelInfo.h
 * @brief 鼠标像素信息悬浮窗
 * @details 在全屏截图模式下，跟随鼠标移动实时展示当前像素颜色值、坐标及放大预览。
 */
#pragma once

#include <QWidget>

class PixelInfo : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针，通常传入 WinFull
     */
    explicit PixelInfo(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~PixelInfo();

    /**
     * @brief 处理鼠标移动，更新位置与内容
     * @param nativePos 当前鼠标在原始截图中的逻辑坐标
     */
    void mouseMove(const QPoint& nativePos);

protected:
    /**
     * @brief 绘制悬浮窗内容
     * @param event 绘图事件
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 窗口关闭事件，清理资源
     * @param event 关闭事件
     */
    void closeEvent(QCloseEvent* event) override;

private:
    /** @brief 当前鼠标在原始截图中的逻辑坐标 */
    QPoint nativePos;
};