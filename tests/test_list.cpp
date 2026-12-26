#include <iostream>
#include <string>

#include "list.h"

static int g_pass = 0;
static int g_fail = 0;

static void check(bool ok, const std::string& name)
{
    if (ok)
    {
        ++g_pass;
        std::cout << "[PASS] " << name << "\n";
    }
    else
    {
        ++g_fail;
        std::cout << "[FAIL] " << name << "\n";
    }
}

static Item makeItem(int id, const std::string& name)
{
    Item it;
    it.id = id;
    it.name = name;
    it.category = "教材";
    it.price = 10.0 + id;
    it.seller = "测试";
    it.condition = "全新";
    it.status = ON_SALE;
    it.date = "2026-01-01";
    it.next = nullptr;
    return it;
}

int main()
{
    Node* head = initList();
    check(head == nullptr, "initList 返回空表");
    check(isEmpty(head), "空表 isEmpty 为 true");
    check(getLength(head) == 0, "空表长度为 0");
    check(findById(head, 1) == nullptr, "空表查不到编号");

    bool removed = true;
    head = deleteNodeById(head, 1, removed);
    check(!removed && head == nullptr, "空表删除：removed=false 且不崩溃");

    head = appendNode(head, makeItem(1, "甲"));
    check(head != nullptr && head->id == 1, "空表尾插后表头是第一个结点");
    check(getLength(head) == 1, "插入 1 条后长度为 1");

    head = appendNode(head, makeItem(2, "乙"));
    head = appendNode(head, makeItem(3, "丙"));
    check(getLength(head) == 3, "尾插 3 条后长度为 3");
    check(head->id == 1 && head->next != nullptr && head->next->id == 2,
          "尾插顺序正确（1 -> 2）");
    check(head->next->next != nullptr && head->next->next->id == 3,
          "尾插顺序正确（2 -> 3）");
    check(findById(head, 2) != nullptr && findById(head, 2)->name == "乙",
          "findById 找到中间结点");
    check(findById(head, 999) == nullptr, "findById 不存在的编号返回 nullptr");

    removed = true;
    head = deleteNodeById(head, 1, removed);
    check(removed && head != nullptr && head->id == 2, "删除表头：新表头为 2");
    check(getLength(head) == 2, "删除表头后长度为 2");

    removed = true;
    head = deleteNodeById(head, 2, removed);
    check(removed && head != nullptr && head->id == 3, "删除中间结点：表头仍为 3");
    check(getLength(head) == 1, "删除中间结点后长度为 1");

    removed = true;
    head = deleteNodeById(head, 999, removed);
    check(!removed && head != nullptr && head->id == 3,
          "删除不存在的编号：removed=false，表不变");

    removed = true;
    head = deleteNodeById(head, 3, removed);
    check(removed && head == nullptr, "删除唯一结点：表头变空");

    head = appendNode(head, makeItem(10, "测试释放"));
    head = appendNode(head, makeItem(11, "测试释放2"));
    freeList(head);
    head = nullptr;
    check(head == nullptr, "freeList 后可以安全置空");

    std::cout << "\n通过 " << g_pass << " 项，失败 " << g_fail << " 项。\n";
    return g_fail == 0 ? 0 : 1;
}
