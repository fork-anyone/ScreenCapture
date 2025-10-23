/**
 * @file ShapeTextInput.cpp
 * @brief 文本输入控件实现文件
 *
 * 实现文本输入控件的样式设置、焦点管理、键盘交互和
 * 文本保存逻辑，提供完整的文本编辑体验。
 */

#include <QPainter>
#include <QApplication>
#include <Windows.h>
#include <QTimer>
#include <QWindow>

#include "ShapeTextInput.h"
#include "../Win/WinBase.h"
#include "../Win/Canvas.h"
#include "../App/Util.h"

ShapeTextInput::ShapeTextInput(ShapeText* shapeText, QWidget* parent)
    : QTextEdit(parent), shapeText{shapeText}
{
    setAttribute(Qt::WA_TranslucentBackground, true);
    setFrameStyle(QFrame::NoFrame);
    setLineWrapMode(QTextEdit::NoWrap);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFocusPolicy(Qt::StrongFocus);

    auto f = Util::getTextFont(shapeText->fontSize);
    f->setWeight(shapeText->bold ? QFont::Bold : QFont::Normal);
    f->setItalic(shapeText->italic);
    setFont(*f);

    QString style{"color:%1;margin:0px;padding:0px;background:transparent;"};
    style = style.arg(shapeText->color.name());
    setStyleSheet(style);
}

ShapeTextInput::~ShapeTextInput()
{}

/**
 * @brief 焦点离开事件
 * @param event 焦点事件对象
 *
 * 处理焦点离开时的文本保存和容器清理逻辑：
 * - 如果文本为空，删除文本图形和容器
 * - 如果文本非空，保存文本内容并销毁容器
 */
void ShapeTextInput::focusOutEvent(QFocusEvent* event)
{
    auto p = (ShapeTextContainer*)parent();
    QWidget* widget = QApplication::widgetAt(QCursor::pos());
    if (p == widget) return;

    QTextEdit::focusOutEvent(event);
    auto cursor = textCursor();
    cursor.clearSelection();
    setTextCursor(cursor);

    auto win = (WinBase*)shapeText->parent();
    auto text = document()->toPlainText();
    if (text.isEmpty())
    {
        parent()->deleteLater();
        win->canvas->removeShapeCur();
    }
    else {
        shapeText->state = ShapeState::ready;
        shapeText->containerRect = parentWidget()->geometry();
        shapeText->text = text;
        win->canvas->paintShapeOnBoard(shapeText);
        shapeText->container->deleteLater();
        shapeText->container = nullptr;
        win->canvas->shapeCur = nullptr;
    }
}

/**
 * @brief 显示事件
 * @param event 显示事件对象
 *
 * 控件显示时自动设置焦点到文本输入框，准备编辑。
 */
void ShapeTextInput::showEvent(QShowEvent* event)
{
    QTextEdit::showEvent(event);
    setFocus();
}

/**
 * @brief 滚轮事件
 * @param event 滚轮事件对象
 *
 * 处理鼠标滚轮事件，向上滚动增大字体，向下滚动减小字体。
 */
void ShapeTextInput::wheelEvent(QWheelEvent* event)
{
    int delta = event->angleDelta().y();
    if (delta > 0) {
        shapeText->fontSize += 1;
    }
    else if (delta < 0) {
        shapeText->fontSize -= 1;
    }
    auto f = Util::getTextFont(shapeText->fontSize);
    f->setWeight(shapeText->bold ? QFont::Bold : QFont::Normal);
    f->setItalic(shapeText->italic);
    setFont(*f);

    auto p = (ShapeTextContainer*)parent();
    p->adjustSize();
}