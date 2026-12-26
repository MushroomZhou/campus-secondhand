#include "list.h"

// 单链表底层实现（A 模块）
// 约定：删除、尾插都返回新的表头；调用方用 head = ... 接收。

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

    if (head == nullptr)
    {
        return node;
    }

    Node* p = head;
    while (p->next != nullptr)
    {
        p = p->next;
    }
    p->next = node;
    return head;
}

Node* findById(Node* head, int id)
{
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->id == id)
        {
            return p;
        }
    }
    return nullptr;
}

Node* deleteNodeById(Node* head, int id, bool& removed)
{
    removed = false;
    if (head == nullptr)
    {
        return nullptr;
    }

    // 要删除的是头结点（也覆盖“只有一个结点”的情况）
    if (head->id == id)
    {
        Node* next = head->next;
        delete head;
        removed = true;
        return next;
    }

    // 找目标结点的前驱
    Node* prev = head;
    while (prev->next != nullptr && prev->next->id != id)
    {
        prev = prev->next;
    }

    if (prev->next == nullptr)
    {
        return head;           // 找不到
    }

    Node* target = prev->next;
    prev->next = target->next; // 先断链
    delete target;             // 再释放
    removed = true;
    return head;
}

void freeList(Node* head)
{
    while (head != nullptr)
    {
        Node* next = head->next; // 先保存下一个
        delete head;             // 再删当前
        head = next;
    }
}

int getLength(Node* head)
{
    int count = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        ++count;
    }
    return count;
}
