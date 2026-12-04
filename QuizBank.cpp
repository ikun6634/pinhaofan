// QuizBank.cpp：题库主逻辑，包括菜单、出题、统计、回看和存档。
// 对应实验二（组合/依赖）、实验三（派生图形）、实验四（多态）、
// 实验五（vector + unique_ptr）、实验六（fstream 保存/读取）。
//
// 记录文件 quiz_record.txt 格式：
//   GeoQuizRecord 1
//   题目数量
//   题号|图形编码|用户面积|用户周长|是否作答
#include "QuizBank.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

std::string trim(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\n输入结束，程序退出。\n";
        std::exit(0);
    }
    return trim(line);
}

int readInt(const std::string& prompt, int low, int high) {
    while (true) {
        const std::string text = readLine(prompt);
        try {
            std::size_t used = 0;
            const long long value = std::stoll(text, &used);
            if (used == text.size() && value >= low && value <= high) {
                return static_cast<int>(value);
            }
        } catch (...) {
        }
        std::cout << "输入无效，请输入 " << low << " 到 " << high
                  << " 之间的整数。\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        const std::string text = readLine(prompt);
        try {
            std::size_t used = 0;
            const double value = std::stod(text, &used);
            if (used == text.size() && std::isfinite(value) && value >= 0.0) {
                return value;
            }
        } catch (...) {
        }
        std::cout << "输入无效，请输入不小于 0 的数字，例如 12.56。\n";
    }
}

bool askYesNo(const std::string& prompt) {
    while (true) {
        const std::string answer = readLine(prompt + "（y/n）：");
        if (answer == "y" || answer == "Y" || answer == "yes" ||
            answer == "是") {
            return true;
        }
        if (answer == "n" || answer == "N" || answer == "no" ||
            answer == "否") {
            return false;
        }
        std::cout << "请输入 y 或 n。\n";
    }
}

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

void title(const std::string& text) {
    std::cout << "\n============================================================\n";
    std::cout << "  " << text << '\n';
    std::cout << "============================================================\n";
}

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : text) {
        if (ch == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    return parts;
}

}  // namespace

QuizBank::QuizBank(std::string name)
    : name_(std::move(name)), rng_(std::random_device{}()) {}

// 主循环：启动时询问是否读取记录，然后反复显示菜单。
void QuizBank::run() {  // [主菜单] switch 分发功能
    title(name_ + "（完整版）");
    std::cout << "本程序会随机出正方形、长方形、圆形、三角形、梯形、椭圆的题目，\n";
    std::cout << "计算出它的面积和周长就行！\n";
    std::cout << "记录文件：" << recordFile_
              << "（就放在程序 exe 所在的那个文件夹里）\n";

    askLoadOldRecord();

    while (true) {
        title("主菜单");
        std::cout << "1. 开始一次练习（输入题目数）\n";
        std::cout << "2. 再增加一题\n";
        std::cout << "3. 删除一题\n";
        std::cout << "4. 查看全部题目（含答案）\n";
        std::cout << "5. 查看错题\n";
        std::cout << "6. 查看成绩汇总\n";
        std::cout << "7. 回看题目（上一题 / 下一题）\n";
        std::cout << "8. 保存记录到文件\n";
        std::cout << "9. 从文件读取记录\n";
        std::cout << "10. 清空题目和成绩\n";
        std::cout << "11. 重做错题\n";
        std::cout << "12. 再做全部题目\n";
        std::cout << "0. 退出程序（自动保存）\n";

        const int choice = readInt("请选择：", 0, 12);
        switch (choice) {
            case 0:  // [功能0] 退出程序（自动保存）
                if (dataChanged_) {
                    std::cout << "\n正在自动保存...\n";
                    saveToFile(recordFile_);
                }
                std::cout << "感谢使用，再见！\n";
                return;
            case 1:  // [功能1] 开始一次练习
                startPractice();
                break;
            case 2:  // [功能2] 再增加一题
                addOne();
                break;
            case 3:  // [功能3] 删除一题
                deleteOne();
                break;
            case 4:  // [功能4] 查看全部题目
                showAll();
                break;
            case 5:  // [功能5] 查看错题
                showWrong();
                break;
            case 6:  // [功能6] 查看成绩汇总
                showSummary();
                break;
            case 7:  // [功能7] 回看题目
                review();
                break;
            case 8:  // [功能8] 保存记录
                saveRecord();
                break;
            case 9:  // [功能9] 读取记录
                loadRecord();
                break;
            case 10:  // [功能10] 清空题目和成绩
                clearAll();
                break;
            case 11:  // [功能11] 重做错题
                redoWrong();
                break;
            case 12:  // [功能12] 再做全部题目
                redoAll();
                break;
            default:
                break;
        }
    }
}

bool QuizBank::askLoadOldRecord() {
    const std::string answer =
        readLine("要读取上次保存的记录吗？(1=是, 0=不要)：");
    if (answer != "1") {
        return false;
    }
    if (!std::filesystem::exists(recordFile_)) {
        std::cout << "读取失败：还没有记录文件"
                     "（第一次运行就是这样的，输入 0 跳过即可）。\n";
        return false;
    }
    return loadFromFile(recordFile_);
}

// 【实验五】清空旧题后生成 count 道题，用 vector::push_back 加入题库。
// 图形类型先按 0～5 循环再打乱，既保证种类均衡又不固定顺序。
void QuizBank::startPractice() {  // [功能1] 开始一次练习
    if (!questions_.empty() &&
        !askYesNo("当前已有题目，重新开始会清空它们，继续吗？")) {
        return;
    }

    title("开始一次练习");
    const int count =
        readInt("请输入本次练习的题目数量（1-30）：", 1, 30);

    questions_.clear();
    std::vector<int> kinds;
    for (int i = 0; i < count; ++i) {
        kinds.push_back(i % 6);
    }
    std::shuffle(kinds.begin(), kinds.end(), rng_);  // [随机数]

    for (int i = 0; i < count; ++i) {
        questions_.push_back(std::make_unique<Question>(
            i + 1, createShape(kinds[i])));  // [vector] + [智能指针]
    }
    renumber();
    dataChanged_ = true;

    std::vector<Question*> targets;
    for (const std::unique_ptr<Question>& question : questions_) {
        targets.push_back(question.get());
    }
    runQuestions(targets);
}

void QuizBank::addOne() {  // [功能2] 再增加一题
    auto shape = createShape(randomInt(0, 5));
    questions_.push_back(std::make_unique<Question>(
        static_cast<int>(questions_.size()) + 1, std::move(shape)));
    dataChanged_ = true;

    std::vector<Question*> target{questions_.back().get()};
    runQuestions(target);
}

// 【实验五】erase 删除 unique_ptr，被删除题目自动析构；随后重新编号。
void QuizBank::deleteOne() {  // [功能3] 删除一题
    if (questions_.empty()) {
        std::cout << "当前没有题目可删除。\n";
        return;
    }

    std::cout << "\n当前题目：\n";
    for (std::size_t i = 0; i < questions_.size(); ++i) {
        const Question& question = *questions_[i];
        std::cout << "[" << (i + 1) << "] 第 " << question.number()
                  << " 题  " << question.shape().type();
        if (!question.answered()) {
            std::cout << "（未作答）";
        } else if (question.allRight()) {
            std::cout << "（全对）";
        } else {
            std::cout << "（有错）";
        }
        std::cout << '\n';
    }

    const int index = readInt("\n要删除第几题？（0 取消）：", 0,
                              static_cast<int>(questions_.size()));
    if (index == 0) {
        return;
    }
    questions_.erase(questions_.begin() + (index - 1));  // [vector 删除]
    renumber();
    dataChanged_ = true;
    std::cout << "已删除，剩下的题目已重新编号。\n";
}

void QuizBank::printQuestion(const Question& question) const {  // [单题显示]
    std::cout << "\n第 " << question.number() << " 题【"
              << question.shape().type() << "】\n";
    std::cout << "已知条件：" << question.shape().known() << '\n';
    std::cout << "公式提示：" << question.shape().hint() << '\n';

    if (!question.answered()) {
        std::cout << "你的答案：未作答\n";
    } else {
        std::cout << "你的答案：面积 " << fmt(question.userArea())
                  << "，周长 " << fmt(question.userPerimeter()) << '\n';
    }
    std::cout << "正确答案：面积 " << fmt(question.correctArea())
              << "，周长 " << fmt(question.correctPerimeter()) << '\n';
    if (question.answered()) {
        std::cout << "判定结果：面积"
                  << (question.areaRight() ? "正确" : "错误") << "，周长"
                  << (question.perimeterRight() ? "正确" : "错误")
                  << "，本题 " << question.score() << " 分。\n";
    }
}

void QuizBank::showAll() const {  // [功能4] 查看全部题目（含答案）
    if (questions_.empty()) {
        std::cout << "当前没有题目。\n";
        return;
    }
    title("全部题目（含答案）");
    for (const std::unique_ptr<Question>& question : questions_) {
        printQuestion(*question);
    }
}

void QuizBank::showWrong() const {  // [功能5] 查看错题
    if (questions_.empty()) {
        std::cout << "当前没有题目。\n";
        return;
    }
    int count = 0;
    title("错题");
    for (const std::unique_ptr<Question>& question : questions_) {
        if (question->answered() && !question->allRight()) {
            printQuestion(*question);
            ++count;
        }
    }
    if (count == 0) {
        std::cout << "\n没有错题，全部答对！\n";
    } else {
        std::cout << "\n共 " << count << " 道错题。\n";
    }
}

void QuizBank::showSummary() const {  // [功能6] 查看成绩汇总
    if (questions_.empty()) {
        std::cout << "当前没有题目，先开始一次练习吧。\n";
        return;
    }

    const int total = static_cast<int>(questions_.size());
    int answered = 0;
    int fullRight = 0;
    int rightParts = 0;
    int totalScore = 0;
    for (const std::unique_ptr<Question>& question : questions_) {
        if (question->answered()) {
            ++answered;
        }
        if (question->allRight()) {
            ++fullRight;
        }
        if (question->areaRight()) {
            ++rightParts;
        }
        if (question->perimeterRight()) {
            ++rightParts;
        }
        totalScore += question->score();
    }

    title("成绩汇总");
    std::cout << "题目总数：" << total << " 题\n";
    std::cout << "已作答：" << answered << " 题\n";
    std::cout << "全部答对：" << fullRight << " 题\n";
    std::cout << "答对的小题：" << rightParts << " / " << total * 2 << "\n";
    std::cout << "总得分：" << totalScore << " / " << total * 100 << "\n";
    std::cout << "平均每题：" << fmt(static_cast<double>(totalScore) / total)
              << " 分\n";
    std::cout << "正确率：" << fmt(100.0 * rightParts / (total * 2))
              << "%\n";
}

void QuizBank::review() const {  // [功能7] 回看题目（上一题/下一题）
    if (questions_.empty()) {
        std::cout << "当前没有题目。\n";
        return;
    }

    std::size_t index = 0;
    while (true) {
        title("题目回看");
        std::cout << "当前第 " << (index + 1) << " / " << questions_.size()
                  << " 题\n";
        printQuestion(*questions_[index]);
        std::cout << "\n[p] 上一题   [n] 下一题   [q] 返回\n";
        std::string command = readLine("请选择：");
        std::transform(command.begin(), command.end(), command.begin(),
                       [](unsigned char ch) {
                           return static_cast<char>(std::tolower(ch));
                       });
        if (command == "q") {
            return;
        }
        if (command == "p") {
            if (index == 0) {
                std::cout << "已经是第一题了。\n";
            } else {
                --index;
            }
        } else if (command == "n") {
            if (index + 1 >= questions_.size()) {
                std::cout << "已经是最后一题了。\n";
            } else {
                ++index;
            }
        } else {
            std::cout << "请输入 p、n 或 q。\n";
        }
    }
}

// 【实验二】参数是 Question*，这里只使用题目，不拥有题目。
void QuizBank::runQuestions(const std::vector<Question*>& targets) {  // [核心答题]
    for (Question* question : targets) {
        std::cout << "\n------------------------------------------------------------\n";
        std::cout << "第 " << question->number() << " 题【"
                  << question->shape().type() << "】\n";
        std::cout << "已知条件：" << question->shape().known() << '\n';
        std::cout << "公式提示：" << question->shape().hint() << '\n';
        std::cout << "------------------------------------------------------------\n";

        const double area = readDouble("请输入面积：");
        const double perimeter = readDouble("请输入周长：");
        question->submit(area, perimeter);
        dataChanged_ = true;

        if (question->allRight()) {
            std::cout << "回答正确！本题得 100 分。\n";
        } else {
            std::cout << "面积"
                      << (question->areaRight() ? "正确" : "错误")
                      << "，正确答案是 " << fmt(question->correctArea())
                      << "。\n";
            std::cout << "周长"
                      << (question->perimeterRight() ? "正确" : "错误")
                      << "，正确答案是 "
                      << fmt(question->correctPerimeter()) << "。\n";
            std::cout << "本题得分：" << question->score() << " / 100。\n";
        }
    }
    showSummary();
}

void QuizBank::saveRecord() {  // [功能8] 保存记录到文件
    saveToFile(recordFile_);
}

void QuizBank::loadRecord() {  // [功能9] 从文件读取记录
    if (!questions_.empty() &&
        !askYesNo("读取文件会覆盖当前题目，继续吗？")) {
        return;
    }
    if (!std::filesystem::exists(recordFile_)) {
        std::cout << "读取失败：没有找到 " << recordFile_ << "。\n";
        return;
    }
    loadFromFile(recordFile_);
}

void QuizBank::clearAll() {  // [功能10] 清空题目和成绩
    if (questions_.empty()) {
        std::cout << "当前没有题目。\n";
        return;
    }
    if (!askYesNo("确定清空全部题目和成绩吗？")) {
        return;
    }
    questions_.clear();
    dataChanged_ = true;
    std::cout << "已清空。\n";
}

void QuizBank::redoWrong() {  // [功能11] 重做错题
    std::vector<Question*> wrong;
    for (const std::unique_ptr<Question>& question : questions_) {
        if (question->answered() && !question->allRight()) {
            wrong.push_back(question.get());
        }
    }
    if (wrong.empty()) {
        std::cout << "当前没有错题。\n";
        return;
    }
    for (Question* question : wrong) {
        question->reset();
    }
    dataChanged_ = true;
    runQuestions(wrong);
}

void QuizBank::redoAll() {  // [功能12] 再做全部题目
    if (questions_.empty()) {
        std::cout << "当前没有题目。\n";
        return;
    }
    if (!askYesNo("确定重做全部题目吗？原来的答案会被清空。")) {
        return;
    }
    std::vector<Question*> all;
    for (const std::unique_ptr<Question>& question : questions_) {
        question->reset();
        all.push_back(question.get());
    }
    dataChanged_ = true;
    runQuestions(all);
}

void QuizBank::renumber() {
    for (std::size_t i = 0; i < questions_.size(); ++i) {
        questions_[i]->setNumber(static_cast<int>(i + 1));
    }
}

// 【实验六】用 ofstream 保存；每行格式为：
// 题号|图形编码|用户面积|用户周长|是否作答。
bool QuizBank::saveToFile(const std::string& file) {
    std::ofstream output(file, std::ios::trunc);  // [ofstream 写文件]
    if (!output) {
        std::cout << "保存失败：无法写入 " << file << "。\n";
        return false;
    }

    output << "GeoQuizRecord 1\n";
    output << questions_.size() << '\n';
    output << std::setprecision(10);
    for (const std::unique_ptr<Question>& question : questions_) {
        output << question->number() << '|' << question->shape().encode()
               << '|' << question->userArea() << '|'
               << question->userPerimeter() << '|'
               << (question->answered() ? 1 : 0) << '\n';
    }
    if (!output) {
        std::cout << "保存失败：写入文件时发生错误。\n";
        return false;
    }
    dataChanged_ = false;
    std::cout << "已保存 " << questions_.size() << " 道题到 " << file
              << "。\n";
    return true;
}

// 【实验六】用 ifstream 读取。图形编码本身含 '|'，所以把最后三个字段
// 当作面积、周长、是否作答，前面字段拼回图形编码。
bool QuizBank::loadFromFile(const std::string& file) {
    std::ifstream input(file);  // [ifstream 读文件]
    if (!input) {
        return false;
    }

    std::string header;
    std::getline(input, header);
    if (trim(header) != "GeoQuizRecord 1") {
        std::cout << "读取失败：记录文件格式不正确。\n";
        return false;
    }

    int count = 0;
    if (!(input >> count) || count < 0 || count > 1000) {
        std::cout << "读取失败：题目数量不正确。\n";
        return false;
    }
    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::vector<std::unique_ptr<Question>> loaded;
    for (int i = 0; i < count; ++i) {
        std::string line;
        if (!std::getline(input, line)) {
            std::cout << "读取失败：题目数据不完整。\n";
            return false;
        }
        line = trim(line);
        if (line.empty()) {
            std::cout << "读取失败：题目数据为空。\n";
            return false;
        }
        const std::vector<std::string> fields = split(line, '|');
        if (fields.size() < 6) {
            std::cout << "读取失败：题目数据格式不正确。\n";
            return false;
        }
        try {
            const int number = std::stoi(fields[0]);
            const std::size_t answerStart = fields.size() - 3;
            std::string shapeText;
            for (std::size_t j = 1; j < answerStart; ++j) {
                if (!shapeText.empty()) {
                    shapeText.push_back('|');
                }
                shapeText += fields[j];
            }
            const double area = std::stod(fields[answerStart]);
            const double perimeter = std::stod(fields[answerStart + 1]);
            const bool answered = std::stoi(fields[answerStart + 2]) != 0;

            auto question = std::make_unique<Question>(
                number, decodeShape(shapeText));  // [智能指针] + [工厂]
            question->restore(area, perimeter, answered);
            loaded.push_back(std::move(question));
        } catch (const std::exception&) {
            std::cout << "读取失败：题目数据无法解析。\n";
            return false;
        }
    }

    questions_ = std::move(loaded);
    renumber();
    dataChanged_ = false;
    std::cout << "已读取 " << questions_.size() << " 道题。\n";
    return true;
}

int QuizBank::randomInt(int low, int high) {
    std::uniform_int_distribution<int> distribution(low, high);
    return distribution(rng_);
}

// 【实验三/四】工厂式创建：switch 创建不同派生类，统一返回 unique_ptr<Shape>。
// 三角形和梯形用勾股数，保证数据整齐。
std::unique_ptr<Shape> QuizBank::createShape(int kind) {  // [随机出题]
    switch (kind) {
        case 0:
            return std::make_unique<Square>(randomInt(2, 20));

        case 1: {
            const int length = randomInt(2, 20);
            int width = randomInt(2, 20);
            while (width == length) {
                width = randomInt(2, 20);
            }
            return std::make_unique<Rectangle>(length, width);
        }

        case 2:
            return std::make_unique<Circle>(randomInt(1, 10));

        case 3: {
            // 整数勾股数：保证是直角三角形，面积、周长都是整数。
            static const int triples[][3] = {
                {3, 4, 5},   {5, 12, 13}, {6, 8, 10},   {8, 15, 17},
                {9, 12, 15}, {7, 24, 25}, {12, 16, 20}, {10, 24, 26}};
            const int index =
                randomInt(0, static_cast<int>(std::size(triples)) - 1);
            int scale = randomInt(1, 2);
            if (triples[index][2] * scale > 40) {
                scale = 1;
            }
            double a = static_cast<double>(triples[index][0] * scale);
            double b = static_cast<double>(triples[index][1] * scale);
            const double c = static_cast<double>(triples[index][2] * scale);
            if (randomInt(0, 1) == 1) {
                std::swap(a, b);
            }
            return std::make_unique<Triangle>(a, b, c);
        }

        case 4: {
            // 等腰梯形：腰、高、半底差构成勾股数。
            static const int triples[][3] = {
                {3, 4, 5}, {6, 8, 10}, {5, 12, 13}, {8, 15, 17}, {9, 12, 15}};
            for (int attempt = 0; attempt < 50; ++attempt) {
                const int index =
                    randomInt(0, static_cast<int>(std::size(triples)) - 1);
                const int halfDifference = triples[index][0];
                const int height = triples[index][1];
                const int leg = triples[index][2];
                const int top = randomInt(2, 10);
                const int bottom = top + 2 * halfDifference;
                if (bottom <= 40) {
                    return std::make_unique<Trapezoid>(
                        top, bottom, height, leg);
                }
            }
            return std::make_unique<Trapezoid>(4, 10, 4, 5);
        }

        case 5: {
            const int semiMajor = randomInt(3, 12);
            const int semiMinor = randomInt(2, semiMajor - 1);
            return std::make_unique<Ellipse>(semiMajor, semiMinor);
        }

        default:
            throw std::out_of_range("未知图形类型");
    }
}
