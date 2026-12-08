# 简单几何图形题库系统

一个使用 C++17 编写的控制台题库系统，面向小学生练习几何图形的面积和周长。
项目综合运用了类与对象、继承与派生、虚函数多态、`vector`、智能指针和文件输入输出。

## 功能

系统提供 12 项菜单功能：

1. 开始一次练习（输入题目数）
2. 再增加一题
3. 删除一题
4. 查看全部题目（含答案）
5. 查看错题
6. 查看成绩汇总
7. 回看题目（上一题 / 下一题）
8. 保存记录到文件
9. 从文件读取记录
10. 清空题目和成绩
11. 重做错题
12. 再做全部题目
0. 退出程序（自动保存）

支持 6 种图形：正方形、长方形、圆形、三角形、梯形、椭圆。
每题面积 50 分、周长 50 分，答案允许 1% 误差。

## 技术点

- **继承与派生**：`Shape` 抽象基类，派生 6 个图形类
- **多态与虚函数**：纯虚函数 `area()`、`perimeter()`，基类指针调用
- **虚析构**：保证通过 `unique_ptr<Shape>` 正确释放派生对象
- **组合关系**：`Question` 包含 `Shape`，`QuizBank` 包含题目集合
- **STL**：`std::vector<std::unique_ptr<Question>>` 管理动态题目
- **文件流**：`std::ofstream` / `std::ifstream` 保存和读取 `quiz_record.txt`

## 文件说明

```text
Shape.h / Shape.cpp        图形抽象基类与 6 个派生类
Question.h / Question.cpp  一道题：图形、答案、判分
QuizBank.h / QuizBank.cpp  题库：菜单、出题、统计、存档
main.cpp                   程序入口
```

## 编译运行

### Visual Studio 2022

1. 新建“空项目”（C++ 控制台应用）。
2. 把 `Shape.h/.cpp`、`Question.h/.cpp`、`QuizBank.h/.cpp`、`main.cpp` 加入项目。
3. 项目属性 → C/C++ → 语言 → C++ 语言标准：`ISO C++17`。
4. 项目属性 → C/C++ → 命令行 → 其他选项：加入 `/utf-8`。
5. 编译运行。

也可以直接打开仓库中的 Visual Studio 解决方案（如果已包含）。

## 记录文件

程序会在运行目录生成 `quiz_record.txt`，格式为：

```text
GeoQuizRecord 1
题目数量
题号|图形编码|用户面积|用户周长|是否作答
```

启动时可以选择读取上次记录，退出时如果有改动会自动保存。

## 作者

- GitHub：[@ikun6634](https://github.com/ikun6634)
- 仓库：[pinhaofan](https://github.com/ikun6634/pinhaofan)
