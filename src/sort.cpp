#include "sort.h"

#include <iostream>

// 只依赖 item.h / list.h；不 #include <algorithm>，不调用 std::sort，
// 排序全部由下面的链表指针重连完成。

namespace {

// 链表插入排序的公共内核：把原链表逐结点摘下，按 lessOrEqual 决定插入位置，
// 重新接成一条新链。比较函数语义为"前一个结点是否排在后一个结点之前"，
// 相等时返回 true，使新结点插到相等结点之后，从而保证排序稳定性。
//
// 关键点（也是本模块实测中改错过的一处）：内层 while 的判据方向决定插入位置，
// 写反会得到完全逆序的结果；测试用例 T-C04 专门核对排序前后的打印顺序。
template <typename Less>
Node* rebuildBySplice(Node* head, Less lessOrEqual)
{
    Node dummy;                 // 哨兵结点，仅本次排序在栈上使用，不进结果链
    dummy.next = nullptr;

    Node* cur = head;
    while (cur != nullptr)
    {
        Node* rest = cur->next;          // 先保存后继，否则摘链后找不到
        Node* pos = &dummy;              // 从已排好序的链表头开始找插入位置
        while (pos->next != nullptr && lessOrEqual(pos->next, cur))
        {
            pos = pos->next;
        }
        cur->next = pos->next;           // 三行指针重连：不改数据、不申请内存
        pos->next = cur;
        cur = rest;
    }
    return dummy.next;
}

} // namespace

Node* sortByPrice(Node* head, bool ascending)
{
    if (ascending)
    {
        return rebuildBySplice(head, [](const Node* a, const Node* b) {
            return a->price <= b->price;
        });
    }
    return rebuildBySplice(head, [](const Node* a, const Node* b) {
        return a->price >= b->price;
    });
}

Node* sortById(Node* head)
{
    return rebuildBySplice(head, [](const Node* a, const Node* b) {
        return a->id <= b->id;
    });
}

Node* sortByDate(Node* head, bool newestFirst)
{
    if (newestFirst)
    {
        // date 为 YYYY-MM-DD，按字符串比较即等价于按日期比较
        return rebuildBySplice(head, [](const Node* a, const Node* b) {
            return a->date >= b->date;
        });
    }
    return rebuildBySplice(head, [](const Node* a, const Node* b) {
        return a->date <= b->date;
    });
}

Node* sortAndCheck(Node* head, Node* (*sortFn)(Node*), const char* label)
{
    int before = getLength(head);
    Node* sorted = sortFn(head);
    int after = getLength(sorted);

    std::cout << "排序方式：" << (label != nullptr ? label : "")
              << "；排序前 " << before << " 个结点，排序后 " << after
              << " 个结点，" << (before == after ? "一致" : "不一致") << "。"
              << std::endl;

    return sorted;
}
