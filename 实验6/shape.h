#ifndef SHAPE_H
#define SHAPE_H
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
    Square(double s);
    double getArea() const override;
    double getPerimeter() const override;
    void showQuestion() const override;
    string getTypeName() const override;
    void saveInfo(ofstream& out) const override;
};

class Rectangle : public Shape
{
private:
    double w, h;
public:
    Rectangle(double width, double height);
    double getArea() const override;
    double getPerimeter() const override;
    void showQuestion() const override;
    string getTypeName() const override;
    void saveInfo(ofstream& out) const override;
};

class Circle : public Shape
{
private:
    double r;
public:
    Circle(double radius);
    double getArea() const override;
    double getPerimeter() const override;
    void showQuestion() const override;
    string getTypeName() const override;
    void saveInfo(ofstream& out) const override;
};

class Triangle : public Shape
{
private:
    double a, b, c;
public:
    Triangle(double sa, double sb, double sc);
    double getArea() const override;
    double getPerimeter() const override;
    void showQuestion() const override;
    string getTypeName() const override;
    void saveInfo(ofstream& out) const override;
};

class Trapezoid : public Shape
{
private:
    double top, bottom, h, l1, l2;
public:
    Trapezoid(double t, double b, double hi, double ll1, double ll2);
    double getArea() const override;
    double getPerimeter() const override;
    void showQuestion() const override;
    string getTypeName() const override;
    void saveInfo(ofstream& out) const override;
};

class QuestionBank
{
private:
    vector<Shape*> quesList;
    vector<bool> areaOk, periOk;
public:
    ~QuestionBank();
    void addQuestion(Shape* p);
    int getSize() const;
    void setResult(int idx, bool aOk, bool pOk);
    Shape* getQues(int idx);
    bool getAreaResult(int idx);
    bool getPeriResult(int idx);
    bool saveRecordToFile(const string& filename);
};

Shape* randomCreateShape();
bool isEqual(double x, double y);
#endif
#pragma once
