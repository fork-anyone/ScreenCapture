#pragma once

#include <QObject>
#include <QPainter>
#include <QPaintEvent>
#include <QTimer>

class ShapeBase;

/**
 * @brief 绘图画布类 - 管理所有图形绘制和交互的核心类
 * 
 * 负责管理截图标注图形的创建、编辑、绘制和撤销/重做功能。
 * 实现了图形层叠、事件分发、状态管理等功能，是截图标注的核心组件。
 */
class Canvas : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param img 背景图片（原始截图）
     * @param parent 父对象
     * 
     * 初始化画布，设置背景图像，创建必要的图层和定时器。
     */
    Canvas(const QImage& img, QObject *parent);
    
    /**
     * @brief 析构函数
     * 
     * 清理所有图形对象，释放内存资源。
     */
    ~Canvas();

    /**
     * @brief 撤销上一步操作
     * 
     * 从操作历史中移除最后一个图形，恢复到之前的状态。
     * 支持多级撤销操作。
     */
    void undo();
    
    /**
     * @brief 重做被撤销的操作
     * 
     * 从操作历史中恢复被撤销的图形，重新应用到画布上。
     * 支持多级重做操作。
     */
    void redo();
    
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件对象
     * 
     * 处理鼠标按下时的图形创建或选择操作。
     * 根据当前工具类型创建相应的图形对象。
     */
    void mousePress(QMouseEvent* event);
    
    /**
     * @brief 处理鼠标拖拽事件
     * @param event 鼠标事件对象
     * 
     * 处理鼠标拖拽时的图形调整操作。
     * 包括图形大小调整、位置移动、控制点拖拽等。
     */
    void mouseDrag(QMouseEvent* event);
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件对象
     * 
     * 处理鼠标释放时的图形确认操作。
     * 完成图形创建或编辑，将图形添加到历史记录。
     */
    void mouseRelease(QMouseEvent* event);
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件对象
     * 
     * 处理鼠标移动时的悬停效果和预览操作。
     * 更新图形的高亮状态和工具提示。
     */
    void mouseMove(QMouseEvent* event);
    
    /**
     * @brief 绘制画布内容
     * @param p Qt绘图对象
     * 
     * 绘制画布的所有内容，包括：
     * - 背景图像
     * - 所有已创建的图形
     * - 当前正在编辑的图形
     * - 悬停高亮效果
     */
    void paint(QPainter& p);
    
    /**
     * @brief 设置悬停图形
     * @param shape 悬停的图形指针
     * 
     * 设置当前鼠标悬停的图形，用于高亮显示和交互提示。
     */
    void setHoverShape(ShapeBase* shape);
    
    /**
     * @brief 从画板移除图形
     * @param shape 要移除的图形指针
     * 
     * 从画板图层中移除指定图形，但不删除对象。
     * 通常用于撤销操作。
     */
    void removeShapeFromBoard(ShapeBase* shape);
    
    /**
     * @brief 在画板上绘制图形
     * @param shape 要绘制的图形指针
     * 
     * 将图形绘制到画板图层，用于持久化显示。
     * 图形会被合并到背景中，无法单独编辑。
     */
    void paintShapeOnBoard(ShapeBase* shape);
    
    /**
     * @brief 移除当前图形
     * 
     * 移除当前正在编辑的图形，通常用于取消操作。
     */
    void removeShapeCur();
    
    /**
     * @brief 移除悬停图形
     * 
     * 移除当前悬停的图形，用于删除操作。
     */
    void removeShapeHover();
    
    /**
     * @brief 复制颜色值
     * @param key 复制模式键值
     * 
     * 根据指定的键值复制鼠标位置的颜色：
     * - 4: RGB格式
     * - 5: HEX格式
     * - 6: CMYK格式
     * - 7: 鼠标位置
     */
    void copyColor(const int& key);
    
    /**
     * @brief 调整画布大小
     * @param size 新的画布尺寸
     * 
     * 调整画布和背景图像的大小，适应窗口变化。
     */
    void resize(const QSize& size);

public:
    /** @brief 当前正在编辑的图形 */
    ShapeBase* shapeCur;
    
    /** @brief 当前鼠标悬停的图形 */
    ShapeBase* shapeHover;
    
    /** @brief 所有图形对象的列表 */
    QList<ShapeBase*> shapes;
    
    /** @brief 背景图像（原始截图） */
    QImage imgBg;
    
    /** @brief 画板图像（已绘制图形的合并图层） */
    QImage imgBoard;
    
    /** @brief 画布图像（最终显示的合成图像） */
    QImage imgCanvas;

private:
    /**
     * @brief 添加新图形
     * 
     * 将新创建的图形添加到图形列表和管理系统中。
     * 同时更新撤销/重做历史记录。
     */
    void addShape();
    
    /** @brief 控制点显示定时器 */
    QTimer* timerDragger;
};
