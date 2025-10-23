/**
 * @file ShapeTextContainer.cpp
 * @brief 文本容器窗口实现文件
 *
 * 实现文本输入容器的绘制、交互控制和布局管理逻辑。
 * 提供文本编辑的弹出窗口功能，支持拖拽移动、大小调整等交互。
 */

#include <QPainter>
#include <Windows.h>
#include <QVBoxLayout>
#include <QWindow>

#include "ShapeTextInput.h"
#include "../Win/WinBase.h"
#include "ShapeTextContainer.h"
#include "ShapeText.h"

ShapeTextContainer::ShapeTextContainer(ShapeText* shapeText, QWidget* parent)
    : QWidget(parent), shapeText{shapeText}
{
    setAttribute(Qt::WA_TranslucentBackground, true);
    setAttribute(Qt::WA_InputMethodEnabled, true);
    setAttribute(Qt::WA_QuitOnClose, false);
    setFocusPolicy(Qt::StrongFocus);
    setCursor(Qt::SizeAllCursor);

    shapeTextInput = new ShapeTextInput(shapeText, this);
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(3,3,3,3);
    layout->setSpacing(0);
    layout->addWidget(shapeTextInput);
    setLayout(layout);

    connect(shapeTextInput->document(), &QTextDocument::contentsChanged,
            this, &ShapeTextContainer::adjustSize);
}

ShapeTextContainer::~ShapeTextContainer()
{
}

/**
 * @brief 调整容器大小
 *
 * 根据文本内容自动调整容器窗口大小，
 * 确保文本显示完整且美观。
 */
void ShapeTextContainer::adjustSize()
{
    auto doc = shapeTextInput->document();
    doc->adjustSize();
    setFixedSize(doc->size().toSize() + QSize(6,6));
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 绘制容器边框，提供视觉反馈和美观效果。
 */
void ShapeTextContainer::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(QColor(0, 0, 0, 1));
    painter.setPen(Qt::NoPen);
    painter.drawRect(rect());

    QPen pen;
    pen.setColor(shapeText->color);
    pen.setStyle(Qt::CustomDashLine);
    pen.setDashPattern({ 3,3 });
    pen.setWidth(1);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    QRectF rect(1, 1, width() - 2, height() - 2);
    painter.drawRect(rect);
}

/**
 * @brief 鼠标移动事件
 * @param event 鼠标事件对象
 *
 * 处理容器窗口的拖拽移动，实时更新窗口位置。
 */
void ShapeTextContainer::mouseMoveEvent(QMouseEvent* event)
{
    auto win = (WinBase*)window();
    if (event->buttons() & Qt::LeftButton) {
        auto pos = mapToParent(event->pos());
        auto span = pos - pressPos;
        auto p = mapToParent(QPoint(0, 0)) + span;
        move(p.x(), p.y());
        pressPos = pos;
    }
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件对象
 *
 * 记录鼠标按下位置，用于后续拖拽计算。
 */
void ShapeTextContainer::mousePressEvent(QMouseEvent* event)
{
    pressPos = mapToParent(event->pos());
}

/**
 * @brief 鼠标释放事件
 * @param event 鼠标事件对象
 *
 * 释放鼠标后设置焦点到文本输入框，准备编辑。
 */
void ShapeTextContainer::mouseReleaseEvent(QMouseEvent* event)
{
    shapeTextInput->setFocus();
}

/**
 * @brief 显示事件
 * @param event 显示事件对象
 *
 * 窗口显示时激活窗口并设置焦点到文本输入框。
 */
void ShapeTextContainer::showEvent(QShowEvent* event)
{
    raise();
    activateWindow();
    shapeTextInput->setFocus();
}