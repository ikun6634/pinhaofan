// Shape.cpp：6 个图形的构造、题面、面积/周长公式和编码实现。
// 对应实验一（构造与封装）、实验三（派生类实现）、实验四（虚函数重写）、
// 实验六（encode/decodeShape 文件编码）。
#include "Shape.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {

constexpr double kPi = 3.14159;

// 将 double 格式化为最多两位小数，并去掉末尾多余的 0。
std::string fmt(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    std::string text = out.str();
    while (!text.empty() && text.back() == '0') {
        text.pop_back();
    }
    if (!text.empty() && text.back() == '.') {
        text.pop_back();
    }
    return text;
}

void requirePositive(double value, const char* name) {
    if (!(value > 0.0)) {
        throw std::invalid_argument(std::string(name) + "必须大于 0");
    }
}

}  // namespace

// 【实验一】构造函数检查数据合法性，保证对象创建后处于有效状态。
Square::Square(int side) : side_(side) {  // [构造函数]
    if (side_ <= 0) {
        throw std::invalid_argument("边长必须大于 0");
    }
}
std::string Square::type() const { return "正方形"; }
std::string Square::known() const { return "边长 = " + std::to_string(side_); }
std::string Square::hint() const {
    return "面积 = 边长 × 边长；周长 = 边长 × 4";
}
std::string Square::encode() const {  // [编码/序列化]
    return "Square|" + std::to_string(side_);
}
// 【实验四】这里重写基类纯虚函数；通过 Shape* 调用时会执行本函数。
double Square::area() const {  // [虚函数重写]
    return static_cast<double>(side_) * side_;
}
double Square::perimeter() const { return side_ * 4.0; }

Rectangle::Rectangle(int length, int width) : length_(length), width_(width) {
    if (length_ <= 0 || width_ <= 0) {
        throw std::invalid_argument("长和宽必须大于 0");
    }
}
std::string Rectangle::type() const { return "长方形"; }
std::string Rectangle::known() const {
    return "长 = " + std::to_string(length_) + "，宽 = " +
           std::to_string(width_);
}
std::string Rectangle::hint() const {
    return "面积 = 长 × 宽；周长 = (长 + 宽) × 2";
}
std::string Rectangle::encode() const {
    return "Rectangle|" + std::to_string(length_) + "|" +
           std::to_string(width_);
}
double Rectangle::area() const {
    return static_cast<double>(length_) * width_;
}
double Rectangle::perimeter() const {
    return (length_ + width_) * 2.0;
}

Circle::Circle(int radius) : radius_(radius) {
    if (radius_ <= 0) {
        throw std::invalid_argument("半径必须大于 0");
    }
}
std::string Circle::type() const { return "圆形"; }
std::string Circle::known() const {
    return "半径 = " + std::to_string(radius_);
}
std::string Circle::hint() const {
    return "面积 = π × 半径 × 半径；周长 = 2 × π × 半径（π 取 3.14159）";
}
std::string Circle::encode() const {
    return "Circle|" + std::to_string(radius_);
}
double Circle::area() const { return kPi * radius_ * radius_; }
double Circle::perimeter() const { return 2.0 * kPi * radius_; }

Triangle::Triangle(double a, double b, double c) : a_(a), b_(b), c_(c) {
    requirePositive(a_, "边长");
    requirePositive(b_, "边长");
    requirePositive(c_, "边长");
    if (a_ + b_ <= c_ || a_ + c_ <= b_ || b_ + c_ <= a_) {
        throw std::invalid_argument("三条边不能构成三角形");
    }
}
// 判断是否为直角三角形：排序后检查两条短边平方和是否等于最长边平方。
bool Triangle::isRight(double& legA, double& legB) const {
    double sides[3] = {a_, b_, c_};
    std::sort(sides, sides + 3);
    const double eps = std::max(1.0, sides[2] * sides[2]) * 1e-9;
    if (std::abs(sides[0] * sides[0] + sides[1] * sides[1] -
                 sides[2] * sides[2]) <= eps) {
        legA = sides[0];
        legB = sides[1];
        return true;
    }
    return false;
}
std::string Triangle::type() const { return "三角形"; }
std::string Triangle::known() const {
    double a = 0.0;
    double b = 0.0;
    if (isRight(a, b)) {
        return "两条直角边 = " + fmt(a) + "、" + fmt(b) + "，斜边 = " +
               fmt(std::sqrt(a * a + b * b));
    }
    return "三条边 = " + fmt(a_) + "、" + fmt(b_) + "、" + fmt(c_);
}
std::string Triangle::hint() const {
    double a = 0.0;
    double b = 0.0;
    if (isRight(a, b)) {
        return "面积 = 直角边1 × 直角边2 ÷ 2；周长 = 三边之和";
    }
    return "面积用海伦公式；周长 = 三边之和";
}
std::string Triangle::encode() const {
    return "Triangle|" + std::to_string(a_) + "|" + std::to_string(b_) +
           "|" + std::to_string(c_);
}
double Triangle::area() const {
    double a = 0.0;
    double b = 0.0;
    if (isRight(a, b)) {
        return a * b / 2.0;
    }
    const double s = (a_ + b_ + c_) / 2.0;
    return std::sqrt(std::max(0.0, s * (s - a_) * (s - b_) * (s - c_)));
}
double Triangle::perimeter() const { return a_ + b_ + c_; }

Trapezoid::Trapezoid(double top, double bottom, double height, double leg)
    : top_(top), bottom_(bottom), height_(height), leg_(leg) {
    requirePositive(top_, "上底");
    requirePositive(bottom_, "下底");
    requirePositive(height_, "高");
    requirePositive(leg_, "腰");
    if (bottom_ <= top_ || leg_ <= (bottom_ - top_) / 2.0) {
        throw std::invalid_argument("梯形数据不合法");
    }
}
std::string Trapezoid::type() const { return "梯形"; }
std::string Trapezoid::known() const {
    return "上底 = " + fmt(top_) + "，下底 = " + fmt(bottom_) +
           "，高 = " + fmt(height_) + "，腰 = " + fmt(leg_) +
           "（两腰相等）";
}
std::string Trapezoid::hint() const {
    return "面积 = (上底 + 下底) × 高 ÷ 2；周长 = 上底 + 下底 + 2 × 腰";
}
std::string Trapezoid::encode() const {
    return "Trapezoid|" + std::to_string(top_) + "|" +
           std::to_string(bottom_) + "|" + std::to_string(height_) + "|" +
           std::to_string(leg_);
}
double Trapezoid::area() const {
    return (top_ + bottom_) * height_ / 2.0;
}
double Trapezoid::perimeter() const {
    return top_ + bottom_ + 2.0 * leg_;
}

Ellipse::Ellipse(int semiMajor, int semiMinor)
    : semiMajor_(semiMajor), semiMinor_(semiMinor) {
    if (semiMajor_ <= 0 || semiMinor_ <= 0) {
        throw std::invalid_argument("半轴必须大于 0");
    }
    if (semiMajor_ < semiMinor_) {
        std::swap(semiMajor_, semiMinor_);
    }
}
std::string Ellipse::type() const { return "椭圆"; }
std::string Ellipse::known() const {
    return "长半轴 = " + std::to_string(semiMajor_) + "，短半轴 = " +
           std::to_string(semiMinor_);
}
std::string Ellipse::hint() const {
    return "面积 = π × 长半轴 × 短半轴；周长用近似公式 "
           "π[3(a+b) − √((3a+b)(a+3b))]（π 取 3.14159）";
}
std::string Ellipse::encode() const {
    return "Ellipse|" + std::to_string(semiMajor_) + "|" +
           std::to_string(semiMinor_);
}
double Ellipse::area() const {
    return kPi * semiMajor_ * semiMinor_;
}
// 椭圆周长使用 Ramanujan 近似公式：π[3(a+b)-√((3a+b)(a+3b))]。
double Ellipse::perimeter() const {
    const double a = semiMajor_;
    const double b = semiMinor_;
    return kPi * (3.0 * (a + b) -
                  std::sqrt((3.0 * a + b) * (a + 3.0 * b)));
}

// 【实验六】按 '|' 拆分编码，再根据类型字段创建对应派生类对象。
std::unique_ptr<Shape> decodeShape(const std::string& text) {  // [工厂函数]
    std::vector<std::string> fields;
    std::stringstream input(text);
    std::string field;
    while (std::getline(input, field, '|')) {
        fields.push_back(field);
    }
    if (fields.size() < 2) {
        throw std::invalid_argument("图形记录不完整");
    }

    const std::string& kind = fields[0];
    if (kind == "Square" && fields.size() == 2) {
        return std::make_unique<Square>(std::stoi(fields[1]));
    }
    if (kind == "Rectangle" && fields.size() == 3) {
        return std::make_unique<Rectangle>(std::stoi(fields[1]),
                                           std::stoi(fields[2]));
    }
    if (kind == "Circle" && fields.size() == 2) {
        return std::make_unique<Circle>(std::stoi(fields[1]));
    }
    if (kind == "Triangle" && fields.size() == 4) {
        return std::make_unique<Triangle>(std::stod(fields[1]),
                                          std::stod(fields[2]),
                                          std::stod(fields[3]));
    }
    if (kind == "Trapezoid" && fields.size() == 5) {
        return std::make_unique<Trapezoid>(
            std::stod(fields[1]), std::stod(fields[2]),
            std::stod(fields[3]), std::stod(fields[4]));
    }
    if (kind == "Ellipse" && fields.size() == 3) {
        return std::make_unique<Ellipse>(std::stoi(fields[1]),
                                         std::stoi(fields[2]));
    }
    throw std::invalid_argument("无法识别的图形记录：" + kind);
}
