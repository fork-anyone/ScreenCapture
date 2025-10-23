/**
 * @file ColorCtrl.cpp
 * @brief 颜色选择控件实现
 *
 * 实现颜色图标的绘制、悬停提示、点击切换等功能逻辑。
 */

#include <QToolTip>
#include <QMouseEvent>
#include "../App/Lang.h"
#include "../App/App.h"
#include "../App/Util.h"
#include "ColorCtrl.h"

/**
 * @brief 构造函数
 * @param selectIndex 默认选中的颜色索引
 * @param parent      父窗口指针
 *
 * 初始化窗口属性、尺寸及事件过滤。
 */
ColorCtrl::ColorCtrl(int selectIndex, QWidget* parent)
    : selectedIndex{ selectIndex }
{
    setAttribute(Qt::WA_NoSystemBackground); // 无系统背景
    setAttribute(Qt::WA_Hover);              // 启用悬停
    setMouseTracking(true);                  // 跟踪鼠标
    setFocusPolicy(Qt::NoFocus);             // 不接受键盘焦点
    const int w = 8 * itemWidth;
    setFixedSize(w, 28);                    // 固定尺寸
}

/**
 * @brief 析构函数
 */
ColorCtrl::~ColorCtrl()
{
}

/**
 * @brief 获取当前选中的颜色
 * @return 对应索引的 QColor
 */
QColor ColorCtrl::getColor()
{
    const std::vector<QString> colorValues = getColors();
    return QColor(colorValues[selectedIndex]);
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 依次绘制 8 个圆形颜色图标，根据悬停或选中状态调整样式。
 */
void ColorCtrl::paintEvent(QPaintEvent* event)
{
    auto font = Util::getIconFont(15);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.setFont(*font);

    const std::vector<QString> colorValues = getColors();
    for (int j = 0; j < colorValues.size(); ++j) {
        QRect rect(j * itemWidth, 0, itemWidth, height());

        // 悬停高亮背景
        if (j == hoverIndex) {
            rect.adjust(0, 2, 0, -2);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(228, 238, 255));
            painter.drawRoundedRect(rect, 6, 6);
        }

        // 绘制图标
        painter.setPen(QColor(colorValues[j]));
        if (j == selectedIndex) {
            painter.drawText(rect, Qt::AlignCenter, QChar(0xe721)); // 实心圆
        }
        else {
            painter.drawText(rect, Qt::AlignCenter, QChar(0xe61d)); // 空心圆
        }
    }
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件对象
 *
 * 点击图标时更新选中索引并重绘控件。
 */
void ColorCtrl::mousePressEvent(QMouseEvent* event)
{
    if (hoverIndex != -1 && selectedIndex != hoverIndex) {
        selectedIndex = hoverIndex;
        update();  // 立即重绘
    }
}

/**
 * @brief 鼠标移动事件
 * @param event 鼠标事件对象
 *
 * 计算当前悬停图标索引，并显示对应颜色名称的多语言提示。
 */
void ColorCtrl::mouseMoveEvent(QMouseEvent* event)
{
    const int index = event->pos().x() / itemWidth;
    if (index != hoverIndex) {
        hoverIndex = index;
        update();
        if (hoverIndex >= 0 && hoverIndex < 8) {
            static const std::vector<QString> colorNames = {
                "red", "yellow", "green", "cyan",
                "blue", "purple", "pink", "black"
            };
            QToolTip::showText(QCursor::pos(), Lang::get(colorNames[hoverIndex]), this);
        }
    }
}

/**
 * @brief 鼠标离开事件
 * @param event 离开事件对象
 *
 * 清除悬停状态并重绘。
 */
void ColorCtrl::leaveEvent(QEvent* event)
{
    if (hoverIndex != -1) {
        hoverIndex = -1;
        update();
    }
}

/**
 * @brief 获取预定义颜色值列表
 * @return 8 个十六进制颜色字符串
 *
 * 定义红、黄、绿、青、蓝、紫、粉、黑八种常用颜色。
 */
std::vector<QString> ColorCtrl::getColors()
{
    return std::vector<QString>{
        "#CF1322",  // 红
        "#D48806",  // 黄
        "#389E0D",  // 绿
        "#13C2C2",  // 青
        "#0958D9",  // 蓝
        "#722ED1",  // 紫
        "#EB2F96",  // 粉
        "#000000"   // 黑
    };
}