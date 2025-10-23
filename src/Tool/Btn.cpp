/**
 * @file Btn.cpp
 * @brief 普通按钮控件实现
 *
 * 实现Btn类，提供启用/禁用状态切换、样式绘制和事件处理。
 */

#include <QPainter>
#include <QMouseEvent>
#include "Btn.h"
#include "ToolBase.h"
#include "../App/Util.h"

/**
 * @brief 构造函数
 * @param name   按钮名称
 * @param icon   图标字符
 * @param isEnable 是否启用
 * @param parent 父窗口指针
 *
 * 初始化按钮状态，根据启用状态设置光标样式。
 */
Btn::Btn(const QString& name, const QChar& icon, bool isEnable, QWidget* parent)
    : BtnBase(name, icon, parent), isEnable{ isEnable }
{
    if (isEnable) {
        setCursor(Qt::PointingHandCursor);  // 启用时手型光标
    }
    else {
        setCursor(Qt::ArrowCursor);         // 禁用时箭头光标
    }
}

/**
 * @brief 析构函数
 */
Btn::~Btn()
{
}

/**
 * @brief 设置按钮启用状态
 * @param flag true启用，false禁用
 *
 * 状态变化时更新光标和重绘。
 */
void Btn::setEnable(bool flag)
{
    if (flag == isEnable) return;
    isEnable = flag;

    // 更新光标样式
    if (flag) {
        setCursor(Qt::PointingHandCursor);
    }
    else {
        setCursor(Qt::ArrowCursor);
    }
    update();  // 重绘
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 根据启用/禁用状态绘制不同背景色和图标颜色。
 */
void Btn::paintEvent(QPaintEvent* event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    auto r = rect().adjusted(2, 2, -2, -2);
    p.setPen(Qt::NoPen);

    auto font = Util::getIconFont(15);
    p.setFont(*font);

    if (isEnable) {
        // 启用状态：悬停高亮，正常白色
        p.setBrush(isHover ? QColor(228, 238, 255) : Qt::white);
        p.drawRoundedRect(r, 6, 6);
        p.setPen(QColor(33, 33, 33));  // 黑色文字
    }
    else {
        // 禁用状态：灰色文字
        p.setBrush(Qt::white);
        p.drawRoundedRect(r, 6, 6);
        p.setPen(QColor(180, 180, 180));
    }

    p.setBrush(Qt::NoBrush);
    p.drawText(r, Qt::AlignCenter, icon);
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件对象
 *
 * 左键点击时通知父ToolBase，右键点击直接退出程序。
 */
void Btn::mousePressEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        // 通知父工具栏处理点击
        ToolBase* toolBase = dynamic_cast<ToolBase*>(parent());
        if (toolBase)
            toolBase->btnClick(this);
    }
    else {
        // 右键退出（调试用途）
        qApp->exit(2);
    }
}