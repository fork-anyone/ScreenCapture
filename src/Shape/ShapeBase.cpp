/**
 * @file ShapeBase.cpp
 * @brief 图形基类实现
 *
 * 实现图形基类的基础功能，包括控制点管理和资源释放。
 * 为所有具体图形类提供统一的控制点处理机制。
 */

#include "ShapeBase.h"
#include "../App/App.h"
#include "../Win/WinBase.h"

/**
 * @brief 构造函数
 * @param parent 父对象指针
 *
 * 初始化图形对象，设置默认属性。
 * 控制点大小初始化为8像素，状态设为临时状态。
 */
ShapeBase::ShapeBase(QObject* parent) : QObject(parent)
{
}

/**
 * @brief 析构函数
 *
 * 清理图形对象占用的资源，确保正确释放内存。
 * 控制点列表会自动清理。
 */
ShapeBase::~ShapeBase()
{
}

/**
 * @brief 准备控制点
 * @param size 控制点数量
 *
 * 根据图形类型和大小生成相应数量的控制点矩形。
 * 控制点通常位于图形的角点、中点等关键位置。
 * 如果控制点列表为空，则创建指定数量的空矩形。
 */
void ShapeBase::prepareDraggers(const int& size)
{
    if (draggers.empty()) {
        for (int i = 0; i < size; i++) {
            draggers.push_back(QRect());
        }
    }
}