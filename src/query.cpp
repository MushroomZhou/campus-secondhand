#include "query.h"

#include <iomanip>
#include <iostream>

// 本模块只使用 iostream / iomanip：无 vector、无 algorithm、无 std::sort，
// 结果直接在遍历中打印，条数通过返回值交给调用方。

namespace {

// 状态码转中文，避免把 0/1/2 直接甩给用户
const char* statusText(int status)
{
    if (status == ON_SALE)  return "在售";
    if (status == RESERVED) return "已预订";
    if (status == SOLD)     return "已售出";
    return "未知";
}

// 打印一条命中记录。中文列宽不齐是控制台等宽字体的固有问题，
// 统一由 B 的 ui 表格打印方案收口，本函数只保证字段齐全、价格两位小数。
void printRow(const Node* p)
{
    std::cout << std::left << std::setw(6)  << p->id
              << std::setw(22) << p->name
              << std::setw(8)  << p->category
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(9)  << p->price
              << std::left  << std::setw(8) << p->seller
              << std::setw(16) << p->condition
              << std::setw(10) << statusText(p->status)
              << p->date << std::endl;
}

// 统一的收尾提示：命中若干条，或输出"未找到符合条件的物品"
int finishQuery(const char* label, int hit)
{
    if (hit == 0)
    {
        std::cout << "未找到符合条件的物品（" << label << "）" << std::endl;
    }
    else
    {
        std::cout << "查询完成：命中 " << hit << " 条。" << std::endl;
    }
    return hit;
}

// 价格比较容差：数据文件保留两位小数，0.005 元以内视为相等，避免浮点全等失败
bool samePrice(double a, double b)
{
    double diff = a - b;
    if (diff < 0.0) diff = -diff;
    return diff < 0.005;
}

} // namespace

int queryAll(Node* head)
{
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)   // 遍历打印，不缓存
    {
        printRow(p);
        ++hit;
    }
    return finishQuery("全部物品", hit);
}

int queryById(Node* head, int id)
{
    if (id <= 0)
    {
        std::cout << "编号非法，应为大于 0 的整数。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->id == id)
        {
            printRow(p);
            ++hit;
            break;                       // 编号唯一，命中即可停
        }
    }
    return finishQuery("按编号查询", hit);
}

int queryByName(Node* head, const std::string& keyword)
{
    if (keyword.empty())
    {
        std::cout << "关键词不能为空。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->name.find(keyword) != std::string::npos)   // 部分匹配
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按名称查询", hit);
}

int queryByCategory(Node* head, const std::string& category)
{
    if (category.empty())
    {
        std::cout << "类别不能为空。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->category == category)
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按类别查询", hit);
}

int queryByPrice(Node* head, double price)
{
    if (price <= 0.0)
    {
        std::cout << "价格非法，应大于 0。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (samePrice(p->price, price))
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按价格查询", hit);
}

int queryByPriceRange(Node* head, double low, double high)
{
    if (low < 0.0 || high < 0.0 || low > high)
    {
        std::cout << "价格区间非法：要求 0 <= 下限 <= 上限，本次输入下限 "
                  << std::fixed << std::setprecision(2) << low
                  << "，上限 " << high << "。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)   // 闭区间
    {
        if (p->price >= low && p->price <= high)
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按价格区间查询", hit);
}

int queryBySeller(Node* head, const std::string& seller)
{
    if (seller.empty())
    {
        std::cout << "卖家昵称不能为空。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->seller == seller)
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按卖家查询", hit);
}

int queryByCondition(Node* head, const std::string& condition)
{
    if (condition.empty())
    {
        std::cout << "成色不能为空。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->condition == condition)
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按成色查询", hit);
}

int queryByStatus(Node* head, int status)
{
    if (status != ON_SALE && status != RESERVED && status != SOLD)
    {
        std::cout << "状态非法：只能是 0 在售、1 已预订、2 已售出。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->status == status)
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按状态查询", hit);
}

int queryByDate(Node* head, const std::string& date)
{
    if (date.empty())
    {
        std::cout << "日期不能为空。" << std::endl;
        return 0;
    }
    int hit = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->date == date)
        {
            printRow(p);
            ++hit;
        }
    }
    return finishQuery("按上架日期查询", hit);
}
