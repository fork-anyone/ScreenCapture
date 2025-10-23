/**
 * @file BtnCheck.cpp
 * @brief 复选按钮控件实现
 *
 * 实现复选按钮的绘制、状态切换及事件通知。
 */

#include <QPainter>
#include <QMouseEvent>
#include "../App/Util.h"
#include "ToolBase.h"
#include "BtnCheck.h"

/**
 * @brief 构造函数
 * @param name      按钮名称
 * @param icon      图标字符
 * @param parent    父窗口指针
 * @param state     关联的状态
 * @param isChecked 初始选中状态
 */
BtnCheck::BtnCheck(const QString& name,
                   const QChar& icon,
                   QWidget* parent,
                   const State state,
                   bool isChecked)
    : BtnBase(name, icon, parent), state{ state }, isChecked{ isChecked }
{
}

/**
 * @brief 析构函数
 */
BtnCheck::~BtnCheck()
{
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 根据三种状态绘制不同样式：
 * - 选中：蓝色背景 + 蓝色图标
 * - 悬停：浅蓝背景 + 黑色图标
 * - 普通：白色背景 + 黑色图标
 */
void BtnCheck::paintEvent(QPaintEvent* event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    auto r = rect().adjusted(2, 2, -2, -2);
    p.setPen(Qt::NoPen);

    auto font = Util::getIconFont(15);
    p.setFont(*font);

    if (isChecked) {
        // 选中状态
        p.setBrush(QColor(228, 238, 255));
        p.drawRoundedRect(r, 6, 6);
        p.setPen(QColor(9, 88, 217));  // 蓝色图标
    }
    else if (isHover) {
        // 悬停状态
        p.setBrush(QColor(228, 238, 255));
        p.drawRoundedRect(r, 6, 6);
        p.setPen(QColor(33, 33, 33));
    }
    else {
        // 普通状态
        p.setBrush(Qt::white);
        p.drawRoundedRect(r, 6, 6);
        p.setPen(QColor(33, 33, 33));
    }

    p.setBrush(Qt::NoBrush);
    p.drawText(r, Qt::AlignCenter, icon);
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件对象
 *
 * 左键点击切换选中状态，并通知父工具栏处理状态变更。
 */
void BtnCheck::mousePressEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        isChecked = !isChecked;
        update();  // 立即重绘

        ToolBase* toolBase = dynamic_cast<ToolBase*>(parent());
        if (toolBase)
            toolBase->btnCheckChange(this);
    }
    else {
        // 右键退出（调试用途）
        qApp->exit(2);
    }
}