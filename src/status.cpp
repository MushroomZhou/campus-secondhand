#include "status.h"

#include <iostream>

#include "input.h"
#include "list.h"
#include "ui.h"

// 统一执行一次状态流转：
//   allowed1 / allowed2 为允许的当前状态（allowed2 传 -1 表示只允许一种）；
//   target 为目标状态；action 用于失败提示；success 为成功提示；prompt 为编号提示。
// 参数 head：当前表头。返回：原表头（状态流转不改变结点数或表头）。
static Node* changeStatus(Node* head,
                          int allowed1,
                          int allowed2,
                          int target,
                          const char* action,
                          const char* success,
                          const char* prompt)
{
    if (head == nullptr)
    {
        std::cout << "当前没有物品。\n";
        return head;
    }

    int id = readInt(prompt, MIN_ID, MAX_ID);
    Node* p = findById(head, id);

    if (p == nullptr)
    {
        std::cout << "操作失败：未找到编号为" << id << "的物品。\n";
        return head;
    }

    if (p->status != allowed1 && p->status != allowed2)
    {
        std::cout << "操作失败：当前状态为" << statusText(p->status)
                  << "，不能" << action << "。\n";
        return head;
    }

    p->status = target;
    std::cout << success << "\n";
    return head;
}

// 预订：仅“在售(0)”允许 → “已预订(1)”。
Node* reserveItem(Node* head)
{
    return changeStatus(head, ON_SALE, -1, RESERVED,
                        "预订", "预订成功", "请输入要预订的物品编号：");
}

// 取消预订：仅“已预订(1)”允许 → “在售(0)”。
Node* cancelReserve(Node* head)
{
    return changeStatus(head, RESERVED, -1, ON_SALE,
                        "取消预订", "取消成功", "请输入要取消预订的物品编号：");
}

// 成交：仅“在售(0)”或“已预订(1)”允许 → “已售出(2)”。
Node* dealItem(Node* head)
{
    return changeStatus(head, ON_SALE, RESERVED, SOLD,
                        "成交", "成交成功", "请输入要成交的物品编号：");
}

// 重新上架：仅“已售出(2)”允许 → “在售(0)”。
Node* relistItem(Node* head)
{
    return changeStatus(head, SOLD, -1, ON_SALE,
                        "重新上架", "重新上架成功", "请输入要重新上架的物品编号：");
}
