/**
 * @file main.cpp
 * @brief ScreenCapture应用程序入口点
 * 
 * 这是ScreenCapture截图工具的主程序文件，负责启动Qt应用程序框架，
 * 初始化应用配置，处理命令行参数，并进入主事件循环。
 */

#include <QtWidgets/QApplication>
#include "App/App.h"

/**
 * @brief 应用程序主入口函数
 * @param argc 命令行参数数量
 * @param argv 命令行参数数组
 * @return int 程序退出码
 * 
 * 应用程序执行流程：
 * 1. 创建Qt应用程序实例
 * 2. 初始化ScreenCapture应用配置(App::init())
 * 3. 解析并处理命令行参数
 * 4. 进入Qt主事件循环
 * 5. 清理应用资源(App::dispose())
 * 6. 返回退出码
 * 
 * 支持的命令行参数：
 * --path:"路径"         设置截图保存路径
 * --lang:en|zhcn        设置界面语言
 * --cap:mode,params     指定截图模式
 * --pin:mode,params     指定钉图模式
 * --comp:quality,scale  设置图像压缩参数
 * --tool:"btn1,btn2..." 自定义工具栏按钮
 * 
 * 退出码含义：
 * 0: 正常退出
 * 1: 关闭按钮退出
 * 2: 右键退出
 * 3: ESC键退出
 * 4-7: 各种复制操作退出
 * 8: 保存文件退出
 * 9: 保存到剪贴板退出
 */
int main(int argc, char* argv[])
{
    // 创建Qt应用程序实例，处理命令行参数
    QApplication a(argc, argv);
    
    // 初始化ScreenCapture应用配置
    // 包括：解析命令行参数、设置语言、初始化工具栏等
    App::init();
    
    // 进入Qt主事件循环
    // 处理所有UI事件、用户输入、系统消息等
    auto resut = a.exec();
    
    // 清理应用资源
    // 包括：保存配置、释放内存、关闭窗口等
    App::dispose();
    
    // 返回程序退出码
    return resut;
}
