/**
 * @file WinFull.cpp
 * @brief WinFull 类的实现
 * @details 实现全屏截图窗口的初始化、事件处理、区域选择与图像合成
 */

#include <QApplication>
#include <QPainter>

#include "App/App.h"
#include "App/Util.h"
#include "Shape/ShapeBase.h"
#include "Tool/ToolMain.h"
#include "Tool/ToolSub.h"
#include "WinFull.h"
#include "WinPin.h"
#include "CutMask.h"
#include "PixelInfo.h"
#include "Canvas.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 */
WinFull::WinFull(QWidget* parent) : WinBase(parent)
{
    // 获取虚拟屏幕坐标及尺寸
    x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    h = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    // 创建遮罩层与画布
    cutMask = new CutMask(this);
    QImage imgBg = Util::printScreen(x, y, w, h);
    imgBg.setDevicePixelRatio(devicePixelRatio());
    canvas = new Canvas(imgBg, this);

    initWindow();

    // 创建像素信息悬浮窗并立即更新位置
    pixelInfo = new PixelInfo(this);
    pixelInfo->mouseMove(QCursor::pos());
}

/**
 * @brief 析构函数
 */
WinFull::~WinFull()
{
}

/**
 * @brief 绘制事件：绘制背景、遮罩与标注
 * @param event 绘图事件
 */
void WinFull::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);

    canvas->paint(p);      // 绘制背景与标注
    cutMask->paint(p);     // 绘制遮罩与区域信息
}

/**
 * @brief 鼠标按下事件
 * @param event 鼠标事件
 */
void WinFull::mousePressEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        if (state < State::mask) {
            if (pixelInfo) pixelInfo->close();
            cutMask->mousePress(event);
        } else if (state <= State::tool) {
            if (toolMain && toolMain->isVisible()) toolMain->hide();
            cutMask->mousePress(event);
        } else {
            canvas->mousePress(event);
        }
    } else {
        // 右键退出
        qApp->exit(2);
    }
}

/**
 * @brief 鼠标移动事件
 * @param event 鼠标事件
 */
void WinFull::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        if (state <= State::tool) {
            cutMask->mouseDrag(event);
        } else {
            canvas->mouseDrag(event);
        }
    } else {
        if (state <= State::tool) {
            if (state == State::start) {
                pixelInfo->mouseMove(event->pos());
            }
            cutMask->mouseMove(event);
        } else {
            canvas->mouseMove(event);
        }
    }
}

/**
 * @brief 鼠标释放事件
 * @param event 鼠标事件
 */
void WinFull::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);

    if (state <= State::tool) {
        // 标准化选区并执行默认动作
        cutMask->rectMask = cutMask->rectMask.normalized();
        int customCap = App::getCustomCap();
        if (customCap == 0) {
            saveToFile();
        } else if (customCap == 1) {
            saveToClipboard();
        } else {
            state = State::tool;
            if (!toolMain) toolMain = new ToolMain(this);
            toolMain->confirmPos();
            toolMain->show();
        }
    } else {
        canvas->mouseRelease(event);
    }
}

/**
 * @brief 将当前选区生成钉图窗口
 */
void WinFull::pin()
{
    QImage img = getTargetImg();
    QPoint pos = mapToGlobal(cutMask->rectMask.topLeft());
    new WinPin(pos, img);
    close();
}

/**
 * @brief 窗口关闭事件
 * @param event 关闭事件
 */
void WinFull::closeEvent(QCloseEvent* event)
{
    Q_UNUSED(event);
    deleteLater();
}

/**
 * @brief 初始化窗口属性
 */
void WinFull::initWindow()
{
    setFocusPolicy(Qt::StrongFocus);

#ifdef DEBUG
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
#else
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
#endif

    show();
    setGeometry(x, y, w, h);
    setScreen(qApp->primaryScreen());

    HWND hwnd = reinterpret_cast<HWND>(winId());
    SetWindowPos(hwnd, nullptr, x, y, w, h, SWP_NOZORDER | SWP_SHOWWINDOW);

    setMouseTracking(true);
    setCursor(Qt::CrossCursor);
    SetFocus(hwnd);
}

/**
 * @brief 获取当前选区图像（合并背景与标注）
 * @return 选区合成图像
 */
QImage WinFull::getTargetImg()
{
    auto dpr = devicePixelRatio();
    QPoint tl = cutMask->rectMask.topLeft() * dpr;
    QPoint br = cutMask->rectMask.bottomRight() * dpr;
    QRect r(tl.x(), tl.y(), br.x() - tl.x(), br.y() - tl.y());

    QImage img = canvas->imgBg.copy(r);
    QImage img2 = canvas->imgBoard.copy(r);

    QPainter p(&img);
    p.drawImage(QPoint(0, 0), img2);
    return img;
}