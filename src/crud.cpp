#include "crud.h"

#include <iostream>
#include <string>

#include "input.h"
#include "list.h"
#include "ui.h"

// 显示修改字段子菜单（只打印，不读取输入）。
static void showUpdateMenu()
{
    std::cout << "请选择要修改的字段：\n"
              << " 1. 名称\n"
              << " 2. 类别\n"
              << " 3. 价格\n"
              << " 4. 卖家\n"
              << " 5. 成色\n"
              << " 6. 上架日期\n"
              << " 0. 返回\n";
}

// 新增物品：重复编号重输，全部字段校验通过后追加到表尾。
// 参数 head：当前表头。返回：新的表头（空表时返回新结点）。
Node* addItem(Node* head)
{
    while (true)
    {
        int id = readInt("请输入物品编号：", MIN_ID, MAX_ID);

        if (findById(head, id) != nullptr)
        {
            std::cout << "编号" << id << "已存在，请重新输入编号。\n";
            continue;
        }

        Item item;
        item.id = id;
        item.name = readNonEmpty("请输入物品名称：");
        item.category = readCategory("请输入类别");
        item.price = readPrice("请输入价格（元）：");
        item.seller = readNonEmpty("请输入卖家昵称：");
        item.condition = readCondition();
        item.date = readDate("请输入上架日期");
        item.status = ON_SALE;
        item.next = nullptr;

        head = appendNode(head, item);
        std::cout << "新增成功！编号：" << id << "\n";
        return head;
    }
}

// 删除物品：查找后显示并确认，调用 A 的 deleteNodeById 删除并释放结点。
// 参数 head：当前表头。返回：新的表头；取消或未找到时原表不变。
Node* deleteItem(Node* head)
{
    if (head == nullptr)
    {
        std::cout << "当前没有物品。\n";
        return head;
    }

    int id = readInt("请输入要删除的物品编号：", MIN_ID, MAX_ID);
    Node* target = findById(head, id);
    if (target == nullptr)
    {
        std::cout << "未找到编号为" << id << "的物品，删除失败。\n";
        return head;
    }

    printItem(target);
    if (!confirm("确认删除编号" + std::to_string(id) + "的物品吗？"))
    {
        std::cout << "已取消删除。\n";
        return head;
    }

    bool removed = false;
    head = deleteNodeById(head, id, removed);

    if (removed)
    {
        std::cout << "删除成功！已删除编号" << id << "。\n";
    }
    else
    {
        std::cout << "未找到编号为" << id << "的物品，删除失败。\n";
    }

    return head;
}

// 修改物品：按编号查找，修改名称/类别/价格/卖家/成色/上架日期中的一个字段。
// 参数 head：当前表头。返回：原表头（修改不改变表头）。
Node* updateItem(Node* head)
{
    if (head == nullptr)
    {
        std::cout << "当前没有物品。\n";
        return head;
    }

    int id = readInt("请输入要修改的物品编号：", MIN_ID, MAX_ID);
    Node* target = findById(head, id);
    if (target == nullptr)
    {
        std::cout << "未找到编号为" << id << "的物品，修改失败。\n";
        return head;
    }

    printItem(target);
    showUpdateMenu();

    int field = readInt("请输入选项：", 0, 6);
    if (field == 0)
    {
        std::cout << "已取消修改。\n";
        return head;
    }

    switch (field)
    {
    case 1:
        target->name = readNonEmpty("请输入新的名称：");
        break;
    case 2:
        target->category = readCategory("请输入类别");
        break;
    case 3:
        target->price = readPrice("请输入新的价格（元）：");
        break;
    case 4:
        target->seller = readNonEmpty("请输入新的卖家昵称：");
        break;
    case 5:
        target->condition = readCondition();
        break;
    case 6:
        target->date = readDate("请输入上架日期");
        break;
    default:
        break;
    }

    std::cout << "修改成功！修改后的信息：\n";
    printItem(target);
    return head;
}
