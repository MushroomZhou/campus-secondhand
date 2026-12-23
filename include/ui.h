#ifndef UI_H
#define UI_H

// ============================================================
// ui.h —— 控制台界面（B 负责）
//
// 职责边界：
//   - 只负责"把字打到屏幕上"和"把用户打的字读进来"；
//   - 不含任何链表操作，不含任何文件读写；
//   - 数据一律通过参数传进来，不在这里保存全局状态。
// ============================================================

#include <string>
#include "item.h"

// 把 Windows 控制台的输入输出代码页切到 UTF-8(65001)。
// 必须在 main() 的最开头、任何输出之前调用一次。
// 原因：数据文件与源码都是 UTF-8，而控制台默认是 GBK(936)，
//       不切换的话中文会显示成"玥挶埌墼"这种乱码。
void initConsole();

// 主菜单（1-11 与 0），不读取用户输入
void showMainMenu();

// 查询子菜单（含 0 返回）
void showQueryMenu();

// 排序子菜单（含 0 返回）
void showSortMenu();

// 状态管理子菜单（含 0 返回）
void showStatusMenu();

// 打印一条物品（表格中的一行，带表头对齐）
void printItem(const Node* p);

// 打印整张表：先表头、再每一条、最后一行合计。
// head 为 nullptr 时打印「当前没有物品。」
void printAll(Node* head);

// 等待用户按回车。用于操作完成后暂停，避免结果一闪而过
void pause();

// 启动时询问数据文件路径：直接回车返回默认值 "data/items.txt"
std::string promptDataPath();

// 状态码转中文：0 -> "在售"，1 -> "已预订"，2 -> "已售出"，其他 -> "未知"
std::string statusText(int status);

#endif // UI_H