#ifndef LIST_H
#define LIST_H

#include "item.h"

// 初始化：返回空表头
Node* initList();

// 判空
bool isEmpty(Node* head);

// 尾插：返回新的表头
Node* appendNode(Node* head, const Item& item);

// 按编号查找：找到返回结点指针，找不到返回 nullptr
Node* findById(Node* head, int id);

// 按编号删除：处理头/中/尾/唯一结点；removed 表示是否真的删除了
Node* deleteNodeById(Node* head, int id, bool& removed);

// 释放整条链表
void freeList(Node* head);

// 统计结点个数
int getLength(Node* head);

#endif // LIST_H
