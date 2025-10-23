#pragma once

#include <QObject>
#include <QImage>
#include <QPainter>
#include <QPaintEvent>

/**
 * @file CutMask.h
 * @brief 截图遮罩层 - 提供窗口识别、区域选择与调整
 * @details 该类负责在全屏截图模式下绘制半透明遮罩，并允许用户
 * 通过鼠标拖拽或窗口边缘自动识别来快速选择截图区域。支持实时
 * 调整截图区域大小、位置，并显示当前区域信息。
 */
class CutMask : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象指针，通常为 WinFull
     */
    explicit CutMask(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~CutMask();

    /**
     * @brief 鼠标按下事件处理
     * @param event 鼠标事件对象
     */
    void mousePress(QMouseEvent* event);

    /**
     * @brief 鼠标拖拽事件处理
     * @param event 鼠标事件对象
     */
    void mouseDrag(QMouseEvent* event);

    /**
     * @brief 鼠标移动事件处理
     * @param event 鼠标事件对象
     */
    void mouseMove(QMouseEvent* event);

    /**
     * @brief 绘制遮罩与区域信息
     * @param p Qt 绘图对象
     */
    void paint(QPainter& p);

    /**
     * @brief 根据坐标获取窗口句柄
     * @param pos 屏幕坐标
     * @return 对应窗口的 HWND，若无匹配返回 NULL
     */
    HWND getHwndByPos(const QPoint& pos);

public:
    /** @brief 当前截图区域矩形 */
    QRect rectMask;

private:
    /**
     * @brief 根据鼠标位置调整截图区域
     * @param pos 鼠标位置
     */
    void changeRectMask(const QPoint& pos);

    /**
     * @brief 根据坐标更新鼠标状态（边缘/角落调整）
     * @param x 横坐标
     * @param y 纵坐标
     */
    void changeMouseState(const int& x, const int& y);

    /**
     * @brief 移动截图区域
     * @param pos 当前鼠标位置
     */
    void moveMaskRect(const QPoint& pos);

    /**
     * @brief 初始化所有可见窗口矩形列表
     */
    void initWinRect();

private:
    /** @brief 当前屏幕所有可见窗口矩形列表 */
    QList<QRect> rectWins;

    /** @brief 对应窗口句柄列表，与 rectWins 一一对应 */
    QList<HWND> hwnds;

    /** @brief 当前鼠标状态（0-8，表示拖拽/调整类型） */
    uint mouseState{ 0 };

    /** @brief 鼠标按下时的初始位置 */
    QPoint posPress;

    /** @brief 遮罩边框线宽 */
    float maskStroke{ 1.5 };
};