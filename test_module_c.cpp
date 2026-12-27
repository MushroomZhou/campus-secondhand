// 模块 C · M2 自测程序
// 任务范围：五项查询（编号 / 名称 / 类别 / 状态 / 价格区间）+ 按价格升序排序 + 样例数据测试
// 编译（Linux/MinGW 通用）：
//   g++ -std=c++17 -Wall -Wextra -I../include ../src/query.cpp ../src/sort.cpp test_module_c.cpp -o test_module_c
// 运行：./test_module_c          （期望退出码 0，且末行输出 ALL TESTS PASSED）
//
// 依赖说明：只用 iostream / iomanip / fstream / string / cstdlib。
// 无 vector、无 list、无 map、无 algorithm、无 std::sort：链表由本文件自己尾插构建，
// 排序直接调用 sort.cpp 的结点重连实现，查询直接调用 query.cpp 的遍历打印实现。

#include "query.h"      // 五项查询接口
#include "sort.h"       // 排序接口（本轮先交付按价格升序）

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

int g_pass = 0;
int g_fail = 0;

// 断言：结果收集进计数器，末尾一次性汇总，不用 assert 中断，便于一次看全部失败项
void check(bool ok, const std::string& what)
{
    if (ok) { ++g_pass; std::cout << "[PASS] " << what << std::endl; }
    else    { ++g_fail; std::cout << "[FAIL] " << what << std::endl; }
}

// 去掉行尾的 \r：Windows 换行读入后残留，会让最后一个字段（date）比较失败
void trimTail(std::string& s)
{
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == '\n'))
    {
        s.erase(s.size() - 1);
    }
}

// 手工切分一行：8 个字段、英文逗号分隔。字段数不足、编号非正、价格非正、
// 状态越界、名称为空都判为脏数据，由调用方计入跳过条数。
bool parseLine(const std::string& line, Item& item)
{
    std::string f[8];
    size_t pos = 0;
    for (int i = 0; i < 8; ++i)
    {
        if (i < 7)
        {
            size_t comma = line.find(',', pos);
            if (comma == std::string::npos) return false;
            f[i] = line.substr(pos, comma - pos);
            pos = comma + 1;
        }
        else
        {
            f[i] = line.substr(pos);
        }
    }
    trimTail(f[7]);
    if (f[1].empty() || f[7].empty()) return false;
    item.id       = std::atoi(f[0].c_str());
    item.name     = f[1];
    item.category = f[2];
    item.price    = std::atof(f[3].c_str());
    item.seller   = f[4];
    item.condition= f[5];
    item.status   = std::atoi(f[6].c_str());
    item.date     = f[7];
    if (item.id <= 0)        return false;
    if (item.price <= 0.0)   return false;
    if (item.status < 0 || item.status > 2) return false;
    item.next = nullptr;
    return true;
}

// 尾插建链：自己写的链表构建，不依赖 A 尚未冻结的 list.cpp
Node* loadItems(const char* path, int& loaded, int& skipped)
{
    loaded = 0;
    skipped = 0;
    std::ifstream fin(path);
    if (!fin.is_open())
    {
        std::cout << "文件打开失败：" << path << std::endl;
        return nullptr;
    }
    Node* head = nullptr;
    Node* tail = nullptr;
    std::string line;
    while (std::getline(fin, line))
    {
        trimTail(line);
        if (line.empty()) { ++skipped; continue; }
        Item data;
        if (!parseLine(line, data)) { ++skipped; continue; }
        Node* node = new Node(data);
        node->next = nullptr;
        if (head == nullptr) head = node;
        else                 tail->next = node;
        tail = node;
        ++loaded;
    }
    return head;
}

int countNodes(Node* head)
{
    int n = 0;
    for (Node* p = head; p != nullptr; p = p->next) ++n;
    return n;
}

// 打印排序后的 id(price) 序列，用于人工核对与报告截图
void printOrder(Node* head)
{
    std::cout << std::fixed << std::setprecision(2);
    for (Node* p = head; p != nullptr; p = p->next)
    {
        std::cout << p->id << "(" << p->price << ") ";
    }
    std::cout << std::endl;
}

bool isPriceAscending(Node* head)
{
    for (Node* p = head; p != nullptr && p->next != nullptr; p = p->next)
    {
        if (p->price > p->next->price) return false;
    }
    return true;
}

// 稳定性判据：样例数据 id 原本递增，稳定排序后同价项的 id 必须仍递增
bool stableOnEqualPrice(Node* head)
{
    for (Node* p = head; p != nullptr && p->next != nullptr; p = p->next)
    {
        if (p->price == p->next->price && p->id > p->next->id) return false;
    }
    return true;
}

void freeList(Node* head)
{
    while (head != nullptr) { Node* d = head; head = head->next; delete d; }
}

} // namespace

int main()
{
    std::cout << "==== 模块 C M2 自测：数据文件 data/items.txt ====" << std::endl;

    int loaded = 0, skipped = 0;
    Node* head = loadItems("data/items.txt", loaded, skipped);
    check(loaded == 20 && skipped == 0, "加载样例数据 20 条、跳过 0 条（实际 "
          + std::to_string(loaded) + " / " + std::to_string(skipped) + "）");

    std::cout << "\n---- 1 按编号查询 ----" << std::endl;
    check(queryById(head, 1001) == 1, "查 1001 命中 1 条");
    check(queryById(head, 9999) == 0, "查 9999 命中 0 条并输出未找到提示");
    check(queryById(head, -5) == 0,   "查非法编号 -5 直接拒绝");

    std::cout << "\n---- 2 按名称查询（部分匹配，关键词：数学）----" << std::endl;
    check(queryByName(head, "数学") == 2, "查\"数学\"命中 2 条（1001、1019）");
    check(queryByName(head, "钢琴") == 0, "查\"钢琴\"命中 0 条并输出未找到提示");
    check(queryByName(head, "") == 0,     "空关键词直接拒绝");

    std::cout << "\n---- 3 按类别查询 ----" << std::endl;
    check(queryByCategory(head, "数码") == 5, "查\"数码\"命中 5 条");
    check(queryByCategory(head, "其他") == 0, "查\"其他\"命中 0 条并输出未找到提示");

    std::cout << "\n---- 4 按状态查询（课程明确要求）----" << std::endl;
    check(queryByStatus(head, ON_SALE)  == 15, "状态 0 在售命中 15 条");
    check(queryByStatus(head, RESERVED) == 3,  "状态 1 已预订命中 3 条（1003、1009、1016）");
    check(queryByStatus(head, SOLD)     == 2,  "状态 2 已售出命中 2 条");
    check(queryByStatus(head, 9) == 0,         "状态 9 越界，提示非法并返回 0");

    std::cout << "\n---- 5 按价格区间查询（课程明确要求，闭区间）----" << std::endl;
    check(queryByPriceRange(head, 20.0, 50.0) == 10, "20-50 元命中 10 条（含边界 20 与 50）");
    check(queryByPriceRange(head, 0.0, 100000.0) == 20, "全区间命中 20 条");
    check(queryByPriceRange(head, 50.0, 20.0) == 0, "下限大于上限判为非法参数，不遍历链表");

    std::cout << "\n---- 6 按价格升序排序（结点重连）----" << std::endl;
    int before = countNodes(head);
    head = sortByPrice(head, true);                 // 返回值必须回写 head
    int after = countNodes(head);
    printOrder(head);
    check(before == 20 && after == 20, "排序前后结点数都是 20，未丢结点、未成环");
    check(isPriceAscending(head), "排序后价格非降序");
    check(stableOnEqualPrice(head), "同价项保持原有先后顺序（稳定排序）");
    check(head->id == 1019 && head->price == 10.0, "升序首条为 1019 / 10.00");
    Node* last = head; while (last->next != nullptr) last = last->next;
    check(last->id == 1004 && last->price == 150.0, "升序末条为 1004 / 150.00");
    check(queryById(head, 1001) == 1, "排序后链表仍可正常查询，指针未损坏");

    std::cout << "\n---- 7 边界：空表与单结点 ----" << std::endl;
    check(queryAll(nullptr) == 0,        "空表显示全部返回 0 并提示未找到");
    check(queryByStatus(nullptr, 0) == 0, "空表按状态查询返回 0");
    check(sortByPrice(nullptr, true) == nullptr, "排序空表返回空表，不崩溃");
    Node one;
    one.id = 1; one.name = "x"; one.category = "其他"; one.price = 1.0;
    one.seller = "s"; one.condition = "全新"; one.status = 0; one.date = "2026-01-01";
    one.next = nullptr;
    check(sortByPrice(&one, true) == &one, "排序单结点原地返回，不崩溃");
    one.next = nullptr;
    check(countNodes(&one) == 1, "单结点排序后仍为 1 个结点");

    freeList(head);
    std::cout << "\n结果：通过 " << g_pass << " 项，失败 " << g_fail << " 项。" << std::endl;
    if (g_fail == 0) std::cout << "ALL TESTS PASSED" << std::endl;
    return g_fail == 0 ? 0 : 1;
}
