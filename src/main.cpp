#include <iostream>
#include <limits>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "item.h"
#include "list.h"
// M1 骨架：菜单先全部展示出来，业务功能在 M2/M3 接入。
// 后续 B 写好 ui.cpp 后，可以把这里的 showMenu() 换成 ui 模块的 showMainMenu()。
static void showMenu()
{
    std::cout << "\n==================================================\n";
    std::cout << "        校园二手物品交易管理系统  v1.0\n";
    std::cout << "==================================================\n";
    std::cout << " 1. 加载 / 重新加载数据\n";
    std::cout << " 2. 显示全部物品\n";
    std::cout << " 3. 查询物品\n";
    std::cout << " 4. 新增物品\n";
    std::cout << " 5. 删除物品\n";
    std::cout << " 6. 修改物品\n";
    std::cout << " 7. 排序\n";
    std::cout << " 8. 统计\n";
    std::cout << " 9. 状态管理（预订 / 取消 / 成交 / 重新上架）\n";
    std::cout << "10. 预算助手（特色功能）\n";
    std::cout << "11. 保存数据\n";
    std::cout << " 0. 退出系统\n";
    std::cout << "==================================================\n";
}
// M1 临时输入函数：只负责菜单编号，M2 接入 E 的 input 模块后可替换。
static int readChoice()
{
    int choice = 0;
    while (true)
    {
        std::cout << "请输入操作编号（0-11）：";
        if (std::cin >> choice)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice >= 0 && choice <= 11)
            {
                return choice;
            }
            std::cout << "输入有误，请输入 0-11 之间的整数。\n";
        }
        else
        {
            std::cout << "输入有误，请输入数字。\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
static void runPlaceholder(int choice)
{
    switch (choice)
    {
    case 1:
        std::cout << "\n[占位] 加载/重新加载数据：M2 接入 fileio 模块。\n";
        break;
    case 2:
        std::cout << "\n[占位] 显示全部物品：M2 接入查询/打印模块。\n";
        break;
    case 3:
        std::cout << "\n[占位] 查询物品：M2 接入查询子菜单。\n";
        break;
    case 4:
        std::cout << "\n[占位] 新增物品：M2 接入新增函数。\n";
        break;
    case 5:
        std::cout << "\n[占位] 删除物品：M2 接入删除函数。\n";
        break;
    case 6:
        std::cout << "\n[占位] 修改物品：M2 接入修改函数。\n";
        break;
    case 7:
        std::cout << "\n[占位] 排序：M3 接入排序模块。\n";
        break;
    case 8:
        std::cout << "\n[占位] 统计：M3 接入统计模块。\n";
        break;
    case 9:
        std::cout << "\n[占位] 状态管理：M3 接入预订/取消/成交/重新上架。\n";
        break;
    case 10:
        std::cout << "\n[占位] 预算助手：M3 接入特色功能。\n";
        break;
    case 11:
        std::cout << "\n[占位] 保存数据：M2 接入 fileio 模块。\n";
        break;
    default:
        std::cout << "\n输入有误，请重新选择。\n";
        break;
    }
}
int main()
{
#ifdef _WIN32
    // Windows 控制台默认是 GBK（936）；源码和字符串是 UTF-8。
    // 不设置的话，中文会显示成“楠ㄦ灦”这类乱码。
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Node* head = nullptr;   // M2: head = initList();
    (void)head;             // 先让头文件参与编译；M2 再接入链表操作
    std::cout << "M1 骨架：数据加载和业务功能将在 M2/M3 接入。\n";
    while (true)
    {
        showMenu();
        int choice = readChoice();
        if (choice == 0)
        {
            std::cout << "\n已退出。M2 接入保存询问与链表释放，感谢使用。\n";
            break;
        }
        runPlaceholder(choice);
    }
    return 0;
}
