/**
 * @file ToolSub.cpp
 * @brief 子工具栏实现
 *
 * 根据当前选中的图形工具动态生成子工具栏，提供线宽、颜色、填充等设置，
 * 并通过小三角精确指向主工具栏按钮。
 */

#include <tuple>
#include <QToolTip>
#include <QPainterPath>
#include <QHBoxLayout>
#include "../App/App.h"
#include "../Win/WinBase.h"
#include "ToolSub.h"
#include "StrokeCtrl.h"
#include "ColorCtrl.h"
#include "BtnCheck.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 *
 * 根据父窗口当前状态创建对应子工具栏内容，并计算最佳显示位置。
 */
ToolSub::ToolSub(QWidget* parent) : ToolBase(parent)
{
    initWindow();
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(4, 4, 4, 2);

    auto* win = static_cast<WinBase*>(parent);
    if (!win) return;

    // 根据当前工具状态动态添加控件
    switch (win->state) {
    case State::rect:
        layout->addWidget(new BtnCheck("rectFill", QChar(0xe602), this));
        layout->addWidget(new StrokeCtrl(1, 20, 2, this));
        layout->addWidget(new ColorCtrl(0, this));
        setFixedSize(8 + btnW + 84 + 26 * 8, 40);
        initPos();
        break;

    case State::ellipse:
        layout->addWidget(new BtnCheck("ellipseFill", QChar(0xe600), this));
        layout->addWidget(new StrokeCtrl(1, 20, 2, this));
        layout->addWidget(new ColorCtrl(0, this));
        setFixedSize(8 + btnW + 84 + 26 * 8, 40);
        initPos();
        break;

    case State::arrow:
        layout->addWidget(new BtnCheck("arrowFill", QChar(0xe604), this, State::noState, true));
        layout->addWidget(new StrokeCtrl(12, 60, 18, this));
        layout->addWidget(new ColorCtrl(0, this));
        setFixedSize(8 + btnW + 84 + 26 * 8, 40);
        initPos();
        break;

    case State::number:
        layout->addWidget(new BtnCheck("numberFill", QChar(0xe605), this, State::noState, true));
        layout->addWidget(new ColorCtrl(0, this));
        setFixedSize(8 + btnW + 26 * 8, 40);
        initPos();
        break;

    case State::line:
        layout->addWidget(new BtnCheck("lineTransparent", QChar(0xe607), this));
        layout->addWidget(new StrokeCtrl(1, 160, 6, this));
        layout->addWidget(new ColorCtrl(0, this));
        setFixedSize(8 + btnW + 84 + 26 * 8, 40);
        initPos();
        break;

    case State::text:
        layout->addWidget(new BtnCheck("bold", QChar(0xe634), this));
        layout->addWidget(new BtnCheck("italic", QChar(0xe682), this));
        layout->addWidget(new StrokeCtrl(12, 160, 22, this));
        layout->addWidget(new ColorCtrl(0, this));
        setFixedSize(8 + btnW * 2 + 84 + 26 * 8, 40);
        initPos();
        break;

    case State::mosaic:
        layout->addWidget(new BtnCheck("mosaicFill", QChar(0xe602), this));
        layout->addWidget(new StrokeCtrl(16, 80, 26, this));
        setFixedSize(8 + btnW + 84, 40);
        initPos();
        break;

    case State::eraser:
        layout->addWidget(new BtnCheck("eraserFill", QChar(0xe602), this));
        layout->addWidget(new StrokeCtrl(12, 60, 16, this));
        setFixedSize(8 + btnW + 84, 40);
        initPos();
        break;

    default:
        break;
    }

    setLayout(layout);
    show();
}

/**
 * @brief 计算子工具栏最佳显示位置
 *
 * 根据主工具栏按钮位置计算 X 坐标偏移，确保小三角指向主按钮中心。
 */
void ToolSub::initPos()
{
    auto* win = static_cast<WinBase*>(parent());
    if (!win || !win->toolMain) return;

    int x = win->toolMain->x();
    int y = win->toolMain->y() + win->toolMain->height() + 2;

    if (win->toolMain->btnCheckedCenterX > width()) {
        // 按钮过右，调整子工具栏
        x = win->toolMain->x() + win->toolMain->btnCheckedCenterX - width() / 2;
        triangleX = width() / 2;
    }
    else {
        triangleX = win->toolMain->btnCheckedCenterX;
    }
    move(x, y);
}

/**
 * @brief 析构函数
 */
ToolSub::~ToolSub()
{
}

/**
 * @brief 获取指定复选按钮的选中状态
 * @param btnName 按钮名称
 * @return true 选中，false 未选中
 */
bool ToolSub::getSelectState(const QString& btnName)
{
    const auto btns = findChildren<BtnCheck*>();
    for (auto* btn : btns) {
        if (btn->name == btnName) return btn->isChecked;
    }
    return false;
}

/**
 * @brief 获取当前选中的颜色
 * @return ColorCtrl 当前选中的颜色
 */
QColor ToolSub::getColor()
{
    auto* colorCtrl = findChild<ColorCtrl*>();
    return colorCtrl ? colorCtrl->getColor() : QColor();
}

/**
 * @brief 获取当前线宽
 * @return StrokeCtrl 当前线宽值
 */
int ToolSub::getStrokeWidth()
{
    auto* strokeCtrl = findChild<StrokeCtrl*>();
    return strokeCtrl ? strokeCtrl->value() : 0;
}

/**
 * @brief 绘制事件
 * @param event 绘制事件对象
 *
 * 绘制带小三角的白色背景，小三角指向主工具栏按钮。
 */
void ToolSub::paintEvent(QPaintEvent* event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    QPainterPath path;
    path.moveTo(border, 5);
    path.lineTo(triangleX - 4, 5);
    path.lineTo(triangleX, border);
    path.lineTo(triangleX + 4, 5);
    path.lineTo(width() - border, 5);
    path.lineTo(width() - border, height() - 4);
    path.lineTo(border, height() - 4);
    path.lineTo(border, 5);

    p.setPen(QColor(22, 118, 255));
    p.setBrush(Qt::white);
    p.drawPath(path);
}

/**
 * @brief 关闭事件
 * @param event 关闭事件对象
 *
 * 清理自身并通知父窗口。
 */
void ToolSub::closeEvent(QCloseEvent* event)
{
    deleteLater();
    auto* win = static_cast<WinBase*>(parent());
    if (win) win->toolSub = nullptr;
}