/**
 * @file ShapeMosaicRect.cpp
 * @brief 马赛克矩形图形实现文件
 *
 * 实现马赛克矩形图形的绘制、交互控制和像素化逻辑。
 * 提供矩形区域马赛克涂抹功能，通过缩放和重采样实现像素化效果。
 */

#include <QPainter>
#include <QWindow>

#include "ShapeMosaicRect.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"
#include "../App/Util.h"

ShapeMosaicRect::ShapeMosaicRect(QObject* parent) : ShapeRectBase(parent)
{
    isFill = true;
    createMosaicImg();
}

ShapeMosaicRect::~ShapeMosaicRect()
{
}

/**
 * @brief 绘制控制点
 * @param painter Qt绘图对象
 *
 * 绘制马赛克矩形的控制点和虚线边框，
 * 用于调整矩形区域的大小和位置。
 */
void ShapeMosaicRect::paintDragger(QPainter* painter)
{
    ShapeRectBase::paintDragger(painter);
    QPen pen;
    pen.setColor(Qt::black);
    pen.setWidth(1);
    pen.setStyle(Qt::CustomDashLine);
    pen.setDashPattern({ 3,3 });
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(shape);
}

/**
 * @brief 绘制马赛克矩形
 * @param painter Qt绘图对象
 *
 * 根据当前状态绘制马赛克效果：
 * - 就绪模式：显示已生成的马赛克图像
 * - 预览模式：实时显示涂抹区域
 */
void ShapeMosaicRect::paint(QPainter* painter)
{
    bool flag = shape.isEmpty();
    if (flag) return;
    if (state != ShapeState::ready) {
        auto win = (WinBase*)parent();
        auto dpr = win->devicePixelRatio();
        imgPatch = mosaicImg.copy(shape.left() * dpr,shape.top() * dpr,shape.width() * dpr,shape.height() * dpr);
    }
    painter->drawImage(shape.topLeft(), imgPatch);
}

/**
 * @brief 创建马赛克图像
 *
 * 根据当前画布内容生成马赛克效果图像：
 * 1. 先绘制当前所有图形到背景图像
 * 2. 对背景图像进行缩放和像素化处理
 * 3. 生成最终的马赛克效果图像
 */
void ShapeMosaicRect::createMosaicImg()
{
    auto win = (WinBase*)parent();
    auto winImg = win->canvas->imgBg.copy();
    {
        QPainter painter(&winImg);
        for (auto& s : win->canvas->shapes)
        {
            if (s->state != ShapeState::undo) {
                s->paint(&painter);
            }
        }
    }
    winImg.setDevicePixelRatio(1.0);
    QImage mosaicPixs = winImg.scaled(winImg.width() / mosaicRectSize, winImg.height() / mosaicRectSize,
        Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    mosaicImg = winImg.copy();
    QPainter painter(&mosaicImg);
    painter.setPen(Qt::NoPen);
    for (int x = 0; x < mosaicPixs.width(); x++)
    {
        auto xPos = x * mosaicRectSize;
        for (int y = 0; y < mosaicPixs.height(); y++)
        {
            auto c = mosaicPixs.pixelColor(x, y);
            painter.setBrush(c);
            QRectF mRect(xPos, y * mosaicRectSize, mosaicRectSize, mosaicRectSize);
            painter.drawRect(mRect);
        }
    }
    auto dpr = win->canvas->imgBg.devicePixelRatio();
    mosaicImg.setDevicePixelRatio(dpr);
}