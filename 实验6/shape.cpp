#include "shape.h"

Square::Square(double s) : side(s) {}
double Square::getArea() const { return side * side; }
double Square::getPerimeter() const { return 4 * side; }
void Square::showQuestion() const
{
    cout << "【正方形】边长 = " << side << endl;
}
string Square::getTypeName() const { return "正方形"; }
void Square::saveInfo(ofstream& out) const
{
    out << "正方形 边长:" << side;
}

Rectangle::Rectangle(double width, double height) : w(width), h(height) {}
double Rectangle::getArea() const { return w * h; }
double Rectangle::getPerimeter() const { return 2 * (w + h); }
void Rectangle::showQuestion() const
{
    cout << "【长方形】长 = " << w << "，宽 = " << h << endl;
}
string Rectangle::getTypeName() const { return "长方形"; }
void Rectangle::saveInfo(ofstream& out) const
{
    out << "长方形 长:" << w << " 宽:" << h;
}

Circle::Circle(double radius) : r(radius) {}
double Circle::getArea() const { return acos(-1.0) * r * r; }
double Circle::getPerimeter() const { return 2 * acos(-1.0) * r; }
void Circle::showQuestion() const
{
    cout << "【圆形】半径 = " << r << endl;
}
string Circle::getTypeName() const { return "圆形"; }
void Circle::saveInfo(ofstream& out) const
{
    out << "圆形 半径:" << r;
}

Triangle::Triangle(double sa, double sb, double sc) : a(sa), b(sb), c(sc) {}
double Triangle::getArea() const
{
    double p = (a + b + c) / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}
double Triangle::getPerimeter() const { return a + b + c; }
void Triangle::showQuestion() const
{
    cout << "【三角形】三边：" << a << " " << b << " " << c << endl;
}
string Triangle::getTypeName() const { return "三角形"; }
void Triangle::saveInfo(ofstream& out) const
{
    out << "三角形 三边:" << a << "," << b << "," << c;
}

Trapezoid::Trapezoid(double t, double b, double hi, double ll1, double ll2)
    : top(t), bottom(b), h(hi), l1(ll1), l2(ll2) {
}
double Trapezoid::getArea() const { return (top + bottom) * h / 2.0; }
double Trapezoid::getPerimeter() const { return top + bottom + l1 + l2; }
void Trapezoid::showQuestion() const
{
    cout << "【梯形】上底=" << top << " 下底=" << bottom << " 高=" << h << endl;
}
string Trapezoid::getTypeName() const { return "梯形"; }
void Trapezoid::saveInfo(ofstream& out) const
{
    out << "梯形 上底:" << top << " 下底:" << bottom << " 高:" << h;
}

QuestionBank::~QuestionBank()
{
    for (auto p : quesList)
        delete p;
}
void QuestionBank::addQuestion(Shape* p)
{
    quesList.push_back(p);
    areaOk.push_back(false);
    periOk.push_back(false);
}
int QuestionBank::getSize() const
{
    return quesList.size();
}
void QuestionBank::setResult(int idx, bool aOk, bool pOk)
{
    if (idx >= 0 && idx < getSize())
    {
        areaOk[idx] = aOk;
        periOk[idx] = pOk;
    }
}
Shape* QuestionBank::getQues(int idx)
{
    return quesList[idx];
}
bool QuestionBank::getAreaResult(int idx)
{
    return areaOk[idx];
}
bool QuestionBank::getPeriResult(int idx)
{
    return periOk[idx];
}

bool QuestionBank::saveRecordToFile(const string& filename)
{
    ofstream out(filename);
    if (!out.is_open()) return false;
    out << "几何题库练习记录\n";
    for (int i = 0; i < getSize(); i++)
    {
        Shape* s = quesList[i];
        out << i + 1 << ". ";
        s->saveInfo(out);
        out << " | 面积:" << (areaOk[i] ? "对" : "错");
        out << " | 周长:" << (periOk[i] ? "对" : "错") << "\n";
    }
    out.close();
    return true;
}

Shape* randomCreateShape()
{
    int type = rand() % 5;
    double v1 = rand() % 6 + 2;
    double v2 = rand() % 6 + 2;
    double v3 = rand() % 6 + 2;
    switch (type)
    {
    case 0: return new Square(v1);
    case 1: return new Rectangle(v1, v2);
    case 2: return new Circle(v1);
    case 3: return new Triangle(v1, v2, v3);
    case 4: return new Trapezoid(v1, v2, v3, v1, v2);
    default: return new Square(2);
    }
}
bool isEqual(double x, double y)
{
    return fabs(x - y) < 1e-2;
}
