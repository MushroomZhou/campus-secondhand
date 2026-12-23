// ============================================================
// fileio.cpp —— 数据文件读写实现（B 负责）
//
// 设计原则：能读的读进来，读不了的报出来，绝不让坏数据污染内存。
//           写文件用"临时文件 + 改名替换"，避免写一半失败把原数据毁掉。
// ============================================================

#include "fileio.h"
#include "list.h"

#include <cstdio>
#include <cmath>
#include <string>
#include <fstream>
#include <iostream>
#include <iomanip>

// ------------------------------------------------------------
// 小工具：去首尾空白
// 必须处理 '\r'，因为 Windows 文本文件的换行是 "\r\n"，
// getline 只吃掉 '\n'，残留的 '\r' 会粘在最后一个字段末尾，
// 让 std::stod / std::stoi 解析出错误结果。
// ------------------------------------------------------------
static std::string trim(const std::string& s)
{
    const char* ws = " \t\r\n";
    std::string::size_type b = s.find_first_not_of(ws);
    if (b == std::string::npos) return std::string();
    std::string::size_type e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

// ------------------------------------------------------------
// 小工具：去掉 UTF-8 BOM（EF BB BF 三个字节）
// 只有首行需要处理。带 BOM 的文件用记事本另存时很常见，
// 不去掉的话第一个字段（id）会变成 "\xEF\xBB\xBF1001"，
// std::stoi 直接抛异常，整行被误判为脏数据。
// ------------------------------------------------------------
static void stripBom(std::string& s)
{
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF)
    {
        s.erase(0, 3);
    }
}

// ------------------------------------------------------------
// 小工具：按英文逗号切成 8 段
// got 返回实际切出的段数，便于在错误信息里告诉用户"实际几段"。
// 超过 8 段立即失败，不再继续拼接（说明名称里混入了逗号）。
// ------------------------------------------------------------
static bool splitFields(const std::string& line, std::string out[8], int& got)
{
    int n = 0;
    std::string::size_type start = 0;
    while (true)
    {
        std::string::size_type pos = line.find(',', start);
        std::string seg = (pos == std::string::npos)
                        ? line.substr(start)
                        : line.substr(start, pos - start);
        if (n >= 8)
        {
            got = n + 1;      // 至少 9 段
            return false;
        }
        out[n++] = seg;
        if (pos == std::string::npos) break;
        start = pos + 1;
    }
    got = n;
    return n == 8;
}

// ------------------------------------------------------------
// 小工具：严格解析整数
// 必须检查 used == s.size()，否则 "123abc" 会被 stoi 解析成 123，
// 把一条错误数据当成合法数据收进来。
// ------------------------------------------------------------
static bool parseInt(const std::string& s, int& v)
{
    if (s.empty()) return false;
    std::string::size_type used = 0;
    try { v = std::stoi(s, &used); }
    catch (...) { return false; }
    return used == s.size();
}

// ------------------------------------------------------------
// 小工具：严格解析浮点数
// isfinite 用来挡掉 "inf" / "nan" 这类能被 stod 接受的输入。
// ------------------------------------------------------------
static bool parseDouble(const std::string& s, double& v)
{
    if (s.empty()) return false;
    std::string::size_type used = 0;
    try { v = std::stod(s, &used); }
    catch (...) { return false; }
    if (used != s.size()) return false;
    if (!std::isfinite(v)) return false;
    return true;
}

// ------------------------------------------------------------
// 小工具：类别是否在固定枚举内
// ------------------------------------------------------------
static bool isKnownCategory(const std::string& c)
{
    for (int i = 0; i < CATEGORY_COUNT; ++i)
    {
        if (c == CATEGORIES[i]) return true;
    }
    return false;
}

// ============================================================
// 加载
// ============================================================
Node* loadItemsFromFile(const std::string& path, LoadStats& stats)
{
    stats = LoadStats();

    std::ifstream in(path.c_str());
    if (!in.is_open())
    {
        stats.opened = false;
        stats.errorMsg = "文件不存在或没有读取权限";
        std::cout << "文件打开失败：" << path
                  << "（" << stats.errorMsg << "），当前数据未改变。" << std::endl;
        return nullptr;
    }
    stats.opened = true;

    Node* head = nullptr;
    std::string raw;
    int lineNo = 0;
    bool firstLine = true;

    while (std::getline(in, raw))
    {
        ++lineNo;

        // 只对第一行做 BOM 清理
        if (firstLine)
        {
            firstLine = false;
            stripBom(raw);
        }

        std::string line = trim(raw);
        if (line.empty()) continue;     // 空行跳过，不计入 total 与 skipped

        ++stats.total;

        std::string f[8];
        int got = 0;
        if (!splitFields(line, f, got))
        {
            std::cout << "第 " << lineNo << " 行跳过：字段个数为 " << got
                      << "，应为 8 个" << std::endl;
            ++stats.skipped;
            continue;
        }

        Item it;
        it.next = nullptr;

        // 1) 编号
        std::string sId = trim(f[0]);
        if (!parseInt(sId, it.id) || it.id <= 0)
        {
            std::cout << "第 " << lineNo << " 行跳过：编号 \"" << sId
                      << "\" 不是正整数" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 2) 名称（不允许为空）
        it.name = trim(f[1]);
        if (it.name.empty())
        {
            std::cout << "第 " << lineNo << " 行跳过：名称为空" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 3) 类别（不在枚举内不算致命错误，归到"其他"并提示）
        it.category = trim(f[2]);
        if (!isKnownCategory(it.category))
        {
            std::cout << "第 " << lineNo << " 行提示：类别 \"" << it.category
                      << "\" 不在固定类别内，已归为\"其他\"" << std::endl;
            it.category = "其他";
        }

        // 4) 价格（非负，且必须是纯数字）
        std::string sPrice = trim(f[3]);
        if (!parseDouble(sPrice, it.price) || it.price < 0.0)
        {
            std::cout << "第 " << lineNo << " 行跳过：价格 \"" << sPrice
                      << "\" 不是非负数字" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 5) 卖家
        it.seller = trim(f[4]);
        if (it.seller.empty())
        {
            std::cout << "第 " << lineNo << " 行跳过：卖家为空" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 6) 成色（不在枚举内原样保留，不影响统计）
        it.condition = trim(f[5]);
        if (it.condition.empty())
        {
            std::cout << "第 " << lineNo << " 行跳过：成色为空" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 7) 状态（只能是 0 / 1 / 2）
        std::string sStatus = trim(f[6]);
        if (!parseInt(sStatus, it.status) ||
            it.status < 0 || it.status >= STATUS_COUNT)
        {
            std::cout << "第 " << lineNo << " 行跳过：状态 \"" << sStatus
                      << "\" 不是 0/1/2" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 8) 日期（只去空白，不强制校验格式，避免误伤）
        it.date = trim(f[7]);
        if (it.date.empty())
        {
            std::cout << "第 " << lineNo << " 行跳过：日期为空" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 9) 编号唯一性：与已载入的记录比对
        //    链表为空时不必查，直接插入
        if (!isEmpty(head) && findById(head, it.id) != nullptr)
        {
            std::cout << "第 " << lineNo << " 行跳过：编号 " << it.id
                      << " 与前面的记录重复" << std::endl;
            ++stats.skipped;
            continue;
        }

        // 10) 通过全部检查，尾插入链表
        head = appendNode(head, it);
        ++stats.loaded;
    }

    in.close();

    std::cout << "加载成功：共读取 " << stats.loaded
              << " 条，跳过 " << stats.skipped << " 条。" << std::endl;

    return head;
}

// ============================================================
// 保存
// ============================================================
bool saveItemsToFile(Node* head, const std::string& path, int& saved,
                     std::string* errorMsg)
{
    saved = 0;

    std::string tmpPath = path + ".tmp";
    std::string bakPath = path + ".bak";

    // 第一步：写临时文件
    {
        std::ofstream out(tmpPath.c_str(), std::ios::out | std::ios::trunc);
        if (!out.is_open())
        {
            if (errorMsg) *errorMsg = "无法创建临时文件（路径不存在或没有写入权限）";
            std::cout << "保存失败：" << path << "（" << (errorMsg ? *errorMsg : "未知原因")
                      << "），内存中的数据仍在。" << std::endl;
            return false;
        }

        int n = 0;
        for (Node* p = head; p != nullptr; p = p->next)
        {
            out << p->id << ','
                << p->name << ','
                << p->category << ','
                << std::fixed << std::setprecision(2) << p->price << ','
                << p->seller << ','
                << p->condition << ','
                << p->status << ','
                << p->date << '\n';
            ++n;
        }

        out.flush();
        bool bad = !out.good();
        out.close();

        if (bad)
        {
            std::remove(tmpPath.c_str());
            if (errorMsg) *errorMsg = "写入过程中出错（磁盘空间不足或介质被拔出）";
            std::cout << "保存失败：" << path << "（" << (errorMsg ? *errorMsg : "未知原因")
                      << "），内存中的数据仍在。" << std::endl;
            return false;
        }
        saved = n;
    }

    // 第二步：把原文件改名备份，再让临时文件顶上
    bool hadOld = false;
    {
        std::ifstream test(path.c_str());
        hadOld = test.good();
    }

    if (hadOld)
    {
        std::remove(bakPath.c_str());
        if (std::rename(path.c_str(), bakPath.c_str()) != 0)
        {
            std::remove(tmpPath.c_str());
            if (errorMsg) *errorMsg = "原文件正被其他程序占用，无法替换";
            std::cout << "保存失败：" << path << "（" << (errorMsg ? *errorMsg : "未知原因")
                      << "），内存中的数据仍在。" << std::endl;
            return false;
        }
    }

    if (std::rename(tmpPath.c_str(), path.c_str()) != 0)
    {
        // 回滚：把备份改回去
        if (hadOld) std::rename(bakPath.c_str(), path.c_str());
        std::remove(tmpPath.c_str());
        if (errorMsg) *errorMsg = "替换目标文件失败";
        std::cout << "保存失败：" << path << "（" << (errorMsg ? *errorMsg : "未知原因")
                  << "），内存中的数据仍在。" << std::endl;
        return false;
    }

    if (hadOld) std::remove(bakPath.c_str());

    std::cout << "保存成功：共写入 " << saved << " 条到 " << path << "。" << std::endl;
    return true;
}