#include "query.h"

// ============================================================================
// query.cpp -- 查询功能实现
// ============================================================================

Node* queryById(Node* head, int id) {
    for (Node* cur = head; cur; cur = cur->next)
        if (cur->id == id) return cur;
    return nullptr;
}

Node* queryByName(Node* head, const string& name) {
    for (Node* cur = head; cur; cur = cur->next)
        if (cur->name == name) return cur;
    return nullptr;
}

vector<Node*> queryByCategory(Node* head, const string& category) {
    vector<Node*> results;
    for (Node* cur = head; cur; cur = cur->next)
        if (cur->category == category)
            results.push_back(cur);
    return results;
}

vector<Node*> queryByValueRange(Node* head, double minVal, double maxVal) {
    vector<Node*> results;
    for (Node* cur = head; cur; cur = cur->next)
        if (cur->value >= minVal && cur->value <= maxVal)
            results.push_back(cur);
    return results;
}
