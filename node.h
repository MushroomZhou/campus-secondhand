#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
#include <tuple>

using namespace std;

// ============================================================================
// node.h -- 数据结构定义
// 核心数据使用单链表存储。
// ============================================================================
struct Node {
    int    id;         // 唯一编号
    string name;       // 名称
    string category;   // 类别
    double value;      // 数值字段(如价格、数量、成绩等)
    Node*  next;

    Node(int id, const string& name, const string& category, double value)
        : id(id), name(name), category(category), value(value), next(nullptr) {}
};

// 链表构建 / 释放辅助函数
Node* buildList(const vector<tuple<int,string,string,double>>& data);
void  freeList(Node*& head);

#endif // NODE_H
