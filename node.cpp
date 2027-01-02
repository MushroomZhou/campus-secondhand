#include "node.h"

// ============================================================================
// node.cpp -- 链表辅助函数实现
// ============================================================================

Node* buildList(const vector<tuple<int,string,string,double>>& data) {
    Node* head = nullptr;
    Node* tail = nullptr;
    for (const auto& item : data) {
        Node* n = new Node(get<0>(item), get<1>(item), get<2>(item), get<3>(item));
        if (!head) { head = n; tail = n; }
        else { tail->next = n; tail = n; }
    }
    return head;
}

void freeList(Node*& head) {
    while (head) { Node* tmp = head; head = head->next; delete tmp; }
}
