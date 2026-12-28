#include "recommend.h"

#include <iostream>
#include <string>

#include "input.h"
#include "list.h"
#include "sort.h"
#include "ui.h"

// 预算助手：按预算、可选类别筛选在售物品，复制到临时链表排序后输出前 N 个。
// 参数 head：主链表表头；本函数不修改主链表的结点和顺序。
void recommendByBudget(Node* head)
{
    if (head == nullptr)
    {
        std::cout << "当前没有物品。\n";
        return;
    }

    double budget = readPrice("请输入预算（元）：");

    // E 的 readCategory 只返回五类，没有 allowAll；用一次确认实现“可选全部”。
    bool filterByCategory = confirm("是否按类别筛选？");
    std::string category = filterByCategory
                               ? readCategory("请输入类别")
                               : std::string("全部");

    int n = readInt("请输入推荐个数（1-5）：", 1, 5);

    Node* temp = nullptr;

    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->status != ON_SALE)
        {
            continue;
        }
        if (p->price > budget)
        {
            continue;
        }
        if (category != "全部" && p->category != category)
        {
            continue;
        }

        // 只复制字段数据；next 必须清空，避免把主链表带进临时链表。
        Item copy = *p;
        copy.next = nullptr;
        temp = appendNode(temp, copy);
    }

    if (temp == nullptr)
    {
        std::cout << "未找到符合条件的物品。\n";
        return;
    }

    // 复用 C 的排序模块，对临时链表按价格升序排序。
    temp = sortByPrice(temp, true);

    std::cout << "推荐结果（按价格升序）：\n";
    int shown = 0;
    for (Node* p = temp; p != nullptr && shown < n; p = p->next)
    {
        printItem(p);
        ++shown;
    }
    std::cout << "已推荐" << shown << "个。\n";

    // 释放临时链表；绝不能释放主链表的结点。
    freeList(temp);
}
