#pragma once

/**
 * @brief 图形状态枚举类
 * 
 * 定义了图形在整个生命周期中的各种状态，用于控制图形的绘制行为、
 * 交互响应和编辑模式。状态转换通常由用户操作触发。
 */
enum class ShapeState
{
    /** @brief 临时状态 - 图形正在创建中 */
    temp = 0,
    
    /** @brief 就绪状态 - 图形创建完成，等待用户操作 */
    ready,
    
    /** @brief 撤销状态 - 图形被撤销，等待重做 */
    undo,
    
    /** @brief 调整大小状态 - 调整左上角控制点 */
    sizing0,
    
    /** @brief 调整大小状态 - 调整顶部中点控制点 */
    sizing1,
    
    /** @brief 调整大小状态 - 调整右上角控制点 */
    sizing2,
    
    /** @brief 调整大小状态 - 调整左侧中点控制点 */
    sizing3,
    
    /** @brief 调整大小状态 - 调整右侧中点控制点 */
    sizing4,
    
    /** @brief 调整大小状态 - 调整左下角控制点 */
    sizing5,
    
    /** @brief 调整大小状态 - 调整底部中点控制点 */
    sizing6,
    
    /** @brief 调整大小状态 - 调整右下角控制点 */
    sizing7,
    
    /** @brief 移动状态 - 整体移动图形 */
    moving,
};
