/**
 * @file WinLong.h
 * @brief 长截图窗口类
 * @details 提供滚动截图功能，自动滚动窗口并拼接多张截图，生成长图。
 */
#pragma once
#include "WinBase.h"

class CutMask;
class WinLongTip;
class ToolLong;

class WinLong : public WinBase
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit WinLong(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~WinLong() override;

    /**
     * @brief 生成钉图窗口（长图）
     */
    void pin();

public:
    /** @brief 截图遮罩层 */
    CutMask* cutMask{ nullptr };

    /** @brief 长截图提示窗口 */
    WinLongTip* winLongTip{ nullptr };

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
     * @brief 获取最终长图
     * @return 拼接后的长图
     */
    QImage getTargetImg() override;

private:
    /**
     * @brief 初始化窗口属性
     */
    void initWindow();

    /**
     * @brief 开始滚动截图
     */
    void startCap();

    /**
     * @brief 停止滚动截图
     */
    void stopCap();

    /**
     * @brief 定时器回调，触发滚动与截图
     */
    void timerFunc();

    /**
     * @brief 单步截图与拼接
     */
    void capStep();

    /**
     * @brief 初始化工具栏
     */
    void initTool();

    /**
     * @brief 初始化截图区域
     */
    void initArea();

private:
    /** @brief 首次检查标志，用于初始化比对区域 */
    bool firstCheck{ true };

    /** @brief 背景透明图像 */
    QImage imgBg;

    /** @brief 截图区域起点与尺寸（屏幕坐标） */
    int areaX{ 0 }, areaY{ 0 }, areaW{ 0 }, areaH{ 0 };

    /** @brief 上一次截图 */
    QImage img1;

    /** @brief 当前截图 */
    QImage img2;

    /** @brief 拼接结果图像 */
    QImage imgResult;

    /** @brief 滚动定时器 */
    QTimer* stepTimer{ nullptr };

    /** @brief 目标窗口句柄 */
    HWND targetHwnd{ nullptr };

    /** @brief 长截图工具栏 */
    ToolLong* tools{ nullptr };

    /** @brief 连续无变化次数，用于提示用户 */
    int dismissTime{ 0 };
};