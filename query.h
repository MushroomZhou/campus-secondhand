#ifndef QUERY_H
#define QUERY_H

#include <string>
#include <vector>
#include "node.h"

// ============================================================================
// query.h -- 查询功能接口
//   1. queryById        按唯一编号查询，命中返回节点指针，否则返回 nullptr
//   2. queryByName      按名称查询，命中返回节点指针，否则返回 nullptr
//   3. queryByCategory  按类别收集全部匹配记录
//   4. queryByValueRange按数值区间 [minVal, maxVal] 收集匹配记录
// 复杂度：均为 O(n) 单次遍历。
// ============================================================================

Node*         queryById(Node* head, int id);
Node*         queryByName(Node* head, const string& name);
vector<Node*> queryByCategory(Node* head, const string& category);
vector<Node*> queryByValueRange(Node* head, double minVal, double maxVal);

#endif // QUERY_H
