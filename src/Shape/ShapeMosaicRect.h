/**
 * @file ShapeMosaicRect.h
 * @brief 马赛克矩形图形类头文件
 *
 * 定义马赛克矩形图形的接口和功能，继承于 ShapeRectBase，
 * 实现矩形区域像素化涂抹功能。
 */

#pragma once

#include <QMouseEvent>
#include <QPainter>
#include <QObject>
#include "ShapeRectBase.h"

/**
 * @brief 马赛克矩形图形类 - 实现矩形区域像素化功能
 *
 * 提供矩形区域马赛克涂抹功能，支持在截图上进行局部像素化处理。
 * 通过缩放和重采样实现马赛克效果，保持底层图像可见。
 */
class ShapeMosaicRect:public ShapeRectBase
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父对象，默认为nullptr
     *
     * 初始化马赛克矩形图形对象，创建马赛克图像。
     */
    ShapeMosaicRect(QObject* parent = nullptr);

    /**
     * @brief 析构函数
     *
     * 清理马赛克矩形图形资源。
     */
    ~ShapeMosaicRect();

    /**
     * @brief 绘制马赛克矩形
     * @param painter Qt绘图对象
     *
     * 根据当前状态绘制马赛克效果：
     * - 就绪模式：显示已生成的马赛克图像
     * - 预览模式：实时显示涂抹区域
     */
    void paint(QPainter* painter) override;

    /**
     * @brief 绘制控制点
     * @param painter Qt绘图对象
     *
     * 绘制马赛克矩形的控制点和虚线边框，
     * 用于调整矩形区域的大小和位置。
     */
    void paintDragger(QPainter* painter) override;

private:
    /**
     * @brief 创建马赛克图像
     *
     * 根据当前画布内容生成马赛克效果图像，
     * 通过缩放和重采样实现像素化效果。
     */
    void createMosaicImg();

private:
    /** @brief 马赛克效果图像 */
    QImage mosaicImg;

    /** @brief 马赛克图像块 */
    QImage imgPatch;

    /** @brief 马赛克块大小（像素） */
    int mosaicRectSize{ 18 };
};