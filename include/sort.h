#ifndef SORT_H
#define SORT_H

#include "item.h"

// 仅声明 sortAndCheck 需要的长度统计；避免把 list.h 的整套接口带进只测本模块的文件。
int getLength(Node* head);

Node* sortByPrice(Node* head, bool ascending);
Node* sortById(Node* head);
Node* sortByDate(Node* head, bool newestFirst);

// 执行排序并核对排序前后的结点数；返回排序后的新表头。
// sortFn 可为任意无捕获 lambda，例如 [](Node* h) { return sortByPrice(h, true); }。
Node* sortAndCheck(Node* head, Node* (*sortFn)(Node*), const char* label);

#endif // SORT_H
