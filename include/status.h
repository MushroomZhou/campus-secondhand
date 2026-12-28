// status.h
// D 模块：状态流转（M1 接口冻结草案）
// 项目：校园二手物品交易管理系统
// 依赖：item.h（Item、Node、ON_SALE / RESERVED / SOLD）
// 说明：状态只能由本模块的四个函数改变；新增固定为在售，修改功能不能改状态。函数体见 src/status.cpp。

#ifndef STATUS_H
#define STATUS_H

#include "item.h"

// 预订：仅“在售(0)”允许 → “已预订(1)”。
// 输入物品编号；成功后输出“预订成功”，非法状态输出原因。
Node* reserveItem(Node* head);

// 取消预订：仅“已预订(1)”允许 → “在售(0)”。
Node* cancelReserve(Node* head);

// 成交：仅“在售(0)”或“已预订(1)”允许 → “已售出(2)”。
Node* dealItem(Node* head);

// 重新上架：仅“已售出(2)”允许 → “在售(0)”。
Node* relistItem(Node* head);

#endif // STATUS_H
