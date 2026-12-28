#include <iostream>
#include <string>

#include "item.h"
#include "list.h"
#include "fileio.h"
#include "ui.h"
#include "input.h"
#include "query.h"
#include "sort.h"
#include "stats.h"
#include "crud.h"
#include "status.h"
#include "recommend.h"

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

static void runQueryMenu(Node* head)
{
    while (true)
    {
        showQueryMenu();
        int choice = readInt("请输入查询选项", 0, 10);
        std::cout << std::endl;

        switch (choice)
        {
        case 0:
            return;
        case 1:
        {
            int id = readInt("请输入要查询的物品编号", MIN_ID, MAX_ID);
            queryById(head, id);
            break;
        }
        case 2:
        {
            std::string keyword = readNonEmpty("请输入名称关键词（支持模糊匹配）", 50, true);
            queryByName(head, keyword);
            break;
        }
        case 3:
        {
            std::string category = readCategory("请输入要查询的类别");
            queryByCategory(head, category);
            break;
        }
        case 4:
        {
            int status = readInt("请输入要查询的状态（0=在售，1=已预订，2=已售出）", 0, 2);
            queryByStatus(head, status);
            break;
        }
        case 5:
        {
            double low = 0.0;
            double high = 0.0;
            while (true)
            {
                low = readPrice("请输入价格下限（元）");
                high = readPrice("请输入价格上限（元）");
                if (low <= high) break;
                std::cout << "价格下限不能大于上限，请重新输入。\n";
            }
            queryByPriceRange(head, low, high);
            break;
        }
        case 6:
        {
            double price = readPrice("请输入要查询的精确价格（元）");
            queryByPrice(head, price);
            break;
        }
        case 7:
        {
            std::string seller = readNonEmpty("请输入要查询的卖家昵称", 50, true);
            queryBySeller(head, seller);
            break;
        }
        case 8:
        {
            std::string condition = readCondition("请输入要查询的成色");
            queryByCondition(head, condition);
            break;
        }
        case 9:
        {
            std::string date = readDate("请输入要查询的上架日期");
            queryByDate(head, date);
            break;
        }
        case 10:
            queryAll(head);
            break;
        default:
            break;
        }
        pause();
    }
}

static Node* runSortMenu(Node* head)
{
    while (true)
    {
        showSortMenu();
        int choice = readInt("请输入排序选项", 0, 5);
        std::cout << std::endl;

        switch (choice)
        {
        case 0:
            return head;
        case 1:
            // 排序后核对结点数：界面会打印"排序前 X 个结点，排序后 X 个结点，一致"
            head = sortAndCheck(head, [](Node* h) { return sortByPrice(h, true); },
                                "价格从低到高");
            printAll(head);
            pause();
            break;
        case 2:
            head = sortAndCheck(head, [](Node* h) { return sortByPrice(h, false); },
                                "价格从高到低");
            printAll(head);
            pause();
            break;
        case 3:
            head = sortAndCheck(head, [](Node* h) { return sortById(h); },
                                "编号从小到大");
            printAll(head);
            pause();
            break;
        case 4:
            head = sortAndCheck(head, [](Node* h) { return sortByDate(h, false); },
                                "上架日期从早到晚");
            printAll(head);
            pause();
            break;
        case 5:
            head = sortAndCheck(head, [](Node* h) { return sortByDate(h, true); },
                                "上架日期从新到旧");
            printAll(head);
            pause();
            break;
        default:
            break;
        }
    }
}

static Node* runStatusMenu(Node* head)
{
    while (true)
    {
        showStatusMenu();
        int choice = readInt("请输入状态操作选项", 0, 4);
        std::cout << std::endl;

        switch (choice)
        {
        case 0:
            return head;
        case 1:
            head = reserveItem(head);
            break;
        case 2:
            head = cancelReserve(head);
            break;
        case 3:
            head = dealItem(head);
            break;
        case 4:
            head = relistItem(head);
            break;
        default:
            break;
        }
        pause();
    }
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
        int choice = readInt("请输入操作编号", 0, 11);

        if (choice == 0)
        {
            if (confirm("是否保存数据？"))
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
            runQueryMenu(head);
            break;
        case 4:
            head = addItem(head);
            pause();
            break;
        case 5:
            head = deleteItem(head);
            pause();
            break;
        case 6:
            head = updateItem(head);
            pause();
            break;
        case 7:
            head = runSortMenu(head);
            break;
        case 8:
            showStatistics(head);
            pause();
            break;
        case 9:
            head = runStatusMenu(head);
            break;
        case 10:
            recommendByBudget(head);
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
