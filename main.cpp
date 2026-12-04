// main.cpp：程序入口。
// 对应实验一（对象创建与生命周期）和实验六（中文控制台输出）。
#include "QuizBank.h"

#include <exception>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // 源文件是 UTF-8，控制台也设为 UTF-8，避免中文乱码。
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleTitleW(L"几何图形题库");
#endif

    try {
        // 【实验一】在栈上创建题库对象，离开作用域时自动析构。
        QuizBank bank;  // [栈对象]
        bank.run();
    } catch (const std::exception& error) {  // [异常处理]
        std::cerr << "程序异常：" << error.what() << '\n';
        return 1;
    }
    return 0;
}
