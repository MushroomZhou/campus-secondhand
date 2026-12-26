#include <iostream>
#include <limits>
#include <string>

#include "item.h"
#include "list.h"
#include "fileio.h"
#include "ui.h"

// M2 主程序框架：已接入 B 的 ui / fileio 和 A 的 list。
// 查询、增删改等 C/D/E 模块合并后，再把对应 case 的占位替换成真实调用。

// 读取菜单编号：过滤非数字和越界输入，避免 cin 失效后死循环。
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

// 加载指定文件。
// 返回 true 表示文件成功打开（允许是空文件/全部脏数据，此时 head 可能为 nullptr）；
// 返回 false 表示文件打不开，此时保留原来的链表不动。
static bool loadFromPath(Node*& head, const std::string& path, std::string& currentPath)
{
    LoadStats stats;
    Node* loaded = loadItemsFromFile(path, stats);

    if (!stats.opened)
    {
        // B 的 loadItemsFromFile 已经打印了失败原因；原数据保持不变。
        return false;
    }

    // 只有成功打开并读完新文件后，才释放旧链表并替换。
    freeList(head);
    head = loaded;
    currentPath = path;
    return true;
}

int main()
{
    initConsole();                  // B 的 ui：切换控制台到 UTF-8

    Node* head = initList();        // A 的 list：空表
    std::string currentPath = "data/items.txt";

    // 启动时让用户选择初始数据文件（回车用默认路径）
    std::string path = promptDataPath();
    if (path.empty()) path = "data/items.txt";
    loadFromPath(head, path, currentPath);
    pause();                        // B 的 ui：等用户按回车再进菜单

    while (true)
    {
        showMainMenu();             // B 的 ui
        int choice = readChoice();

        if (choice == 0)
        {
            std::cout << "\n是否保存数据？(y/n): ";
            std::string answer;
            std::getline(std::cin, answer);

            if (!answer.empty() && (answer[0] == 'y' || answer[0] == 'Y'))
            {
                int saved = 0;
                std::string err;
                saveItemsToFile(head, currentPath, saved, &err);
            }

            freeList(head);
            head = nullptr;
            std::cout << "感谢使用，再见！\n";
            break;
        }

        switch (choice)
        {
        case 1:
        {
            std::string newPath = promptDataPath();
            if (newPath.empty()) newPath = "data/items.txt";
            loadFromPath(head, newPath, currentPath);
            pause();
            break;
        }
        case 2:
            printAll(head);         // B 的 ui
            pause();
            break;
        case 3:
            std::cout << "\n[待接入] 查询模块（C）尚未合并。\n";
            pause();
            break;
        case 4:
            std::cout << "\n[待接入] 新增模块（D 的 crud）尚未合并。\n";
            pause();
            break;
        case 5:
            std::cout << "\n[待接入] 删除模块（D 的 crud）尚未合并。\n";
            pause();
            break;
        case 6:
            std::cout << "\n[待接入] 修改模块（D 的 crud）尚未合并。\n";
            pause();
            break;
        case 7:
            std::cout << "\n[待接入] 排序模块（C）尚未合并。\n";
            pause();
            break;
        case 8:
            std::cout << "\n[待接入] 统计模块（C）尚未合并。\n";
            pause();
            break;
        case 9:
            std::cout << "\n[待接入] 状态管理模块（D）尚未合并。\n";
            pause();
            break;
        case 10:
            std::cout << "\n[待接入] 预算助手（D）尚未合并。\n";
            pause();
            break;
        case 11:
        {
            int saved = 0;
            std::string err;
            saveItemsToFile(head, currentPath, saved, &err);  // B 的 fileio
            pause();
            break;
        }
        default:
            std::cout << "\n输入有误，请重新选择。\n";
            break;
        }
    }

    return 0;
}
