/**
 * @file Util.h
 * @brief 通用工具函数集合
 *
 * 提供截图、剪贴板、文件保存、颜色拾取等跨平台工具函数。
 * 所有函数均为静态方法，可直接通过类名调用。
 */

#pragma once
#include <Windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <QMouseEvent>
#include <QImage>

/**
 * @brief 通用工具类
 *
 * 封装了屏幕截图、剪贴板操作、文件保存、颜色处理等常用功能。
 * 所有方法均为静态，无需实例化即可使用。
 */
class Util
{
public:
    /**
     * @brief 获取图标字体
     * @param fontSize 字体像素大小
     * @return QFont* 图标字体指针（静态缓存）
     *
     * 加载并返回应用程序图标字体(iconfont.ttf)，支持抗锯齿渲染。
     * 字体大小可动态调整，返回静态缓存实例以提高性能。
     */
    static QFont* getIconFont(const int& fontSize);

    /**
     * @brief 获取文本字体
     * @param fontSize 字体像素大小
     * @return QFont* 文本字体指针（静态缓存）
     *
     * 返回微软雅黑字体，支持抗锯齿渲染。
     * 字体大小可动态调整，返回静态缓存实例以提高性能。
     */
    static QFont* getTextFont(const int& fontSize);

    /**
     * @brief 屏幕截图
     * @param x 截图起始X坐标
     * @param y 截图起始Y坐标
     * @param w 截图宽度
     * @param h 截图高度
     * @return QImage 截图图像
     *
     * 使用Windows GDI截取指定屏幕区域，返回ARGB格式图像。
     * 支持多显示器环境，自动处理虚拟屏幕坐标。
     */
    static QImage printScreen(const int& x, const int& y, const int& w, const int& h);

    /**
     * @brief 检查坐标是否在屏幕范围内
     * @param x X坐标
     * @param y Y坐标
     * @return bool 是否在屏幕范围内
     *
     * 检查指定坐标是否在任何连接的显示器屏幕范围内。
     * 用于验证截图区域的有效性。
     */
    static bool posInScreen(const int& x, const int& y);

    /**
     * @brief 获取坐标所在屏幕
     * @param x X坐标
     * @param y Y坐标
     * @return QScreen* 屏幕对象指针
     *
     * 返回包含指定坐标的屏幕对象，用于获取屏幕属性信息。
     * 如果坐标不在任何屏幕范围内，返回nullptr。
     */
    static QScreen* getScreen(const int& x, const int& y);

    /**
     * @brief 设置剪贴板文本
     * @param text 要设置的文本内容
     *
     * 将指定文本复制到系统剪贴板，支持Unicode字符。
     * 失败时显示错误消息框。
     */
    static void setClipboardText(const std::wstring& text);

    /**
     * @brief 复制颜色值到剪贴板
     * @param key 颜色格式类型
     * 0: RGB格式 "R,G,B"
     * 1: HEX格式 "#RRGGBB"
     * 2: CMYK格式 "C,M,Y,K"
     *
     * 获取当前鼠标位置的颜色值，按指定格式复制到剪贴板。
     */
    static void copyColor(const int& key);

    /**
     * @brief 保存图像到文件
     * @param img 要保存的图像
     * @return bool 保存是否成功
     *
     * 根据用户配置保存图像，支持：
     * - 自定义保存路径
     * - 文件对话框选择路径
     * - 图像压缩和缩放
     * - 自动生成文件名
     */
    static bool saveToFile(const QImage& img);

    /**
     * @brief 复制图像到剪贴板
     * @param image 要复制的图像
     *
     * 将图像复制到系统剪贴板，支持透明通道。
     * 自动应用用户配置的缩放设置。
     */
    static void imgToClipboard(const QImage& image);

    /**
     * @brief 检查路径是否为图像文件
     * @param path 文件路径
     * @return bool 是否为支持的图像格式
     *
     * 检查文件扩展名是否为支持的图像格式：png、jpg、jpeg、bmp。
     * 同时验证文件是否存在。
     */
    static bool isImagePath(const QString& path);
};