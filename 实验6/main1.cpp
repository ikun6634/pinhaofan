#include "shape.h"

int main()
{
    srand((unsigned)time(NULL));
    cout << "===== 几何题库系统【实验6：增加文件保存记录】=====\n";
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
