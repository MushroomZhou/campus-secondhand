#ifndef FILEIO_H
#define FILEIO_H

// ============================================================
// fileio.h —— 数据文件读写（B 负责）
//
// 本模块只做两件事：
//   1. 从文本文件读出一串 Item，串成单链表返回；
//   2. 把一条单链表写进文本文件。
//
// 边界约定（与 list.h 的分工）：
//   - 这里不负责"插到链表哪个位置"，尾插一律调用 A 的 appendNode()；
//   - 这里不负责菜单和提示排版，只打印与文件内容直接相关的信息
//     （哪一行坏了、为什么坏、最后读了几条）。
// ============================================================

#include <string>
#include "item.h"

// 一次加载的结果统计
struct LoadStats
{
    int total;          // 扫描到的非空行数（空行不计）
    int loaded;         // 成功载入的条数
    int skipped;        // 因格式问题跳过的行数
    bool opened;        // 文件是否成功打开（用于区分"打不开"和"空文件"）
    std::string errorMsg;   // 打不开时的原因描述

    // 默认构造：全部清零，避免调用方忘记初始化
    LoadStats() : total(0), loaded(0), skipped(0), opened(false) {}
};

// 从指定路径加载物品清单。
//
// 参数：
//   path   —— 数据文件路径，相对路径以"当前工作目录"为基准
//   stats  —— 输出参数，加载结束后可读取统计信息
//
// 返回：
//   成功时返回新链表的头指针（文件为空时返回 nullptr，此时 stats.opened 为 true）；
//   打开失败时返回 nullptr，stats.opened 为 false，stats.errorMsg 中有原因。
//
// 副作用：
//   会在标准输出打印逐行的跳过原因，以及最后一行
//   「加载成功：共读取 X 条，跳过 Y 条。」
//   或「文件打开失败：<path>（原因），当前数据未改变。」
//
// 注意：本函数不会修改调用方原有的链表。主程序应在返回非 nullptr 时
//       先释放旧链表，再接管新链表；返回 nullptr 时原链表必须原样保留。
Node* loadItemsFromFile(const std::string& path, LoadStats& stats);

// 把整条链表写入指定路径。
//
// 参数：
//   head      —— 链表头指针，可为 nullptr（表示写入一个空文件）
//   path      —— 目标文件路径
//   saved     —— 输出参数，实际写入的条数
//   errorMsg  —— 可选输出参数，失败时写入原因；不需要可传 nullptr
//
// 返回：
//   成功返回 true；失败返回 false，且原文件内容保持不变。
//
// 实现要点：
//   先写临时文件，写完后用"改名"的方式替换原文件，避免写到一半断电
//   或磁盘满导致原数据被截断。
bool saveItemsToFile(Node* head, const std::string& path, int& saved,
                     std::string* errorMsg = nullptr);

#endif // FILEIO_H