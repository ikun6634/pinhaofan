#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

class Shape
{
public:
    virtual double getArea() const = 0;
    virtual double getPerimeter() const = 0;
    virtual void showQuestion() const = 0;
    virtual string getTypeName() const = 0;
    virtual void saveInfo(ofstream& out) const = 0;
    virtual ~Shape() {}

    bool operator>(const Shape& other) const
    {
        return this->getArea() > other.getArea();
    }
    bool operator<(const Shape& other) const
    {
        return this->getArea() < other.getArea();
    }
};

class Square : public Shape
{
private:
    double side;
public:
    Square(double s) : side(s) {}
    double getArea() const override { return side * side; }
    double getPerimeter() const override { return 4 * side; }
    void showQuestion() const override
    {
        cout << "【正方形】边长 = " << side << endl;
    }
    string getTypeName() const override { return "正方形"; }
    void saveInfo(ofstream& out) const override
    {
        out << "正方形 边长:" << side;
    }
};

class Rectangle : public Shape
{
private:
    double w, h;
public:
    Rectangle(double width, double height) : w(width), h(height) {}
    double getArea() const override { return w * h; }
    double getPerimeter() const override { return 2 * (w + h); }
    void showQuestion() const override
    {
        cout << "【长方形】长 = " << w << "，宽 = " << h << endl;
    }
    string getTypeName() const override { return "长方形"; }
    void saveInfo(ofstream& out) const override
    {
        out << "长方形 长:" << w << " 宽:" << h;
    }
};

class Circle : public Shape
{
private:
    double r;
public:
    Circle(double radius) : r(radius) {}
    double getArea() const override { return acos(-1.0) * r * r; }
    double getPerimeter() const override { return 2 * acos(-1.0) * r; }
    void showQuestion() const override
    {
        cout << "【圆形】半径 = " << r << endl;
    }
    string getTypeName() const override { return "圆形"; }
    void saveInfo(ofstream& out) const override
    {
        out << "圆形 半径:" << r;
    }
};

class Triangle : public Shape
{
private:
    double a, b, c;
public:
    Triangle(double sa, double sb, double sc) : a(sa), b(sb), c(sc) {}
    double getArea() const override
    {
        double p = (a + b + c) / 2.0;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }
    double getPerimeter() const override { return a + b + c; }
    void showQuestion() const override
    {
        cout << "【三角形】三边：" << a << " " << b << " " << c << endl;
    }
    string getTypeName() const override { return "三角形"; }
    void saveInfo(ofstream& out) const override
    {
        out << "三角形 三边:" << a << "," << b << "," << c;
    }
};

class Trapezoid : public Shape
{
private:
    double top, bottom, h, l1, l2;
public:
    Trapezoid(double t, double b, double hi, double ll1, double ll2)
        : top(t), bottom(b), h(hi), l1(ll1), l2(ll2) {
    }
    double getArea() const override { return (top + bottom) * h / 2.0; }
    double getPerimeter() const override { return top + bottom + l1 + l2; }
    void showQuestion() const override
    {
        cout << "【梯形】上底=" << top << " 下底=" << bottom << " 高=" << h << endl;
    }
    string getTypeName() const override { return "梯形"; }
    void saveInfo(ofstream& out) const override
    {
        out << "梯形 上底:" << top << " 下底:" << bottom << " 高:" << h;
    }
};

class QuestionBank
{
private:
    vector<Shape*> quesList;
    vector<bool> areaOk, periOk;
public:
    ~QuestionBank()
    {
        for (auto p : quesList) delete p;
    }
    void addQuestion(Shape* p)
    {
        quesList.push_back(p);
        areaOk.push_back(false);
        periOk.push_back(false);
    }
    int getSize() const { return quesList.size(); }
    void setResult(int idx, bool aOk, bool pOk)
    {
        if (idx >= 0 && idx < getSize())
        {
            areaOk[idx] = aOk;
            periOk[idx] = pOk;
        }
    }
    Shape* getQues(int idx) { return quesList[idx]; }
    bool getAreaResult(int idx) { return areaOk[idx]; }
    bool getPeriResult(int idx) { return periOk[idx]; }

    bool saveRecordToFile(const string& filename)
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
};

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

int main()
{
    srand((unsigned)time(NULL));
    cout << "===== 几何题库系统【实验6：文件保存记录】=====\n";
    int n;
    cout << "请输入本次练习题目数量：";
    cin >> n;

    QuestionBank bank;
    for (int i = 0; i < n; ++i)
    {
        bank.addQuestion(randomCreateShape());
    }

    for (int i = 0; i < n; ++i)
    {
        Shape* cur = bank.getQues(i);
        cout << "\n第 " << i + 1 << " 题：\n";
        cur->showQuestion();

        double ansA, ansP;
        cout << "输入你算出的面积：";
        cin >> ansA;
        cout << "输入你算出的周长：";
        cin >> ansP;

        bool aRight = isEqual(ansA, cur->getArea());
        bool pRight = isEqual(ansP, cur->getPerimeter());
        bank.setResult(i, aRight, pRight);

        if (aRight && pRight)
            cout << "✅ 全部正确！\n";
        else
        {
            cout << "❌ 答案有误\n";
            cout << "   正确面积：" << fixed << setprecision(3) << cur->getArea() << "\n";
            cout << "   正确周长：" << fixed << setprecision(3) << cur->getPerimeter() << "\n";
        }
    }

    int allRight = 0;
    for (int i = 0; i < n; ++i)
    {
        if (bank.getAreaResult(i) && bank.getPeriResult(i))
            allRight++;
    }
    cout << "\n===== 成绩汇总 =====\n";
    cout << "总题数：" << n << "\n";
    cout << "面积周长全部答对：" << allRight << " 题\n";
    cout << "正确率：" << allRight * 100.0 / n << " %\n";

    if (n >= 2)
    {
        Shape* s1 = bank.getQues(0);
        Shape* s2 = bank.getQues(1);
        cout << "\n===== 运算符重载比较面积 =====\n";
        if (*s1 > *s2)
            cout << "第1题图形面积 > 第2题图形面积\n";
        else if (*s1 < *s2)
            cout << "第1题图形面积 < 第2题图形面积\n";
        else
            cout << "两个图形面积相等\n";
    }

    if (bank.saveRecordToFile("record.txt"))
    {
        cout << "\n✅ 做题记录已保存到 record.txt\n";
    }
    else
    {
        cout << "\n❌ 文件保存失败\n";
    }

    char ch;
    cout << "\n是否回看所有题目？(y/n): ";
    cin >> ch;
    if (ch == 'y' || ch == 'Y')
    {
        for (int i = 0; i < n; ++i)
        {
            Shape* cur = bank.getQues(i);
            cout << "\n【回看 第" << i + 1 << "题】\n";
            cur->showQuestion();
            cout << "正确面积：" << fixed << setprecision(3) << cur->getArea() << "\n";
            cout << "正确周长：" << fixed << setprecision(3) << cur->getPerimeter() << "\n";
        }
    }
    cout << "\n程序结束\n";
    return 0;
}
