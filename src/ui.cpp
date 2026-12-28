// ============================================================
// ui.cpp —— 控制台界面实现（B 负责）
//
// 难点只有一个：中文占两个字符宽，英文数字占一个。
// 表格想对齐，必须按"显示宽度"算，不能按 std::string::size() 算字节数。
// 下面 dispWidth / padRight / truncate 三个函数就是干这件事的。
// ============================================================

#include "ui.h"
#include "item.h"

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

// ------------------------------------------------------------
// 控制台编码
// ------------------------------------------------------------
void initConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// ------------------------------------------------------------
// 计算一个 UTF-8 字符占几个字节
//   0xxxxxxx            -> 1 字节（ASCII）
//   110xxxxx 10xxxxxx   -> 2 字节
//   1110xxxx ...        -> 3 字节（中文、全角标点）
//   11110xxx ...        -> 4 字节（emoji）
// ------------------------------------------------------------
static int utf8CharBytes(unsigned char c)
{
    if (c < 0x80)      return 1;
    if ((c >> 5) == 0x6) return 2;
    if ((c >> 4) == 0xE) return 3;
    return 4;
}

// 一个字符在等宽控制台里占几列：ASCII 占 1 列，其余（中文/全角）占 2 列
static int utf8CharWidth(unsigned char c)
{
    return (c < 0x80) ? 1 : 2;
}

// 整个字符串的显示宽度
static int dispWidth(const std::string& s)
{
    int w = 0;
    std::string::size_type i = 0;
    while (i < s.size())
    {
        unsigned char c = static_cast<unsigned char>(s[i]);
        int bytes = utf8CharBytes(c);
        w += utf8CharWidth(c);
        i += bytes;
    }
    return w;
}

// 右侧补空格，让显示宽度达到 target
static std::string padRight(const std::string& s, int target)
{
    int w = dispWidth(s);
    if (w >= target) return s;
    return s + std::string(target - w, ' ');
}

// 超宽时按显示宽度截断，末尾补"…"
static std::string truncateTo(const std::string& s, int maxWidth)
{
    if (dispWidth(s) <= maxWidth) return s;

    std::string out;
    int w = 0;
    std::string::size_type i = 0;
    while (i < s.size())
    {
        unsigned char c = static_cast<unsigned char>(s[i]);
        int bytes = utf8CharBytes(c);
        int cw = utf8CharWidth(c);
        if (w + cw > maxWidth - 2) break;    // 留 2 列给"…"
        out.append(s, i, bytes);
        w += cw;
        i += bytes;
    }
    out += "…";
    return out;
}

// ------------------------------------------------------------
// 列宽定义（单位：显示列）
// ------------------------------------------------------------
static const int W_ID     = 7;
static const int W_NAME   = 30;
static const int W_CAT    = 7;
static const int W_PRICE  = 10;
static const int W_SELLER = 10;
static const int W_COND   = 14;
static const int W_STAT   = 8;
static const int W_DATE   = 12;

static std::string priceText(double v)
{
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << v;
    return os.str();
}

std::string statusText(int status)
{
    switch (status)
    {
    case ON_SALE:  return "在售";
    case RESERVED: return "已预订";
    case SOLD:     return "已售出";
    default:       return "未知";
    }
}

// ------------------------------------------------------------
// 主菜单
// ------------------------------------------------------------
void showMainMenu()
{
    std::cout << "\n"
              << "==================================================\n"
              << "            校园二手物品交易管理系统  v1.0\n"
              << "==================================================\n"
              << "   1. 加载数据            7. 排序\n"
              << "   2. 显示全部物品        8. 统计信息\n"
              << "   3. 查询物品            9. 状态管理\n"
              << "   4. 新增物品           10. 预算助手\n"
              << "   5. 删除物品           11. 保存数据\n"
              << "   6. 修改物品            0. 退出系统\n"
              << "==================================================\n";
}

void showQueryMenu()
{
    std::cout << "\n"
              << "------------ 查询物品 ------------\n"
              << "  1. 按编号查询\n"
              << "  2. 按名称查询（支持模糊匹配）\n"
              << "  3. 按类别查询\n"
              << "  4. 按状态查询\n"
              << "  5. 按价格区间查询\n"
              << "  6. 按精确价格查询\n"
              << "  7. 按卖家查询\n"
              << "  8. 按成色查询\n"
              << "  9. 按上架日期查询\n"
              << " 10. 显示全部物品\n"
              << "  0. 返回上级\n"
              << "----------------------------------\n";
}

void showSortMenu()
{
    std::cout << "\n"
              << "------------ 排序 ------------\n"
              << "  1. 按价格从低到高\n"
              << "  2. 按价格从高到低\n"
              << "  3. 按编号从小到大\n"
              << "  4. 按上架日期从早到晚\n"
              << "  5. 按上架日期从新到旧\n"
              << "  0. 返回上级\n"
              << "------------------------------\n";
}

void showStatusMenu()
{
    std::cout << "\n"
              << "------------ 状态管理 ------------\n"
              << "  1. 标记为已预订\n"
              << "  2. 取消预订（恢复在售）\n"
              << "  3. 标记为已售出\n"
              << "  4. 重新上架（恢复在售）\n"
              << "  0. 返回上级\n"
              << "----------------------------------\n";
}

// ------------------------------------------------------------
// 表格打印
// ------------------------------------------------------------
static void printHeader()
{
    std::cout << std::string(W_ID + W_NAME + W_CAT + W_PRICE +
                             W_SELLER + W_COND + W_STAT + W_DATE, '-') << "\n";
    std::cout << padRight("编号", W_ID)
              << padRight("名称", W_NAME)
              << padRight("类别", W_CAT)
              << padRight("价格(元)", W_PRICE)
              << padRight("卖家", W_SELLER)
              << padRight("成色", W_COND)
              << padRight("状态", W_STAT)
              << padRight("上架日期", W_DATE) << "\n";
    std::cout << std::string(W_ID + W_NAME + W_CAT + W_PRICE +
                             W_SELLER + W_COND + W_STAT + W_DATE, '-') << "\n";
}

void printItem(const Node* p)
{
    if (p == nullptr) return;

    std::cout << padRight(std::to_string(p->id), W_ID)
              << padRight(truncateTo(p->name, W_NAME), W_NAME)
              << padRight(p->category, W_CAT)
              << padRight(priceText(p->price), W_PRICE)
              << padRight(truncateTo(p->seller, W_SELLER), W_SELLER)
              << padRight(p->condition, W_COND)
              << padRight(statusText(p->status), W_STAT)
              << padRight(p->date, W_DATE) << "\n";
}

void printAll(Node* head)
{
    if (head == nullptr)
    {
        std::cout << "当前没有物品。" << std::endl;
        return;
    }

    printHeader();

    int count = 0;
    int cnt[STATUS_COUNT] = { 0, 0, 0 };
    double sum = 0.0;

    for (const Node* p = head; p != nullptr; p = p->next)
    {
        printItem(p);
        ++count;
        if (p->status >= 0 && p->status < STATUS_COUNT) ++cnt[p->status];
        sum += p->price;
    }

    std::cout << std::string(W_ID + W_NAME + W_CAT + W_PRICE +
                             W_SELLER + W_COND + W_STAT + W_DATE, '-') << "\n";
    std::cout << "共 " << count << " 条（在售 " << cnt[ON_SALE]
              << " / 已预订 " << cnt[RESERVED]
              << " / 已售出 " << cnt[SOLD]
              << "），合计 " << priceText(sum) << " 元" << std::endl;
}

// ------------------------------------------------------------
// 暂停与路径询问
// ------------------------------------------------------------
void pause()
{
    std::cout << "\n按回车继续...";
    std::cout.flush();

    if (std::cin.fail())
    {
        std::cin.clear();
    }
    std::string line;
    std::getline(std::cin, line);
}

// 与 fileio.cpp 里的同名函数逻辑一致，独立实现一份，避免跨模块耦合
static std::string trimText(const std::string& s)
{
    const char* ws = " \t\r\n";
    std::string::size_type b = s.find_first_not_of(ws);
    if (b == std::string::npos) return std::string();
    std::string::size_type e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

std::string promptDataPath()
{
    std::cout << "\n请输入数据文件路径（直接回车使用默认 data/items.txt）：";
    std::cout.flush();

    std::string line;
    if (!std::getline(std::cin, line))
    {
        return "data/items.txt";
    }
    line = trimText(line);
    if (line.empty()) return "data/items.txt";
    return line;
}