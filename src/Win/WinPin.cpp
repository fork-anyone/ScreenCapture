/**
 * @file WinPin.cpp
 * @brief WinPin 类的实现
 * @details 实现钉图窗口的创建、缩放、移动、标注工具栏集成及事件处理
 */

#include <Windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <QWindow>
#include <QFileDialog>
#include <QStandardPaths>
#include <QApplication>
#include <QClipboard>
#include <QHBoxLayout>

#include "WinPin.h"
#include "WinFull.h"
#include "Canvas.h"
#include "Shape/ShapeBase.h"
#include "App/Util.h"
#include "App/Lang.h"
#include "Tool/ToolMain.h"
#include "Tool/ToolSub.h"
#include "WinPinBtns.h"

/**
 * @brief 构造函数
 * @param pos 初始位置
 * @param img 待展示图像
 * @param parent 父窗口指针
 */
WinPin::WinPin(const QPoint& pos, QImage& img, QWidget* parent)
    : WinBase(parent)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window | Qt::WindowStaysOnTopHint);
    move(pos);

    initWindow();

    btns = new WinPinBtns(this);
    canvas = new Canvas(img, this);
    show();

    qreal dpr = devicePixelRatio();
    if (dpr != img.devicePixelRatio()) {
        img.setDevicePixelRatio(dpr);
    }

    setFixedSize(img.width() / dpr, img.height() / dpr);
    initSize = size();
}

/**
 * @brief 析构函数
 */
WinPin::~WinPin()
{
}

/**
 * @brief 重置工具栏或缩放比例
 */
void WinPin::resetTool()
{
    if (toolMain) {
        toolMain->close();
        toolMain = nullptr;
        setCursor(Qt::SizeAllCursor);
        state = State::start;
    } else {
        if (scaleNum != 1.0) {
            scaleNum = 1.0;
            setFixedSize(initSize);
        }
        toolMain = new ToolMain(this);
        toolMain->move(pos().x(), pos().y() + height() + 4);
        toolMain->show();
    }
}

/**
 * @brief 绘制事件：绘制图像与缩放信息
 * @param event 绘图事件
 */
void WinPin::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);

    canvas->paint(p);

    // 显示缩放比例
    if (scaleNum != 1.0) {
        QString text = QString("Scale:%1").arg(QString::number(scaleNum, 'f', 2));
        auto font = Util::getTextFont(10);
        QFontMetrics fm(*font);
        p.setFont(*font);

        int w = fm.horizontalAdvance(text);
        QRect rect(0, 0, w + 14, 30);
        p.setBrush(QColor(0, 0, 0, 120));
        p.setPen(Qt::NoPen);
        p.drawRect(rect);

        p.setPen(QPen(QBrush(Qt::white), 1));
        p.setBrush(Qt::NoBrush);
        p.drawText(rect, Qt::AlignCenter, text);
    }
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件
 */
void WinPin::mousePressEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        if (state >= State::rect) {
            canvas->mousePress(event);
        } else {
            posPress = event->globalPosition() - window()->pos();
        }
    }
}

/**
 * @brief 鼠标移动事件
 * @param event 鼠标事件
 */
void WinPin::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        if (state >= State::rect) {
            canvas->mouseDrag(event);
        } else {
            QPointF p = event->globalPosition() - posPress;
            move(p.toPoint());
        }
    } else {
        if (state >= State::rect) {
            canvas->mouseMove(event);
        }
    }
}

/**
 * @brief 鼠标释放事件
 * @param event 鼠标事件
 */
void WinPin::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    if (state >= State::rect) {
        canvas->mouseRelease(event);
    }
}

/**
 * @brief 滚轮事件：实现缩放
 * @param event 滚轮事件
 */
void WinPin::wheelEvent(QWheelEvent* event)
{
    if (toolMain) {
        toolMain->close();
        toolMain = nullptr;
        state = State::start;
        setCursor(Qt::SizeAllCursor);
    }

    int delta = event->angleDelta().y();
    if (delta > 0) {
        scaleNum += 0.06;
    } else if (delta < 0) {
        scaleNum -= 0.06;
    }

    QSize newSize = initSize * scaleNum;
    setFixedSize(newSize);
}

/**
 * @brief 初始化窗口样式
 */
void WinPin::initWindow()
{
    setAttribute(Qt::WA_DontCreateNativeAncestors);
    setMouseTracking(true);
    setCursor(Qt::SizeAllCursor);

    HWND hwnd = reinterpret_cast<HWND>(winId());
    MARGINS margins = { 1, 1, 1, 1 };
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    int value = 2;
    DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &value, sizeof(value));
    DwmSetWindowAttribute(hwnd, DWMWA_ALLOW_NCPAINT, &value, sizeof(value));
}

/**
 * @brief 获取当前展示图像（背景+标注）
 * @return 合成图像
 */
QImage WinPin::getTargetImg()
{
    QPainter p(&canvas->imgBg);
    p.drawImage(QPoint(0, 0), canvas->imgBoard);
    return canvas->imgBg;
}

/**
 * @brief 窗口移动事件：同步工具栏位置
 * @param event 移动事件
 */
void WinPin::moveEvent(QMoveEvent* event)
{
    Q_UNUSED(event);
    if (!toolMain) return;
    toolMain->move(pos().x(), pos().y() + height() + 4);
}

/**
 * @brief 窗口大小变化事件：同步按钮位置
 * @param event 大小变化事件
 */
void WinPin::resizeEvent(QResizeEvent* event)
{
    Q_UNUSED(event);
    if (btns) btns->move(width() - btns->width(), 0);
}

/**
 * @brief 鼠标离开事件：隐藏控制按钮
 * @param event 离开事件
 */
void WinPin::leaveEvent(QEvent* event)
{
    Q_UNUSED(event);
    if (btns && btns->isVisible()) btns->hide();
}

/**
 * @brief 鼠标进入事件：显示控制按钮
 * @param event 进入事件
 */
void WinPin::enterEvent(QEnterEvent* event)
{
    Q_UNUSED(event);
    if (btns && !btns->isVisible()) btns->show();
}

/**
 * @brief 窗口关闭事件
 * @param event 关闭事件
 */
void WinPin::closeEvent(QCloseEvent* event)
{
    Q_UNUSED(event);
    deleteLater();
    qApp->exit(1);
}