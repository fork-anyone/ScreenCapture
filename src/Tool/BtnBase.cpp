/**
 * @file BtnBase.cpp
 * @brief 按钮基类实现
 *
 * 实现按钮基类的通用行为，包括悬停提示、光标样式、尺寸固定等。
 */

#include <QToolTip>
#include <QCursor>
#include <QEnterEvent>
#include <QEvent>
#include "App/Lang.h"
#include "BtnBase.h"

/**
 * @brief 构造函数
 * @param name   按钮名称
 * @param icon   图标字符
 * @param parent 父窗口指针
 *
 * 初始化按钮尺寸、光标、事件过滤等通用属性。
 */
BtnBase::BtnBase(const QString& name, const QChar& icon, QWidget* parent)
    : QWidget(parent), name{ name }, icon{ icon }
{
    setMouseTracking(true);               // 启用鼠标跟踪
    setAttribute(Qt::WA_Hover);         // 启用悬停事件
    setCursor(Qt::PointingHandCursor);  // 手型光标
    setFocusPolicy(Qt::StrongFocus);    // 键盘焦点
    setFixedSize(32, 28);               // 固定尺寸
}

/**
 * @brief 析构函数
 */
BtnBase::~BtnBase()
{
}

/**
 * @brief 鼠标进入事件
 * @param event 进入事件对象
 *
 * 显示多语言提示并更新悬停状态。
 */
void BtnBase::enterEvent(QEnterEvent* event)
{
    if (!isHover) {
        const QString tip = Lang::get(name);          // 多语言提示
        QToolTip::showText(QCursor::pos(), tip, this);
        isHover = true;
        update();                                     // 重绘按钮
    }
    QWidget::enterEvent(event);
}

/**
 * @brief 鼠标离开事件
 * @param event 离开事件对象
 *
 * 隐藏提示并重置悬停状态。
 */
void BtnBase::leaveEvent(QEvent* event)
{
    if (isHover) {
        QToolTip::hideText();
        isHover = false;
        update();
    }
    QWidget::leaveEvent(event);
}