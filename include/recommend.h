// recommend.h
// D 模块：预算助手（特色功能，M1 接口冻结草案）
// 项目：校园二手物品交易管理系统
// 依赖：item.h（Item、Node、状态常量）；实现时还需 list.h / input.h / sort.h / ui.h
// 说明：接口在 M1 冻结，函数体见 src/recommend.cpp。

#ifndef RECOMMEND_H
#define RECOMMEND_H

#include "item.h"

// 预算助手（主菜单 10）
// 输入：预算 budget、类别 category（“全部”或固定类别）、推荐个数 N（1~5）。
// 处理：遍历主链表，筛选“在售”且价格不超过预算且类别匹配的物品；
//       把符合条件的结点数据复制到临时单链表，按价格升序排序后输出前 N 个；
//       最后释放临时链表，不改变主链表的结点和顺序。
// 输出：有结果时输出推荐物品及“已推荐X个”；无匹配时输出
//       “未找到符合条件的物品。”；空表时输出“当前没有物品。”。
void recommendByBudget(Node* head);

#endif // RECOMMEND_H
