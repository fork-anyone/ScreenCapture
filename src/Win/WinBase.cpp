/**
 * @file WinBase.cpp
 * @brief 截图窗口基类实现
 *
 * 实现 WinBase 的通用功能，包括截图保存、快捷键处理、光标控制等。
 * 为所有具体截图窗口提供统一的行为实现。
 */

#include <Windows.h>
#include <windowsx.h>
#include <dwmapi.h>

#include "Shape/ShapeBase.h"
#include "WinBase.h"
#include "WinPin.h"
#include "App/Util.h"
#include "Canvas.h"

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 *
 * 初始化窗口基类，具体初始化逻辑由派生类完成。
 */
WinBase::WinBase(QWidget* parent) : QMainWindow(parent)
{
}

/**
 * @brief 析构函数
 *
 * 清理窗口资源，确保正确释放。
 */
WinBase::~WinBase()
{
}

/**
 * @brief 保存截图到剪贴板
 *
 * 调用 getTargetImg() 获取图像，通过 Util::imgToClipboard 写入系统剪贴板。
 * 完成后关闭窗口并设置退出码 9（剪贴板保存）。
 */
void WinBase::saveToClipboard()
{
    auto img = getTargetImg();
    Util::imgToClipboard(img);
    close();
    qApp->exit(9);
}

/**
 * @brief 保存截图到文件
 *
 * 调用 getTargetImg() 获取图像，弹出“另存为”对话框让用户选择路径。
 * 成功保存后关闭窗口并设置退出码 8（文件保存）。
 */
void WinBase::saveToFile()
{
    auto img = getTargetImg();
    auto flag = Util::saveToFile(img);
    if (flag) {
        close();
        qApp->exit(8);
    }
}

/**
 * @brief 键盘事件处理
 * @param event 键盘事件对象
 *
 * 支持以下快捷键：
 * - ESC：取消截图（退出码 3）
 * - 方向键：以 1 像素步长移动光标
 * - Delete / Backspace：删除当前悬停的图形
 * - Enter / Return：完成截图并复制到剪贴板
 * - Ctrl+Z：撤销
 * - Ctrl+Y：重做
 * - Ctrl+S：保存到文件
 * - Ctrl+C：复制到剪贴板
 * - Ctrl+R/H/K/P：复制不同格式的颜色值
 */
void WinBase::keyPressEvent(QKeyEvent* event)
{
    auto key = event->key();

    // 取消截图
    if (key == Qt::Key_Escape) {
        qApp->exit(3);
    }
    // 光标微调
    else if (key == Qt::Key_Left) {
        moveCursor(QPoint(-1, 0));
    }
    else if (key == Qt::Key_Up) {
        moveCursor(QPoint(0, -1));
    }
    else if (key == Qt::Key_Right) {
        moveCursor(QPoint(1, 0));
    }
    else if (key == Qt::Key_Down) {
        moveCursor(QPoint(0, 1));
    }
    // 删除当前图形
    else if (key == Qt::Key_Delete || key == Qt::Key_Backspace) {
        canvas->removeShapeHover();
    }
    // 完成截图
    else if (key == Qt::Key_Enter || key == Qt::Key_Return) {
        saveToClipboard();
    }
    // Ctrl 组合键
    else if (event->modifiers() & Qt::ControlModifier) {
        if (key == Qt::Key_Z) {
            canvas->undo();
        }
        else if (key == Qt::Key_Y) {
            canvas->redo();
        }
        else if (key == Qt::Key_S) {
            saveToFile();
        }
        else if (key == Qt::Key_C) {
            saveToClipboard();
        }
        else if (key == Qt::Key_R) {
            canvas->copyColor(0); // RGB
        }
        else if (key == Qt::Key_H) {
            canvas->copyColor(1); // HEX
        }
        else if (key == Qt::Key_K) {
            canvas->copyColor(2); // CMYK
        }
        else if (key == Qt::Key_P) {
            canvas->copyColor(3); // 预留
        }
    }
}

/**
 * @brief 将系统光标移动到相对偏移位置
 * @param pos 相对偏移量（像素）
 *
 * 使用 QCursor::setPos 实现，支持多显示器。
 */
void WinBase::moveCursor(const QPoint& pos)
{
    auto newPos = QCursor::pos() + pos;
    QCursor::setPos(newPos);
}

/**
 * @brief 鼠标双击事件处理
 * @param event 鼠标事件对象
 *
 * 双击确认选区，立即保存到剪贴板并退出。
 */
void WinBase::mouseDoubleClickEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    saveToClipboard();
}