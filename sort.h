#ifndef SORT_H
#define SORT_H

#include "node.h"

// ============================================================================
// sort.h -- 排序功能接口
//   1. sortByValue  按数值字段排序，采用归并排序(对链表友好, O(n log n))
//   2. sortById     按 ID 排序，采用冒泡排序(数据量较小时简洁实用)
//   3. sortByName   按名称排序，采用冒泡排序
// 说明：形参为 Node*& head，排序后头指针可能改变，故用引用回传。
//       ascending = true 为升序，false 为降序，默认升序。
// ============================================================================

void sortById(Node*& head, bool ascending = true);
void sortByValue(Node*& head, bool ascending = true);
void sortByName(Node*& head, bool ascending = true);

#endif // SORT_H
