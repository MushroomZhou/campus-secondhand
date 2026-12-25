#include "stats.h"

// ============================================================================
// stats.cpp -- 统计功能实现
// ============================================================================

int countRecords(Node* head) {
    int cnt = 0;
    for (Node* cur = head; cur; cur = cur->next) ++cnt;
    return cnt;
}

int countByCategory(Node* head, const string& category) {
    int cnt = 0;
    for (Node* cur = head; cur; cur = cur->next)
        if (cur->category == category) ++cnt;
    return cnt;
}

double sumValue(Node* head) {
    double s = 0.0;
    for (Node* cur = head; cur; cur = cur->next)
        s += cur->value;
    return s;
}

double avgValue(Node* head) {
    int cnt = countRecords(head);
    if (cnt == 0) return 0.0;
    return sumValue(head) / cnt;
}

Node* maxValue(Node* head) {
    if (!head) return nullptr;
    Node* best = head;
    for (Node* cur = head->next; cur; cur = cur->next)
        if (cur->value > best->value) best = cur;
    return best;
}

Node* minValue(Node* head) {
    if (!head) return nullptr;
    Node* best = head;
    for (Node* cur = head->next; cur; cur = cur->next)
        if (cur->value < best->value) best = cur;
    return best;
}
