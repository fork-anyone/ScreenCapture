/**
 * @file WinFull.h
 * @brief 全屏截图窗口类
 * @details 继承自 WinBase，实现全屏截图模式下的窗口管理、
 * 遮罩绘制、像素信息悬浮窗、区域选择与标注等功能。
 */
#pragma once
#include "WinBase.h"

class CutMask;
class PixelInfo;

class WinFull : public WinBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit WinFull(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~WinFull() override;

    /**
     * @brief 将当前截图区域生成钉图窗口
     */
    void pin();

public:
    /** @brief 像素信息悬浮窗指针 */
    PixelInfo* pixelInfo{ nullptr };

    /** @brief 截图遮罩层指针 */
    CutMask* cutMask{ nullptr };

protected:
    /**
     * @brief 绘制事件
     * @param event 绘图事件
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标移动事件
     * @param event 鼠标事件
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标释放事件
     * @param event 鼠标事件
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

    /**
     * @brief 窗口关闭事件
     * @param event 关闭事件
     */
    void closeEvent(QCloseEvent* event) override;

    /**
     * @brief 获取当前选区图像
     * @return 选区合成图像
     */
    QImage getTargetImg() override;

private:
    /**
     * @brief 初始化窗口属性、样式与焦点
     */
    void initWindow();
};