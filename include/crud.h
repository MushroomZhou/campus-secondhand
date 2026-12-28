// crud.h
// D 模块：新增 / 删除 / 修改（M1 接口冻结草案）
// 项目：校园二手物品交易管理系统
// 依赖：item.h（Item、Node、状态常量与字段约束）
// 说明：接口在 M1 冻结，函数体见 src/crud.cpp。

#ifndef CRUD_H
#define CRUD_H

#include "item.h"

// 新增物品（主菜单 4）
// 交互：输入编号（若已存在则提示并重新输入）→ 逐项输入名称、类别、价格、
//       卖家、成色、上架日期 → 状态固定为在售 → 追加到链表尾部。
// 返回：新的表头；空表时为新结点，否则原表头不变。
// 依赖：A 的 findById / appendNode，E 的输入函数。
Node* addItem(Node* head);

// 删除物品（主菜单 5）
// 交互：输入编号 → 未找到则提示失败 → 找到后显示该条并请用户确认 →
//       确认后调用 A 的 deleteNodeById 删除并释放结点；取消则不改动链表。
// 返回：新的表头；删除表头或唯一结点时表头会改变。
// 依赖：A 的 findById / deleteNodeById，E 的 readInt / confirm，B 的 printItem。
Node* deleteItem(Node* head);

// 修改物品（主菜单 6）
// 交互：输入编号并查找 → 显示当前信息 → 在名称/类别/价格/卖家/成色/
//       上架日期中选择一个字段修改 → 输出修改后的信息。
// 约束：不允许修改物品编号和状态；状态只能通过状态管理模块流转。
// 返回：原表头（修改字段不会改变链表头）。
// 依赖：A 的 findById，E 的输入函数，B 的 printItem。
Node* updateItem(Node* head);

#endif // CRUD_H
