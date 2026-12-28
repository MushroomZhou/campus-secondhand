#include "stats.h"

#include <iomanip>
#include <iostream>

namespace {

const char* statusLabel(int status)
{
    if (status == ON_SALE)  return "在售";
    if (status == RESERVED) return "已预订";
    return "已售出";
}

void printMoney(const char* label, double amount)
{
    std::cout << label << std::fixed << std::setprecision(2) << amount << " 元" << std::endl;
}

} // namespace

int countByStatus(Node* head, int status)
{
    if (status != ON_SALE && status != RESERVED && status != SOLD) return 0;
    int n = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->status == status) ++n;
    }
    return n;
}

int countByCategory(Node* head, const std::string& category)
{
    int n = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->category == category) ++n;
    }
    return n;
}

double sumPrice(Node* head)
{
    double sum = 0.0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        sum += p->price;              // 一次遍历累加，不用容器
    }
    return sum;
}

void showStatistics(Node* head)
{
    if (head == nullptr)
    {
        std::cout << "暂无物品数据，请先加载数据文件。" << std::endl;
        return;
    }

    int total = 0;
    int cntStatus[3] = { 0, 0, 0 };
    int cntCategory[CATEGORY_COUNT] = { 0, 0, 0, 0, 0 };
    double sumCategory[CATEGORY_COUNT] = { 0.0, 0.0, 0.0, 0.0, 0.0 };
    double sumAll = 0.0;
    double sumOnSale = 0.0;
    double maxPrice = head->price, minPrice = head->price;
    int maxId = head->id, minId = head->id;

    for (Node* p = head; p != nullptr; p = p->next)
    {
        ++total;
        if (p->status >= ON_SALE && p->status <= SOLD) ++cntStatus[p->status];
        for (int i = 0; i < CATEGORY_COUNT; ++i)
        {
            if (p->category == CATEGORIES[i])
            {
                ++cntCategory[i];
                sumCategory[i] += p->price;
                break;
            }
        }
        sumAll += p->price;
        if (p->status == ON_SALE) sumOnSale += p->price;
        if (p->price > maxPrice) { maxPrice = p->price; maxId = p->id; }
        if (p->price < minPrice) { minPrice = p->price; minId = p->id; }
    }

    std::cout << "===== 物品统计 =====" << std::endl;
    std::cout << "物品总数：" << total << " 条" << std::endl;
    for (int s = 0; s <= 2; ++s)
    {
        std::cout << "  " << statusLabel(s) << "：" << cntStatus[s] << " 条" << std::endl;
    }
    for (int i = 0; i < CATEGORY_COUNT; ++i)
    {
        std::cout << "  " << CATEGORIES[i] << "：" << cntCategory[i] << " 条，";
        printMoney("金额合计 ", sumCategory[i]);
    }
    printMoney("全部物品总价：", sumAll);
    printMoney("在售物品总价：", sumOnSale);
    // 均价：total 已在空表时提前返回，此处不会出现除零
    printMoney("全部物品均价：", sumAll / total);
    if (cntStatus[ON_SALE] > 0)
    {
        printMoney("在售物品均价：", sumOnSale / cntStatus[ON_SALE]);
    }
    else
    {
        std::cout << "在售物品均价：0.00 元（当前没有在售物品）" << std::endl;
    }
    printMoney("最高价：", maxPrice);
    std::cout << "  最高价物品编号：" << maxId << std::endl;
    printMoney("最低价：", minPrice);
    std::cout << "  最低价物品编号：" << minId << std::endl;
}
