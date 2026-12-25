#include "sort.h"
#include <algorithm>

// ============================================================================
// sort.cpp -- 排序功能实现
// ============================================================================

// ---- 内部辅助：合并两个已按 value 排好序的链表 ----
static Node* mergeSorted(Node* a, Node* b, bool ascending) {
    if (!a) return b;
    if (!b) return a;
    Node* head = nullptr;
    Node** tail = &head;
    while (a && b) {
        bool takeA = ascending ? (a->value <= b->value) : (a->value > b->value);
        if (takeA) { *tail = a; a = a->next; }
        else       { *tail = b; b = b->next; }
        tail = &((*tail)->next);
    }
    *tail = a ? a : b;
    return head;
}

// ---- 内部辅助：链表归并排序(按 value) ----
static Node* mergeSortByValue(Node* head, bool ascending) {
    if (!head || !head->next) return head;
    // 快慢指针找中点
    Node* slow = head;
    Node* fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node* mid = slow->next;
    slow->next = nullptr;
    Node* left  = mergeSortByValue(head, ascending);
    Node* right = mergeSortByValue(mid, ascending);
    return mergeSorted(left, right, ascending);
}

void sortByValue(Node*& head, bool ascending) {
    head = mergeSortByValue(head, ascending);
}

// ---- 按 ID 排序(冒泡) ----
void sortById(Node*& head, bool ascending) {
    if (!head || !head->next) return;
    bool swapped;
    do {
        swapped = false;
        for (Node* cur = head; cur->next; cur = cur->next) {
            bool needSwap = ascending
                ? (cur->id > cur->next->id)
                : (cur->id < cur->next->id);
            if (needSwap) {
                swap(cur->id, cur->next->id);
                swap(cur->name, cur->next->name);
                swap(cur->category, cur->next->category);
                swap(cur->value, cur->next->value);
                swapped = true;
            }
        }
    } while (swapped);
}

// ---- 按名称排序(冒泡) ----
void sortByName(Node*& head, bool ascending) {
    if (!head || !head->next) return;
    bool swapped;
    do {
        swapped = false;
        for (Node* cur = head; cur->next; cur = cur->next) {
            bool needSwap = ascending
                ? (cur->name > cur->next->name)
                : (cur->name < cur->next->name);
            if (needSwap) {
                swap(cur->id, cur->next->id);
                swap(cur->name, cur->next->name);
                swap(cur->category, cur->next->category);
                swap(cur->value, cur->next->value);
                swapped = true;
            }
        }
    } while (swapped);
}
