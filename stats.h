#ifndef STATS_H
#define STATS_H

#include <string>
#include "node.h"

// ============================================================================
// stats.h -- 统计功能接口
//   1. countRecords    统计总记录数
//   2. countByCategory 统计指定类别记录数
//   3. sumValue        求 value 字段之和
//   4. avgValue        求 value 字段平均值(空链表返回 0，避免除零崩溃)
//   5. maxValue        返回 value 最大的节点指针(空链表返回 nullptr)
//   6. minValue        返回 value 最小的节点指针(空链表返回 nullptr)
// 复杂度：均为 O(n) 单次遍历。
// ============================================================================

int    countRecords(Node* head);
int    countByCategory(Node* head, const string& category);
double sumValue(Node* head);
double avgValue(Node* head);
Node*  maxValue(Node* head);
Node*  minValue(Node* head);

#endif // STATS_H
