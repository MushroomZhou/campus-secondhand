// 模块 C · M2 自测程序（tests/test_module_c.cpp）
// 任务范围：五项查询（编号 / 名称 / 类别 / 状态 / 价格区间）+ 按价格升序排序 + 样例数据测试
//
// 编译（在仓库根目录执行；Windows 双击 tests\build_test_C.bat 等价）：
//   g++ -std=c++17 -Wall -Wextra -Iinclude src/query.cpp src/sort.cpp src/stats.cpp tests/test_module_c.cpp -o tests/test_C.exe -static -finput-charset=UTF-8 -fexec-charset=UTF-8
// 运行：在仓库根目录执行 tests\test_C.exe（或 ./tests/test_C）
//       期望退出码 0，且末行输出 ALL TESTS PASSED
// 说明：程序按相对路径读取 data/items.txt，因此必须在仓库根目录运行，不能 cd 到 tests/。
//
// 覆盖范围（共 6 组）：
//   A 查询    —— 编号 / 名称 / 类别 / 状态 / 价格区间，命中与未命中两条路径
//   B 排序    —— 价格升/降序、编号升序、日期早晚，以及每次排序后的结点数核对
//   C 完整性  —— 排序后结点数不变、无环、编号不重复、仍可查询
//   D 统计    —— 状态/类别计数、总价、均价、最高最低价，以及 showStatistics 的实际输出
//   E 预算助手—— 按"在售 + 预算 + 类别"复制临时链表后排序取 TopN，主链表顺序不变（支持 D）
//   F 边界    —— 空表、单结点在排序/统计/核对里的表现
//
// 依赖说明：只用 iostream / iomanip / fstream / sstream / string / cstdlib / cmath。
// 无 vector、无 list、无 map、无 algorithm、无 std::sort：链表由本文件自己尾插构建，
// 排序直接调用 sort.cpp 的结点重连实现，查询直接调用 query.cpp 的遍历打印实现。
// 结构体与状态常量只来自 include/item.h，不再引用已废弃的 node.h。

#include "item.h"       // Item / Node / ON_SALE / RESERVED / SOLD：唯一权威定义
#include "query.h"      // 五项查询接口
#include "sort.h"       // 排序接口 + 排序前后结点数核对 sortAndCheck

#include "stats.h"      // 统计接口（countByStatus / sumPrice / showStatistics）

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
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

// 有上限的计数：超过 limit 立刻返回 -1。排序把 next 接错的最典型后果是成环，
// 成环后普通遍历永远走不到 nullptr，所以核对结点数必须带上限。
int countNodesBounded(const Node* head, int limit)
{
    int n = 0;
    for (const Node* p = head; p != nullptr; p = p->next)
    {
        if (++n > limit) return -1;
    }
    return n;
}

// Floyd 判环：快慢指针相遇说明有环；用于"排序后不能出现环"的检查
bool hasCycle(const Node* head)
{
    const Node* slow = head;
    const Node* fast = head;
    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

Node* lastNode(Node* head)
{
    if (head == nullptr) return nullptr;
    while (head->next != nullptr) head = head->next;
    return head;
}

// 截获一段输出：核对 showStatistics / sortAndCheck 到底打印了什么
template <typename Func>
std::string captureOutput(Func f)
{
    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    f();
    std::cout.rdbuf(old);
    return oss.str();
}

bool contains(const std::string& text, const char* part)
{
    return text.find(part) != std::string::npos;
}

// 按条件复制出临时链表（与 D 的预算助手同一种做法：只复制字段，不动主链表）
template <typename Keep>
Node* copyFiltered(Node* head, Keep keep)
{
    Node* temp = nullptr;
    Node* tail = nullptr;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (!keep(p)) continue;
        Node* node = new Node(*p);
        node->next = nullptr;
        if (temp == nullptr) temp = node;
        else                 tail->next = node;
        tail = node;
    }
    return temp;
}

// 编号严格递增：既表示升序正确，也表示没有重复编号
bool idsStrictlyIncreasing(Node* head)
{
    for (Node* p = head; p != nullptr && p->next != nullptr; p = p->next)
    {
        if (p->id >= p->next->id) return false;
    }
    return true;
}

bool isPriceDescending(Node* head)
{
    for (Node* p = head; p != nullptr && p->next != nullptr; p = p->next)
    {
        if (p->price < p->next->price) return false;
    }
    return true;
}

bool isDateAscending(Node* head)
{
    for (Node* p = head; p != nullptr && p->next != nullptr; p = p->next)
    {
        if (p->date > p->next->date) return false;
    }
    return true;
}

bool isDateDescending(Node* head)
{
    for (Node* p = head; p != nullptr && p->next != nullptr; p = p->next)
    {
        if (p->date < p->next->date) return false;
    }
    return true;
}

// 把编号序列抄到数组里，用于比较"排序前后主链表顺序有没有被改"
int snapshotIds(Node* head, int* buf, int capacity)
{
    int n = 0;
    for (Node* p = head; p != nullptr && n < capacity; p = p->next) buf[n++] = p->id;
    return n;
}

bool sameIdOrder(Node* head, const int* buf, int n)
{
    int i = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (i >= n || p->id != buf[i]) return false;
        ++i;
    }
    return i == n;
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


    std::cout << "\n---- 8 排序其余分支：价格降序 / 编号升序 / 日期早晚 ----" << std::endl;

    head = sortByPrice(head, false);
    check(countNodesBounded(head, 20) == 20 && !hasCycle(head),
          "价格降序：20 个结点、无环");
    check(isPriceDescending(head), "价格降序：非递增");
    check(head->id == 1004 && head->price == 150.0
              && lastNode(head)->id == 1019 && lastNode(head)->price == 10.0,
          "价格降序：首条 1004 / 150.00，末条 1019 / 10.00");

    head = sortById(head);
    check(countNodesBounded(head, 20) == 20 && !hasCycle(head),
          "编号升序：20 个结点、无环");
    check(idsStrictlyIncreasing(head), "编号升序：1001-1020 严格递增且无重复编号");
    check(head->id == 1001 && lastNode(head)->id == 1020, "编号升序：首条 1001，末条 1020");

    head = sortByDate(head, false);
    check(countNodesBounded(head, 20) == 20 && !hasCycle(head),
          "日期从早到晚：20 个结点、无环");
    check(isDateAscending(head), "日期从早到晚：date 字符串非降序");
    check(head->date == "2026-12-06" && lastNode(head)->date == "2026-12-22",
          "日期从早到晚：最早 2026-12-06，最晚 2026-12-22");

    head = sortByDate(head, true);
    check(isDateDescending(head), "日期从新到旧：date 字符串非递增");
    check(head->date == "2026-12-22", "日期从新到旧：首条 2026-12-22");

    std::cout << "\n---- 9 统计：数量 / 总价 / 均价 / 最值 ----" << std::endl;
    check(countByStatus(head, ON_SALE) == 15 && countByStatus(head, RESERVED) == 3
              && countByStatus(head, SOLD) == 2,
          "状态数量 15 / 3 / 2（排序后统计结果不变）");
    check(countByStatus(head, 9) == 0, "非法状态统计返回 0");
    check(countByCategory(head, "教材") == 6 && countByCategory(head, "数码") == 5
              && countByCategory(head, "生活") == 4 && countByCategory(head, "运动") == 5
              && countByCategory(head, "其他") == 0,
          "类别数量 教材6 / 数码5 / 生活4 / 运动5 / 其他0");
    check(std::fabs(sumPrice(head) - 799.30) < 0.005, "全表总价 799.30 元");
    check(std::fabs(sumPrice(head) / countNodes(head) - 39.965) < 0.001,
          "全部物品均价数学值 39.965（显示 39.96 是二进制浮点误差，见 4.2 说明）");
    check(countByStatus(nullptr, ON_SALE) == 0, "空表按状态统计返回 0");
    check(sumPrice(nullptr) == 0.0, "空表总价为 0");
    check(countByCategory(head, "不存在的类别") == 0, "不存在的类别统计返回 0");

    std::string statsOut = captureOutput([&] { showStatistics(head); });
    check(contains(statsOut, "物品总数：20 条"), "统计输出：物品总数 20 条");
    check(contains(statsOut, "全部物品总价：799.30 元"), "统计输出：全部总价 799.30 元");
    check(contains(statsOut, "在售物品总价：621.50 元"), "统计输出：在售总价 621.50 元");
    check(contains(statsOut, "教材：6 条"), "统计输出：教材 6 条");
    check(contains(statsOut, "其他：0 条"), "统计输出：其他 0 条也要打印");
    check(contains(statsOut, "最高价物品编号：1004"), "统计输出：最高价 1004");
    check(contains(statsOut, "最低价物品编号：1019"), "统计输出：最低价 1019");
    check(contains(statsOut, "在售物品均价：41.43 元"), "统计输出：在售均价 41.43 元");

    std::string statsEmpty = captureOutput([] { showStatistics(nullptr); });
    check(contains(statsEmpty, "暂无物品数据"), "统计输出：空表给提示且不崩溃");

    std::cout << "\n---- 10 预算助手排序（C 支持 D：只在临时链表上排）----" << std::endl;
    int mainIds[64];
    int mainCount = snapshotIds(head, mainIds, 64);

    Node* temp = copyFiltered(head, [](const Node* p) {
        return p->status == ON_SALE && p->price <= 100.0 && p->category == "数码";
    });
    check(countNodesBounded(temp, 20) == 4, "预算100/类别数码/仅在售：筛出 4 条（1018/1015/1010/1005）");
    temp = sortByPrice(temp, true);
    check(countNodesBounded(temp, 4) == 4 && !hasCycle(temp), "临时链表排序后仍为 4 个结点、无环");
    check(temp->id == 1018 && temp->next->id == 1015 && temp->next->next->id == 1010,
          "TopN 依次为 1018(15.00) / 1015(20.00) / 1010(35.00)");
    check(sameIdOrder(head, mainIds, mainCount), "排序临时链表后主链表顺序未改变");
    freeList(temp);

    Node* noMatch = copyFiltered(head, [](const Node* p) {
        return p->status == ON_SALE && p->price <= 5.0;
    });
    check(noMatch == nullptr, "预算过低时临时链表为空，界面据此输出未找到");

    std::cout << "\n---- 11 排序前后结点数核对（sortAndCheck）----" << std::endl;
    std::string checkOut = captureOutput([&] {
        head = sortAndCheck(head, [](Node* h) { return sortByPrice(h, true); },
                            "价格从低到高");
    });
    check(contains(checkOut, "排序前 20 个结点，排序后 20 个结点，一致"),
          "核对行：排序前后各 20 个结点，一致");
    check(isPriceAscending(head), "核对的同时确实完成了排序");

    Node* emptyResult = head;                       // 先占位，下面由核对函数改写
    std::string emptyCheck = captureOutput([&] {
        emptyResult = sortAndCheck(nullptr, [](Node* h) { return sortById(h); },
                                   "编号从小到大");
    });
    check(emptyResult == nullptr, "空表核对：返回空表且不崩溃");
    check(contains(emptyCheck, "排序前 0 个结点，排序后 0 个结点，一致"),
          "空表核对行：0 -> 0，一致");

    std::cout << "\n---- 12 边界：单结点/空表的统计与排序 ----" << std::endl;
    Node single;
    single.id = 1; single.name = "x"; single.category = "其他"; single.price = 1.0;
    single.seller = "s"; single.condition = "全新"; single.status = ON_SALE;
    single.date = "2026-01-01"; single.next = nullptr;
    check(countByStatus(&single, ON_SALE) == 1, "单结点统计：在售 1 条");
    check(std::fabs(sumPrice(&single) - 1.0) < 0.005, "单结点统计：总价 1.00");
    check(countByCategory(nullptr, "教材") == 0, "空表按类别统计返回 0");
    single.next = nullptr;

    freeList(head);
    std::cout << "\n结果：通过 " << g_pass << " 项，失败 " << g_fail << " 项。" << std::endl;
    if (g_fail == 0) std::cout << "ALL TESTS PASSED" << std::endl;
    return g_fail == 0 ? 0 : 1;
}
