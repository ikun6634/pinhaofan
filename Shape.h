// Shape.h：几何图形抽象基类及 6 个派生类的声明。
// 对应实验一（类与对象）、实验三（继承）、实验四（多态）、实验六（编码保存）。
#pragma once

#include <memory>
#include <string>

// 【实验一/三/四】抽象基类：定义统一接口，派生类实现具体图形。
// 数据成员放在派生类的 private 中，外部只能通过成员函数访问。
class Shape {
public:
    // 【实验四】虚析构：通过基类指针删除派生对象时，保证派生类析构被调用。
    virtual ~Shape() = default;  // [虚析构]

    // [纯虚函数] 下面 6 个接口都由派生类实现（= 0）。
    virtual std::string type() const = 0;     // 图形名称
    virtual std::string known() const = 0;    // 题目给出的条件
    virtual std::string hint() const = 0;     // 面积、周长公式
    virtual std::string encode() const = 0;   // 保存到文件时使用的格式
    // 【实验四】纯虚函数：派生类必须实现面积、周长等接口。
    virtual double area() const = 0;       // [纯虚函数]
    virtual double perimeter() const = 0;  // [纯虚函数]
};

class Square : public Shape {  // [公有继承]
public:
    explicit Square(int side);
    // [override] 重写基类纯虚函数
    std::string type() const override;
    std::string known() const override;
    std::string hint() const override;
    std::string encode() const override;
    double area() const override;
    double perimeter() const override;

private:
    int side_;
};

class Rectangle : public Shape {
public:
    Rectangle(int length, int width);
    std::string type() const override;
    std::string known() const override;
    std::string hint() const override;
    std::string encode() const override;
    double area() const override;
    double perimeter() const override;

private:
    int length_;
    int width_;
};

class Circle : public Shape {
public:
    explicit Circle(int radius);
    std::string type() const override;
    std::string known() const override;
    std::string hint() const override;
    std::string encode() const override;
    double area() const override;
    double perimeter() const override;

private:
    int radius_;
};

class Triangle : public Shape {
public:
    Triangle(double a, double b, double c);
    std::string type() const override;
    std::string known() const override;
    std::string hint() const override;
    std::string encode() const override;
    double area() const override;
    double perimeter() const override;

private:
    bool isRight(double& legA, double& legB) const;

    double a_;
    double b_;
    double c_;
};

class Trapezoid : public Shape {
public:
    Trapezoid(double top, double bottom, double height, double leg);
    std::string type() const override;
    std::string known() const override;
    std::string hint() const override;
    std::string encode() const override;
    double area() const override;
    double perimeter() const override;

private:
    double top_;
    double bottom_;
    double height_;
    double leg_;
};

class Ellipse : public Shape {
public:
    Ellipse(int semiMajor, int semiMinor);
    std::string type() const override;
    std::string known() const override;
    std::string hint() const override;
    std::string encode() const override;
    double area() const override;
    double perimeter() const override;

private:
    int semiMajor_;
    int semiMinor_;
};

// 【实验六】从保存文件中的一行文本恢复具体图形。
std::unique_ptr<Shape> decodeShape(const std::string& text);  // [工厂函数]
