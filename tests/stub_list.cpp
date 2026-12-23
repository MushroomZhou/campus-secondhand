// ============================================================
// stub_list.cpp —— 临时链表实现（**仅用于 B 独立自测**）
//
// 为什么需要这个文件：
//   A 在 M1 只提交了 list.h 声明，list.cpp 要到 M2 才写。
//   B 的 fileio.cpp 调用了 appendNode / findById / isEmpty，
//   没有实现就没法链接，B 也就没法验证自己的代码。
//
// 使用约定：
//   1. 本文件只放在 tests/ 下，绝不放进 src/；
//   2. 编译自测程序时一起编译，编译正式工程时**不要**包含它；
//   3. A 提交 src/list.cpp 后，本文件可以删除。
//
// 实现是"够用就好"的版本，不是 A 的最终版本。
// ============================================================

#include "list.h"

Node* initList()
{
    return nullptr;
}

bool isEmpty(Node* head)
{
    return head == nullptr;
}

Node* appendNode(Node* head, const Item& item)
{
    Node* node = new Node(item);
    node->next = nullptr;

    if (head == nullptr) return node;

    Node* p = head;
    while (p->next != nullptr) p = p->next;
    p->next = node;
    return head;
}

Node* findById(Node* head, int id)
{
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->id == id) return p;
    }
    return nullptr;
}

Node* deleteNodeById(Node* head, int id, bool& removed)
{
    removed = false;
    if (head == nullptr) return nullptr;

    if (head->id == id)
    {
        Node* next = head->next;
        delete head;
        removed = true;
        return next;
    }

    Node* prev = head;
    while (prev->next != nullptr && prev->next->id != id)
    {
        prev = prev->next;
    }
    if (prev->next != nullptr)
    {
        Node* target = prev->next;
        prev->next = target->next;
        delete target;
        removed = true;
    }
    return head;
}

void freeList(Node* head)
{
    while (head != nullptr)
    {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int getLength(Node* head)
{
    int n = 0;
    for (Node* p = head; p != nullptr; p = p->next) ++n;
    return n;
}