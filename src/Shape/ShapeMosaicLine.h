/**
 * @file ShapeMosaicLine.h
 * @brief 马赛克线条图形类头文件
 *
 * 定义马赛克线条图形的接口和功能，继承于 ShapeLineBase，
 * 实现自由曲线马赛克涂抹和局部区域像素化功能。
 */

#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include <QPainterPath>
#include "ShapeLineBase.h"

/**
 * @brief 马赛克线条图形类 - 实现自由曲线马赛克涂抹功能
 *
 * 提供自由曲线马赛克涂抹功能，支持在截图上进行局部像素化处理。
 * 通过缩放和重采样实现马赛克效果，保持底层图像可见。
 */
class ShapeMosaicLine:public ShapeLineBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化马赛克线条图形对象，创建马赛克图像。
     */
    ShapeMosaicLine(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理马赛克线条图形资源。
     */
    ~ShapeMosaicLine();

    /**
     * @brief 绘制马赛克线条
     * @param painter Qt绘图对象
     *
     * 根据当前状态绘制马赛克效果，包括：
     * - 预览模式：显示涂抹区域
     * - 就绪模式：显示马赛克结果
     */
    void paint(QPainter* painter) override;

    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 完成马赛克涂抹，生成最终马赛克图像。
     */
    bool mouseRelease(QMouseEvent* event) override;

    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * @return bool 事件是否被处理
     *
     * 开始创建马赛克线条或进入调整模式。
     */
    bool mousePress(QMouseEvent* event) override;

private:
    /**
     * @brief 擦除路径区域
     * @param img 目标图像指针
     *
     * 在目标图像上擦除当前路径区域，用于生成马赛克遮罩。
     */
    void erasePath(QImage* img);

    /**
     * @brief 创建马赛克图像
     *
     * 根据当前画布内容生成马赛克效果图像，
     * 通过缩放和重采样实现像素化效果。
     */
    void createMosaicImg();

private:
    /** @brief 马赛克块大小（像素） */
    int mosaicRectSize{ 18 };

    /** @brief 马赛克图像块 */
    QImage imgPatch;

    /** @brief 原始窗口图像 */
    QImage winImg;

    /** @brief 马赛克效果图像 */
    QImage mosaicImg;

    /** @brief 路径包围矩形 */
    QRectF pathRect;
};