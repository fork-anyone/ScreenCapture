/**
 * @file ToolLong.cpp
 * @brief 长截图工具栏实现
 *
 * 实现长截图窗口顶部工具栏，动态加载用户配置或默认按钮，
 * 提供固定、复制、保存、关闭等功能。
 */

#include <QWindow>
#include <QHBoxLayout>
#include "../App/App.h"
#include "../App/Util.h"
#include "../App/Lang.h"
#include "../Win/WinLong.h"
#include "../Win/CutMask.h"
#include "ToolLong.h"
#include "Btn.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 *
 * 初始化窗口、布局及按钮，根据用户配置动态生成工具栏。
 */
ToolLong::ToolLong(QWidget* parent) : ToolBase(parent)
{
    initWindow();  // 调用基类初始化
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(4, 2, 4, 2);

    const auto tools = App::getTool();
    if (tools.isEmpty()) {
        // 未配置时加载默认按钮
        initDefaultTool(layout);
        setFixedSize(4 * btnW + 8, 32);
    }
    else {
        int btnCount{ 0 };
        for (const auto& toolName : tools) {
            QWidget* btn = getTool(toolName);
            if (btn) {
                layout->addWidget(btn);
                btnCount += 1;
            }
        }
        setFixedSize(btnCount * btnW + 8, 32);
    }
    setLayout(layout);
}

/**
 * @brief 析构函数
 */
ToolLong::~ToolLong()
{
}

/**
 * @brief 按钮点击事件处理
 * @param btn 被点击的按钮
 *
 * 根据按钮名称执行对应操作：固定、复制、保存或关闭。
 */
void ToolLong::btnClick(Btn* btn)
{
    auto* win = static_cast<WinBase*>(parent());
    if (!win) return;

    if (btn->name == "clipboard") {
        win->saveToClipboard();  // 复制到剪贴板
    }
    else if (btn->name == "save") {
        win->saveToFile();       // 保存到文件
    }
    else if (btn->name == "pin") {
        if (auto longWin = dynamic_cast<WinLong*>(win)) {
            longWin->pin();      // 固定/取消固定
        }
    }
    else if (btn->name == "close") {
        win->close();            // 关闭窗口
        qApp->exit(1);
    }
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 绘制纯白背景，无边框。
 */
void ToolLong::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(Qt::white);
    painter.setPen(Qt::NoPen);
    painter.drawRect(rect());
}

/**
 * @brief 关闭事件
 * @param event 关闭事件对象
 *
 * 清理自身实例并通知父窗口。
 */
void ToolLong::closeEvent(QCloseEvent* event)
{
    auto* win = static_cast<WinBase*>(parent());
    if (win) win->toolMain = nullptr;
    deleteLater();
}

/**
 * @brief 根据名称创建按钮
 * @param toolName 工具名称
 * @return 对应按钮实例，未识别返回 nullptr
 */
QWidget* ToolLong::getTool(const QString& toolName)
{
    if (toolName == "pin") {
        return new Btn("pin", QChar(0xe6a3), this);
    }
    else if (toolName == "clipboard") {
        return new Btn("clipboard", QChar(0xe87f), this);
    }
    else if (toolName == "save") {
        return new Btn("save", QChar(0xe6c0), this);
    }
    else if (toolName == "close") {
        return new Btn("close", QChar(0xe6e7), this);
    }
    return nullptr;
}

/**
 * @brief 初始化默认工具栏
 * @param layout 水平布局指针
 *
 * 添加固定、复制、保存、关闭四个默认按钮。
 */
void ToolLong::initDefaultTool(QHBoxLayout* layout)
{
    layout->addWidget(new Btn("pin",       QChar(0xe6a3), this));
    layout->addWidget(new Btn("clipboard", QChar(0xe87f), this));
    layout->addWidget(new Btn("save",      QChar(0xe6c0), this));
    layout->addWidget(new Btn("close",     QChar(0xe6e7), this));
}