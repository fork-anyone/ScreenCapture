/**
 * @file WinLong.cpp
 * @brief WinLong 类的实现
 * @details 实现滚动截图的窗口初始化、区域选择、自动滚动、图像拼接与工具栏管理
 */

#include <Windows.h>
#include <QTimer>

#include "WinLong.h"
#include "CutMask.h"
#include "WinPin.h"
#include "App/Util.h"
#include "WinLongTip.h"
#include "LongCapFuncs.h"
#include "App/Lang.h"
#include "Tool/ToolLong.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 */
WinLong::WinLong(QWidget* parent) : WinBase(parent)
{
    // 获取虚拟屏幕范围
    x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    h = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    cutMask = new CutMask(this);

    // 创建透明背景图像
    imgBg = QImage(w, h, QImage::Format_ARGB32_Premultiplied);
    imgBg.fill(QColor(0, 0, 0, 1));
    imgBg.setDevicePixelRatio(devicePixelRatio());

    initWindow();
}

/**
 * @brief 析构函数
 */
WinLong::~WinLong()
{
}

/**
 * @brief 生成钉图窗口（长图）
 */
void WinLong::pin()
{
    QScreen* screen = QGuiApplication::primaryScreen();
    qreal dpr = screen->devicePixelRatio();
    imgResult.setDevicePixelRatio(dpr);

    int imageWidth  = imgResult.width()  / dpr;
    int imageHeight = imgResult.height() / dpr;

    QRect screenGeometry = screen->availableGeometry();
    int posX = screenGeometry.x() + (screenGeometry.width()  - imageWidth)  / 2;
    int posY = screenGeometry.y() + (screenGeometry.height() - imageHeight) / 2;

    new WinPin(QPoint(posX, posY), imgResult);
    close();
}

/**
 * @brief 绘制事件：绘制背景、遮罩、预览与提示
 * @param event 绘图事件
 */
void WinLong::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.drawImage(0, 0, imgBg);
    cutMask->paint(p);

    // 预览小图
    if (!imgResult.isNull()) {
        qreal dpr = devicePixelRatio();
        qreal smallW = tools->width() * tools->devicePixelRatio();
        qreal scaleVal = static_cast<qreal>(imgResult.width()) / smallW;
        qreal smallH = static_cast<qreal>(imgResult.height()) / scaleVal;

        QImage smallImg = imgResult.scaled(smallW, smallH,
                                           Qt::IgnoreAspectRatio,
                                           Qt::SmoothTransformation);
        smallImg.setDevicePixelRatio(devicePixelRatio());

        QPoint pos = mapFromGlobal(tools->pos());
        p.drawImage(pos.x(), pos.y() - smallH / dpr - 1, smallImg);
    }

    // 显示提示文本
    if (dismissTime > 2 || imgResult.height() > 20000) {
        QString text = (dismissTime > 2) ? Lang::get("reachBottom")
                                         : Lang::get("tooLong");
        auto font = Util::getTextFont(13);
        QFontMetrics fm(*font);
        p.setFont(*font);

        int textW = fm.horizontalAdvance(text) + 16;
        int centerX = cutMask->rectMask.center().x();
        int bottomY = cutMask->rectMask.bottom();

        QRect rect(centerX - textW / 2, bottomY - 36, textW, 30);
        p.setBrush(QColor(0, 0, 0, 180));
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
void WinLong::mousePressEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        if (state < State::mask) {
            cutMask->mousePress(event);
        }
    } else {
        qApp->exit(2);
    }
}

/**
 * @brief 鼠标移动事件
 * @param event 鼠标事件
 */
void WinLong::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        if (state <= State::tool) {
            cutMask->mouseDrag(event);
        }
    } else {
        if (winLongTip) {
            if (cutMask->rectMask.contains(event->pos())) {
                if (!winLongTip->isVisible()) winLongTip->show();
                setCursor(Qt::BlankCursor);
                winLongTip->mouseMove(event->pos());
            } else {
                if (winLongTip->isVisible()) winLongTip->hide();
                setCursor(Qt::ArrowCursor);
            }
        }
        if (state <= State::tool) {
            cutMask->mouseMove(event);
        }
    }
}

/**
 * @brief 鼠标释放事件
 * @param event 鼠标事件
 */
void WinLong::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);

    if (state < State::capLong) {
        state = State::capLong;
        winLongTip = new WinLongTip(this);
        winLongTip->mouseMove(QCursor::pos());
        winLongTip->show();
    } else {
        if (winLongTip) winLongTip->close();
        setCursor(Qt::ArrowCursor);
        initTool();
        startCap();
    }
}

/**
 * @brief 窗口关闭事件
 * @param event 关闭事件
 */
void WinLong::closeEvent(QCloseEvent* event)
{
    Q_UNUSED(event);
    deleteLater();
}

/**
 * @brief 获取最终长图
 * @return 拼接后的长图
 */
QImage WinLong::getTargetImg()
{
    return imgResult;
}

/**
 * @brief 初始化窗口属性
 */
void WinLong::initWindow()
{
    setAutoFillBackground(false);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TranslucentBackground, true);
#ifdef DEBUG
    setWindowFlags(Qt::FramelessWindowHint);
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
    setAttribute(Qt::WA_QuitOnClose, false);
}

/**
 * @brief 开始滚动截图
 */
void WinLong::startCap()
{
    QPainter p(&imgBg);
    p.setCompositionMode(QPainter::CompositionMode_Clear);
    p.fillRect(cutMask->rectMask, Qt::transparent);
    p.end();
    repaint(); // 先重绘，避免像素差异

    initArea();
    img1 = Util::printScreen(areaX, areaY, areaW, areaH);
    imgResult = img1;

    POINT pt;
    GetCursorPos(&pt);
    targetHwnd = WindowFromPoint(pt);

    stepTimer = new QTimer(this);
    connect(stepTimer, &QTimer::timeout, this, &WinLong::timerFunc);
    stepTimer->start(360);
    SetCursorPos(pt.x + 1, pt.y + 1);
    update(); // 必须再更新一次，确保小图及时刷新
}

/**
 * @brief 停止滚动截图
 */
void WinLong::stopCap()
{
    stepTimer->stop();
    update();
}

/**
 * @brief 定时器回调，触发滚动
 */
void WinLong::timerFunc()
{
    POINT pt;
    GetCursorPos(&pt);
    HWND hwnd = WindowFromPoint(pt);
    if (hwnd != targetHwnd) return;

    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    input.mi.mouseData = -WHEEL_DELTA;
    SendInput(1, &input, sizeof(INPUT));

    // 滚动完成后延迟截图
    QTimer::singleShot(88, [this]() { capStep(); });
}

/**
 * @brief 单步截图与拼接
 */
void WinLong::capStep()
{
    QImage img2 = Util::printScreen(areaX, areaY, areaW, areaH);
    static int startY = -1, startX = 999999, endY = -1, endX = -1;

    if (firstCheck) {
        QList<QPoint> poss;
        for (int y = 0; y < img1.height(); ++y) {
            for (int x = 0; x < img1.width(); ++x) {
                if (img1.pixel(x, y) != img2.pixel(x, y)) {
                    if (startY == -1) startY = y;
                    poss.append(QPoint(x, y));
                }
            }
        }
        if (poss.isEmpty()) return;

        endY = poss.last().y();
        for (const QPoint& pt : poss) {
            if (pt.x() < startX) startX = pt.x();
            if (pt.x() > endX)   endX = pt.x();
        }
        firstCheck = false;
    }

    QImage img11 = img1.copy(startX, startY, endX - startX + 1, img1.height() - startY);
    QImage img22 = img2.copy(startX, startY, endX - startX + 1, 160);

    int y = findMostSimilarRegionParallel(img11, img22);
    if (y == 0) {
        dismissTime += 1;
        if (dismissTime > 2) stopCap();
        return;
    }

    int paintStart = imgResult.height() - (img1.height() - y - startY);
    QImage imgResultNew(imgResult.width(),
                        paintStart + (img2.height() - startY),
                        QImage::Format_ARGB32);

    QImage img3 = img2.copy(0, startY, img2.width(), img2.height() - startY);

    QPainter p(&imgResultNew);
    p.drawImage(0, 0, imgResult);
    p.drawImage(0, paintStart, img3);
    p.end();

    img1 = img2;
    imgResult = imgResultNew;

    if (imgResult.height() > 20000) stopCap();
    update();
}

/**
 * @brief 初始化工具栏
 */
void WinLong::initTool()
{
    if (tools) return;
    tools = new ToolLong(this);

    QPoint pos = mapToGlobal(cutMask->rectMask.bottomRight());
    QScreen* screen = QGuiApplication::screenAt(QPoint(pos.x() + tools->width(), pos.y()));
    if (screen) {
        tools->move(pos.x() + 4, pos.y() - tools->height());
    } else {
        QPoint pos = mapToGlobal(cutMask->rectMask.bottomLeft());
        tools->move(pos.x() - tools->width() - 4, pos.y() - tools->height());
    }
    tools->show();
}

/**
 * @brief 初始化截图区域（屏幕坐标）
 */
void WinLong::initArea()
{
    qreal dpr = devicePixelRatio();
    QPoint tl = cutMask->rectMask.topLeft() * dpr + QPoint(x, y);
    QPoint br = cutMask->rectMask.bottomRight() * dpr + QPoint(x, y);

    areaX = tl.x() + 2;
    areaY = tl.y() + 2;
    areaW = br.x() - tl.x() - 2;
    areaH = br.y() - tl.y() - 2;
}