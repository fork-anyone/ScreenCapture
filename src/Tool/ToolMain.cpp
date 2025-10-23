/**
 * @file ToolMain.cpp
 * @brief 主工具栏实现
 *
 * 实现主工具栏的全部逻辑，包括按钮创建、事件处理、位置定位、
 * 撤销/重做状态管理及与 Canvas 的交互。
 */

#include <QWindow>
#include <QHBoxLayout>
#include <QToolTip>
#include "../App/App.h"
#include "../App/Util.h"
#include "../App/Lang.h"
#include "../Win/WinPin.h"
#include "../Win/WinFull.h"
#include "../Win/CutMask.h"
#include "../Win/Canvas.h"
#include "ToolMain.h"
#include "ToolSub.h"
#include "Btn.h"
#include "BtnCheck.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 *
 * 初始化窗口、布局、按钮，根据用户配置或默认列表创建工具栏。
 */
ToolMain::ToolMain(QWidget* parent) : ToolBase(parent)
{
    initWindow();
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(4, 2, 4, 2);

    const auto tools = App::getTool();
    if (tools.isEmpty()) {
        // 无配置时使用默认工具
        initDefaultTool(layout);
        setFixedSize(14 * btnW + 8, 32);
    }
    else {
        int btnCount{ 0 };
        for (size_t i = 0; i < tools.size(); ++i) {
            if (tools[i] == "|") {
                splitters.push_back(static_cast<int>(i) - static_cast<int>(splitters.size()));
            }
            else {
                QWidget* btn = getTool(tools[i]);
                if (btn) {
                    layout->addWidget(btn);
                    btnCount += 1;
                }
            }
        }
        setFixedSize(btnCount * btnW + 8, 32);
    }
    setLayout(layout);

    // 固定窗口模式下禁用固定按钮
    if (qobject_cast<WinPin*>(parent)) {
        setBtnEnable("pin", false);
    }
}

/**
 * @brief 析构函数
 */
ToolMain::~ToolMain()
{
}

/**
 * @brief 设置按钮可用状态
 * @param name 按钮名称
 * @param flag true 启用，false 禁用
 */
void ToolMain::setBtnEnable(const QString& name, bool flag)
{
    const auto btns = findChildren<Btn*>();
    for (auto* b : btns) {
        if (b->name == name) {
            b->setEnable(flag);
            break;
        }
    }
}

/**
 * @brief 确认并调整工具栏最佳显示位置
 *
 * 根据截图窗口及屏幕边界，自动计算工具栏应显示在：
 * 1. 截图区域右下角（优先）
 * 2. 截图区域右上角（空间不足）
 * 3. 截图区域内（上下均不足）
 * 并更新 posState 供后续逻辑使用。
 */
void ToolMain::confirmPos()
{
    auto* full = static_cast<WinFull*>(parent());
    if (!full) return;

    const QRect& rectMask = full->cutMask->rectMask;
    const QPoint br = full->mapToGlobal(rectMask.bottomRight());
    const QPoint tr = full->mapToGlobal(rectMask.topRight());
    const QPoint tl = full->mapToGlobal(rectMask.topLeft());

    int left  = br.x() - width();
    int top   = br.y() + 6;

    const int heightSpan = 6 * 3 + height() * 2; // 预留缝隙
    QScreen* screen = QGuiApplication::screenAt(QPoint(br.x(), br.y() + heightSpan));

    if (screen) {
        // 右下角
        if (!QGuiApplication::screenAt(QPoint(left, top))) {
            left = screen->geometry().left();
        }
    }
    else {
        // 右上角
        screen = QGuiApplication::screenAt(QPoint(tr.x(), tr.y() - heightSpan));
        if (screen) {
            top   = tr.y() - height() - 6;
            posState = 1;
            if (!QGuiApplication::screenAt(QPoint(left, tr.y() - heightSpan))) {
                left = screen->geometry().left();
            }
        }
        else {
            // 截图区域内
            top   = br.y() - height() - 6;
            posState = 2;
            screen = QGuiApplication::screenAt(QPoint(br.x(), top));
            if (!QGuiApplication::screenAt(QPoint(left, top))) {
                left = screen->geometry().left();
            }
        }
    }
    move(left, top);
}

/**
 * @brief 复选按钮状态变化回调
 * @param btn 状态变化的按钮
 *
 * 切换当前绘图工具，并同步打开或关闭子工具栏 ToolSub。
 * 更新父窗口光标及状态。
 */
void ToolMain::btnCheckChange(BtnCheck* btn)
{
    auto* win = static_cast<WinBase*>(parent());
    if (!win) return;

    if (win->toolSub) {
        win->toolSub->close();
    }
    else {
        if (posState == 1 || posState == 2) {
            move(x(), y() - height() - 12);
        }
    }

    if (!btn->isChecked) {
        win->state = State::tool;
        win->toolSub = nullptr;
        if (posState == 1 || posState == 2) {
            move(x(), y() + height() + 12);
        }
        return;
    }

    // 取消其他按钮的选中状态
    const auto btns = findChildren<BtnCheck*>();
    for (auto* b : btns) {
        if (b == btn) continue;
        if (b->isChecked) {
            b->isChecked = false;
            b->update();
        }
    }

    win->state = btn->state;
    win->setCursor(btn->state == State::text ? Qt::IBeamCursor : Qt::CrossCursor);

    btnCheckedCenterX = btn->x() + btn->width() / 2;
    win->toolSub = new ToolSub(win);
    update();
}

/**
 * @brief 普通按钮点击回调
 * @param btn 被点击的按钮
 *
 * 处理撤销、重做、保存、复制、固定、关闭等操作。
 */
void ToolMain::btnClick(Btn* btn)
{
    auto* win = static_cast<WinBase*>(parent());
    if (!win) return;

    if (btn->name == "clipboard") {
        win->saveToClipboard();
    }
    else if (btn->name == "save") {
        win->saveToFile();
    }
    else if (btn->name == "undo") {
        win->canvas->undo();
    }
    else if (btn->name == "redo") {
        win->canvas->redo();
    }
    else if (btn->name == "pin") {
        if (auto* winFull = dynamic_cast<WinFull*>(parent())) {
            winFull->pin();
        }
    }
    else if (btn->name == "close") {
        win->close();
        qApp->exit(1);
    }
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 绘制白色背景、蓝色边框及分隔线。
 */
void ToolMain::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    auto font = Util::getIconFont(15);
    font->setPixelSize(15);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.setFont(*font);

    QPen pen;
    pen.setColor(QColor(22, 118, 255));
    pen.setWidthF(border);
    painter.setPen(pen);
    painter.setBrush(Qt::white);
    painter.drawRect(rect().toRectF().adjusted(border, border, -border, -border));

    // 绘制分隔线
    painter.setPen(QColor(190, 190, 190));
    const int y1 = height() - 9;
    if (App::getTool().isEmpty()) {
        // 默认分隔线
        int x = 4 + 8 * btnW + 0.5;
        painter.drawLine(x, 9, x, y1);
        x = 4 + 10 * btnW + 0.5;
        painter.drawLine(x, 9, x, y1);
    }
    else {
        for (int idx : splitters) {
            int x = 4 + idx * btnW + 0.5;
            painter.drawLine(x, 9, x, y1);
        }
    }
}

/**
 * @brief 关闭事件
 * @param event 关闭事件对象
 *
 * 关闭子工具栏并清理自身。
 */
void ToolMain::closeEvent(QCloseEvent* event)
{
    auto* win = static_cast<WinBase*>(parent());
    if (win && win->toolSub) {
        win->toolSub->close();
    }
    deleteLater();
    win->toolMain = nullptr;
}

/**
 * @brief 根据工具名称创建按钮
 * @param toolName 工具名称
 * @return 对应按钮指针，未识别返回 nullptr
 */
QWidget* ToolMain::getTool(const QString& toolName)
{
    if (toolName == "rect")    return new BtnCheck("rect",    QChar(0xe8e8), this, State::rect);
    if (toolName == "ellipse") return new BtnCheck("ellipse", QChar(0xe6bc), this, State::ellipse);
    if (toolName == "arrow")   return new BtnCheck("arrow",   QChar(0xe603), this, State::arrow);
    if (toolName == "number")  return new BtnCheck("number",  QChar(0xe776), this, State::number);
    if (toolName == "line")    return new BtnCheck("line",    QChar(0xe601), this, State::line);
    if (toolName == "text")    return new BtnCheck("text",    QChar(0xe6ec), this, State::text);
    if (toolName == "mosaic")  return new BtnCheck("mosaic",  QChar(0xe82e), this, State::mosaic);
    if (toolName == "eraser")  return new BtnCheck("eraser",  QChar(0xe6be), this, State::eraser);
    if (toolName == "undo")    return new Btn("undo",  QChar(0xed85), false, this);
    if (toolName == "redo")    return new Btn("redo",  QChar(0xed8a), false, this);
    if (toolName == "pin")     return new Btn("pin",   QChar(0xe6a3), this);
    if (toolName == "clipboard") return new Btn("clipboard", QChar(0xe87f), this);
    if (toolName == "save")    return new Btn("save",  QChar(0xe6c0), this);
    if (toolName == "close")   return new Btn("close", QChar(0xe6e7), this);
    return nullptr;
}

/**
 * @brief 初始化默认工具栏
 * @param layout 水平布局指针
 *
 * 添加默认的 8 个图形工具及 6 个操作按钮。
 */
void ToolMain::initDefaultTool(QHBoxLayout* layout)
{
    layout->addWidget(new BtnCheck("rect",    QChar(0xe8e8), this, State::rect));
    layout->addWidget(new BtnCheck("ellipse", QChar(0xe6bc), this, State::ellipse));
    layout->addWidget(new BtnCheck("arrow",   QChar(0xe603), this, State::arrow));
    layout->addWidget(new BtnCheck("number",  QChar(0xe776), this, State::number));
    layout->addWidget(new BtnCheck("line",    QChar(0xe601), this, State::line));
    layout->addWidget(new BtnCheck("text",    QChar(0xe6ec), this, State::text));
    layout->addWidget(new BtnCheck("mosaic",  QChar(0xe82e), this, State::mosaic));
    layout->addWidget(new BtnCheck("eraser",  QChar(0xe6be), this, State::eraser));
    layout->addWidget(new Btn("undo",  QChar(0xed85), false, this));
    layout->addWidget(new Btn("redo",  QChar(0xed8a), false, this));
    layout->addWidget(new Btn("pin",   QChar(0xe6a3), this));
    layout->addWidget(new Btn("clipboard", QChar(0xe87f), this));
    layout->addWidget(new Btn("save",  QChar(0xe6c0), this));
    layout->addWidget(new Btn("close", QChar(0xe6e7), this));
}