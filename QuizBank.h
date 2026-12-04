// QuizBank.h：题库类声明。
// 对应实验二（组合/依赖）、实验五（vector）、实验六（文件保存）。
#pragma once

#include "Question.h"

#include <memory>
#include <random>
#include <string>
#include <vector>

// 【实验二】题库组合多道题目；【实验五】用 vector 动态管理题目。
class QuizBank {  // [组合关系] + [vector]
public:
    explicit QuizBank(std::string name = "简单几何图形题库系统");

    void run();  // [主菜单] 显示菜单并分发功能

private:
    // 菜单编号与实现函数一一对应（run() 的 switch 调用这里）
    void startPractice();       // [功能1] 开始一次练习（输入题目数）
    void addOne();              // [功能2] 再增加一题
    void deleteOne();           // [功能3] 删除一题
    void showAll() const;       // [功能4] 查看全部题目（含答案）
    void showWrong() const;     // [功能5] 查看错题
    void showSummary() const;   // [功能6] 查看成绩汇总
    void review() const;        // [功能7] 回看题目（上一题/下一题）
    void saveRecord();          // [功能8] 保存记录到文件
    void loadRecord();          // [功能9] 从文件读取记录
    void clearAll();            // [功能10] 清空题目和成绩
    void redoWrong();           // [功能11] 重做错题
    void redoAll();             // [功能12] 再做全部题目

    // 内部辅助
    // 【实验二】参数是 Question 指针，只使用题目，不拥有题目。
    void runQuestions(const std::vector<Question*>& targets);  // [依赖关系]
    void printQuestion(const Question& question) const;
    void renumber();
    std::unique_ptr<Shape> createShape(int kind);
    int randomInt(int low, int high);
    // 【实验六】记录文件读写。
    bool saveToFile(const std::string& file);  // [ofstream]
    bool loadFromFile(const std::string& file);  // [ifstream]
    bool askLoadOldRecord();

    std::string name_;
    std::string recordFile_ = "quiz_record.txt";
    // 【实验二/五】vector 组合题目，unique_ptr 负责题目生命周期。
    std::vector<std::unique_ptr<Question>> questions_;  // [vector] + [智能指针]
    std::mt19937 rng_;
    bool dataChanged_ = false;
};
