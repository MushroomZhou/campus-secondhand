#ifndef ITEM_H
#define ITEM_H

#include <string>

// 物品状态
const int ON_SALE  = 0;   // 在售
const int RESERVED = 1;   // 已预订
const int SOLD     = 2;   // 已售出
const int STATUS_COUNT = 3;

// 价格范围（元）
const double MIN_PRICE = 0.01;
const double MAX_PRICE = 99999.99;

// 编号范围
const int MIN_ID = 1;
const int MAX_ID = 999999;

// 固定类别：输入校验、文件解析、统计共用
const char* const CATEGORIES[] = {"教材", "数码", "生活", "运动", "其他"};
const int CATEGORY_COUNT = 5;

// 固定成色
const char* const CONDITIONS[] = {"全新", "九成新", "八成新", "七成新及以下"};
const int CONDITION_COUNT = 4;

// 单链表结点：数据域 + 指针域
struct Item
{
    int         id;         // 物品编号，唯一，> 0
    std::string name;       // 物品名称
    std::string category;   // 类别
    double      price;      // 价格（元）
    std::string seller;     // 卖家昵称
    std::string condition;  // 成色
    int         status;     // 0在售 1已预订 2已售出
    std::string date;       // 上架日期 YYYY-MM-DD
    Item*       next;       // 指向下一个结点
};

using Node = Item;

#endif // ITEM_H
