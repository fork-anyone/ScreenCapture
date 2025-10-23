/**
 * @file Lang.h
 * @brief 国际化语言管理类
 *
 * 提供应用程序的多语言支持，目前支持简体中文(ZhCn)和英语(En)。
 * 通过静态字典映射实现文本翻译，全局单例模式访问。
 */

#pragma once

#include <QObject>
#include <QHash>

/**
 * @brief 多语言管理类
 *
 * 负责管理应用程序所有用户可见文本的翻译。
 * 支持运行时语言切换，通过静态方法全局访问。
 */
class Lang  : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父对象指针
     */
    explicit Lang(QObject *parent);

    /**
     * @brief 析构函数
     */
    ~Lang();

    /**
     * @brief 获取翻译文本
     * @param name 文本键名
     * @return QString 翻译后的文本
     *
     * 根据当前语言设置返回对应的翻译文本。
     * 如果键名不存在，返回原键名。
     */
    static QString get(const QString& name);

    /**
     * @brief 初始化语言设置
     * @param langType 语言类型，"zhcn"或"en"
     *
     * 初始化全局语言管理器，加载指定语言的翻译字典。
     */
    static void init(const QString& langType = "zhcn");

    /**
     * @brief 加载简体中文翻译
     *
     * 初始化简体中文翻译字典，包含所有UI文本的翻译。
     */
    void initZhCn();

    /**
     * @brief 加载英语翻译
     *
     * 初始化英语翻译字典，包含所有UI文本的翻译。
     */
    void initEn();

private:
    /// @brief 翻译字典，存储键值对
    QHash<QString, QString> dic;
};