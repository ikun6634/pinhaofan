// Question.h：一道题的声明。
// 对应实验一（类与对象）、实验二（组合）、实验四（多态）、实验六（恢复答案）。
#pragma once

#include "Shape.h"

#include <memory>

// 【实验二】组合：一道题拥有一个 Shape 对象。
class Question {  // [组合关系]
public:
    Question(int number, std::unique_ptr<Shape> shape);

    // 【实验五】unique_ptr 不可复制，因此禁止拷贝，只允许移动。
    Question(const Question&) = delete;             // [禁止拷贝]
    Question& operator=(const Question&) = delete;  // [禁止拷贝]
    Question(Question&&) noexcept = default;        // [移动构造]
    Question& operator=(Question&&) noexcept = default;  // [移动赋值]

    int number() const;
    const Shape& shape() const;
    void setNumber(int number);

    // 【实验四】通过基类引用调用虚函数完成判分。
    void submit(double areaAnswer, double perimeterAnswer);  // [多态调用]
    // 【实验六】从文件恢复答案和作答状态。
    void restore(double areaAnswer, double perimeterAnswer, bool answered);  // [文件恢复]
    void reset();

    bool answered() const;
    bool areaRight() const;
    bool perimeterRight() const;
    bool allRight() const;
    int score() const;

    double userArea() const;
    double userPerimeter() const;
    double correctArea() const;
    double correctPerimeter() const;

private:
    int number_;
    std::unique_ptr<Shape> shape_;  // 【实验二/五】[组合] + [unique_ptr]
    double userArea_ = 0.0;
    double userPerimeter_ = 0.0;
    bool answered_ = false;
    bool areaRight_ = false;
    bool perimeterRight_ = false;
};
