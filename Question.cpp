// Question.cpp：一道题的判分、恢复和重置。
// 对应实验四（虚函数判分）、实验五（unique_ptr 所有权）、实验六（恢复答案）。
#include "Question.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace {

// 浮点数不能直接用 == 比较：允许 max(0.05, 正确答案的 1%) 的误差。
bool nearlyEqual(double userAnswer, double correctAnswer) {  // [浮点误差]
    const double tolerance = std::max(0.05, std::abs(correctAnswer) * 0.01);
    return std::abs(userAnswer - correctAnswer) <= tolerance + 1e-9;
}

}  // namespace

Question::Question(int number, std::unique_ptr<Shape> shape)
    : number_(number), shape_(std::move(shape)) {  // [unique_ptr 所有权转移]
    if (number_ <= 0 || !shape_) {
        throw std::invalid_argument("题目数据不合法");
    }
}

int Question::number() const { return number_; }

const Shape& Question::shape() const { return *shape_; }

void Question::setNumber(int number) {
    if (number <= 0) {
        throw std::invalid_argument("题目编号必须大于 0");
    }
    number_ = number;
}

// 【实验四】shape_->area()/perimeter() 是虚函数，运行时调用具体图形的实现。
void Question::submit(double areaAnswer, double perimeterAnswer) {  // [多态]
    userArea_ = areaAnswer;
    userPerimeter_ = perimeterAnswer;
    areaRight_ = nearlyEqual(areaAnswer, shape_->area());
    perimeterRight_ = nearlyEqual(perimeterAnswer, shape_->perimeter());
    answered_ = true;
}

// 【实验六】从文件恢复：已作答的题重新判分，未作答的题保持未作答。
void Question::restore(double areaAnswer, double perimeterAnswer,
                       bool answered) {
    if (answered) {
        submit(areaAnswer, perimeterAnswer);
        return;
    }
    userArea_ = areaAnswer;
    userPerimeter_ = perimeterAnswer;
    answered_ = false;
    areaRight_ = false;
    perimeterRight_ = false;
}

// 重做前清空答案，但保留图形和题号。
void Question::reset() {
    userArea_ = 0.0;
    userPerimeter_ = 0.0;
    answered_ = false;
    areaRight_ = false;
    perimeterRight_ = false;
}

bool Question::answered() const { return answered_; }

bool Question::areaRight() const { return areaRight_; }

bool Question::perimeterRight() const { return perimeterRight_; }

bool Question::allRight() const {
    return answered_ && areaRight_ && perimeterRight_;
}

int Question::score() const {
    if (!answered_) {
        return 0;
    }
    return (areaRight_ ? 50 : 0) + (perimeterRight_ ? 50 : 0);
}

double Question::userArea() const { return userArea_; }

double Question::userPerimeter() const { return userPerimeter_; }

double Question::correctArea() const { return shape_->area(); }

double Question::correctPerimeter() const { return shape_->perimeter(); }
