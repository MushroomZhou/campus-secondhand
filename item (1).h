#ifndef ITEM_H
#define ITEM_H

#include <string>

// 结构体唯一权威定义在 item.h（A 维护）。query.h / sort.h / stats.h 一律
// 通过 #include "item.h" 获得 Item / Node，头文件内部不再重复定义，
// 以消除"两套结构体冲突"（Item 重定义）编译错误。
// 源文件编码统一 UTF-8 无 BOM；字段名统一用 price，不用 value。

const int ON_SALE  = 0;   // 在售
const int RESERVED = 1;   // 已预订
const int SOLD     = 2;   // 已售出

const int CATEGORY_COUNT  = 5;
const char* const CATEGORIES[CATEGORY_COUNT] = { "教材", "数码", "生活", "运动", "其他" };

const int CONDITION_COUNT = 4;
const char* const CONDITIONS[CONDITION_COUNT] = { "全新", "九成新", "八成新", "七成新及以下" };

const double PRICE_MIN = 0.01;
const double PRICE_MAX = 99999.99;

// 一个结点存一条物品：数据域 8 个字段 + 指针域 next
struct Item
{
    int          id;         // 物品编号，唯一，> 0
    std::string  name;       // 物品名称，不能含英文逗号
    std::string  category;   // 教材/数码/生活/运动/其他
    double       price;      // 价格（元），> 0
    std::string  seller;     // 卖家昵称
    std::string  condition;  // 全新/九成新/八成新/七成新及以下
    int          status;     // 0 在售 1 已预订 2 已售出
    std::string  date;       // 上架日期 YYYY-MM-DD
    Item*        next;       // 指向下一个结点
};

using Node = Item;

#endif // ITEM_H
