#include "input.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <iostream>
#include <sstream>

static std::string trim(const std::string& s)
{
    std::size_t begin = 0;
    while (begin < s.size() &&
           std::isspace(static_cast<unsigned char>(s[begin]))) {
        ++begin;
    }

    std::size_t end = s.size();
    while (end > begin &&
           std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }

    return s.substr(begin, end - begin);
}

static bool parseIntStrict(const std::string& s, int& out)
{
    if (s.empty()) {
        return false;
    }

    std::istringstream iss(s);
    long long v = 0;

    if (!(iss >> v)) {
        return false;
    }

    char extra = '\0';
    if (iss >> extra) {
        return false;
    }

    if (v < INT_MIN || v > INT_MAX) {
        return false;
    }

    out = static_cast<int>(v);
    return true;
}

static bool parseDecimalStrict(const std::string& s, double& out)
{
    if (s.empty()) {
        return false;
    }

    bool hasDot = false;
    int digitCount = 0;

    for (char ch : s) {
        unsigned char uc = static_cast<unsigned char>(ch);

        if (std::isdigit(uc)) {
            ++digitCount;
        } else if (ch == '.' && !hasDot) {
            hasDot = true;
        } else {
            // 拒绝负号、正号、e/E、nan、inf、空格等
            return false;
        }
    }

    if (digitCount == 0) {
        return false;
    }

    std::istringstream iss(s);
    double v = 0.0;

    if (!(iss >> v)) {
        return false;
    }

    char extra = '\0';
    if (iss >> extra) {
        return false;
    }

    if (!std::isfinite(v)) {
        return false;
    }

    out = v;
    return true;
}

int readInt(const std::string& prompt, int minVal, int maxVal)
{
    std::string line;
    int value = 0;

    while (true) {
        std::cout << prompt << " [" << minVal << "-" << maxVal << "]: ";

        if (!std::getline(std::cin, line)) {
            std::cout << "\n输入结束，返回最小值 " << minVal << "。\n";
            return minVal;
        }

        line = trim(line);

        if (!parseIntStrict(line, value)) {
            std::cout << "输入无效：请输入整数。\n";
            continue;
        }

        if (value < minVal || value > maxVal) {
            std::cout << "输入无效：范围应为 "
                      << minVal << "-" << maxVal << "。\n";
            continue;
        }

        return value;
    }
}

double readPrice(const std::string& prompt)
{
    std::string line;
    double value = 0.0;

    while (true) {
        std::cout << prompt << "（>0，<=99999.99）: ";

        if (!std::getline(std::cin, line)) {
            std::cout << "\n输入结束，返回 0.0。\n";
            return 0.0;
        }

        line = trim(line);

        if (!parseDecimalStrict(line, value)) {
            std::cout << "输入无效：请输入正数价格，不要输入字母或负号。\n";
            continue;
        }

        double rounded = std::round(value * 100.0) / 100.0;

        if (rounded <= 0.0 || rounded > 99999.99) {
            std::cout << "输入无效：价格必须大于 0 且不超过 99999.99。\n";
            continue;
        }

        return rounded;
    }
}

std::string readNonEmpty(const std::string& prompt,
                         std::size_t maxLen,
                         bool forbidComma)
{
    std::string line;

    while (true) {
        std::cout << prompt << ": ";

        if (!std::getline(std::cin, line)) {
            std::cout << "\n输入结束。\n";
            return "";
        }

        line = trim(line);

        if (line.empty()) {
            std::cout << "输入无效：内容不能为空。\n";
            continue;
        }

        if (line.size() > maxLen) {
            std::cout << "输入无效：长度不能超过 "
                      << maxLen << " 字节。\n";
            continue;
        }

        if (forbidComma && line.find(',') != std::string::npos) {
            std::cout << "输入无效：不能包含英文逗号，因为逗号是文件字段分隔符。\n";
            continue;
        }

        return line;
    }
}

bool confirm(const std::string& prompt)
{
    while (true) {
        std::cout << prompt << " (y/n): ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        line = trim(line);

        std::string low = line;
        std::transform(low.begin(), low.end(), low.begin(),
                       [](unsigned char c) {
                           return static_cast<char>(std::tolower(c));
                       });

        if (low == "y" || low == "yes" || line == "是") {
            return true;
        }

        if (low == "n" || low == "no" || line == "否") {
            return false;
        }

        std::cout << "输入无效：请输入 y/yes/是 或 n/no/否。\n";
    }
}

std::string readCategory(const std::string& prompt)
{
    while (true) {
        std::string s = readNonEmpty(
            prompt + "（教材/数码/生活/运动/其他）", 50, true
        );

        if (std::cin.eof()) {
            return "";
        }

        for (const char* c : CATEGORIES) {
            if (s == c) {
                return s;
            }
        }

        std::cout << "输入无效：类别只能是教材/数码/生活/运动/其他。\n";
    }
}

std::string readCondition(const std::string& prompt)
{
    while (true) {
        std::string s = readNonEmpty(
            prompt + "（全新/九成新/八成新/七成新及以下）", 50, true
        );

        if (std::cin.eof()) {
            return "";
        }

        for (const char* c : CONDITIONS) {
            if (s == c) {
                return s;
            }
        }

        std::cout << "输入无效：成色只能是全新/九成新/八成新/七成新及以下。\n";
    }
}

int readStatus(const std::string& prompt)
{
    return readInt(prompt + "（0在售/1已预订/2已售出）", 0, 2);
}

static bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static bool isValidDate(const std::string& s)
{
    if (s.size() != 10) {
        return false;
    }

    if (s[4] != '-' || s[7] != '-') {
        return false;
    }

    for (std::size_t i = 0; i < s.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }

    int year = std::stoi(s.substr(0, 4));
    int month = std::stoi(s.substr(5, 2));
    int day = std::stoi(s.substr(8, 2));

    // 可按课程需要调整年份范围
    if (year < 1900 || year > 2100) {
        return false;
    }

    if (month < 1 || month > 12) {
        return false;
    }

    int days[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (isLeapYear(year)) {
        days[1] = 29;
    }

    return day >= 1 && day <= days[month - 1];
}

std::string readDate(const std::string& prompt)
{
    while (true) {
        std::string s = readNonEmpty(prompt + "（YYYY-MM-DD）", 10, false);

        if (std::cin.eof()) {
            return "";
        }

        if (isValidDate(s)) {
            return s;
        }

        std::cout << "输入无效：日期必须是真实存在的 YYYY-MM-DD，例如 2026-03-01。\n";
    }
}
