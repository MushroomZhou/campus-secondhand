#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

#include "crud.h"
#include "fileio.h"
#include "list.h"
#include "ui.h"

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

// 临时接管 cin/cout，用字符串模拟用户输入，并吞掉交互提示。
class StreamGuard
{
public:
    explicit StreamGuard(const std::string& input)
        : in(input),
          oldIn(std::cin.rdbuf(in.rdbuf())),
          oldOut(std::cout.rdbuf(out.rdbuf()))
    {
    }

    ~StreamGuard()
    {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
        std::cin.clear();
    }

private:
    std::istringstream in;
    std::ostringstream out;
    std::streambuf* oldIn;
    std::streambuf* oldOut;
};

static Node* loadFresh(const std::string& path)
{
    StreamGuard quiet("");  // 吞掉加载函数的提示，保留测试结果输出
    LoadStats stats;
    return loadItemsFromFile(path, stats);
}

static int countId(Node* head, int id)
{
    int count = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (p->id == id)
        {
            ++count;
        }
    }
    return count;
}

static int tailId(Node* head)
{
    if (head == nullptr)
    {
        return -1;
    }
    Node* p = head;
    while (p->next != nullptr)
    {
        p = p->next;
    }
    return p->id;
}

static int mainChecks()
{
    // D01：新增合法物品，状态固定为在售并尾插。
    {
        Node* head = loadFresh("data/items.txt");
        check(getLength(head) == 20, "D01 前置：读取 20 条");
        {
            StreamGuard input("1021\n二手显示器\n数码\n240.00\n小周\n九成新\n2026-03-21\n");
            head = addItem(head);
        }
        Node* added = findById(head, 1021);
        check(added != nullptr && added->status == ON_SALE,
              "D01 新记录状态为在售");
        check(getLength(head) == 21, "D01 新增后长度为 21");
        check(tailId(head) == 1021, "D01 新记录位于表尾");
        check(countId(head, 1021) == 1, "D01 新增记录不重复");
        freeList(head);
    }

    // D02：重复编号必须重输，不能产生第二个相同编号。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("1001\n1021\n备用台灯\n生活\n30.00\n小吴\n九成新\n2026-03-21\n");
            head = addItem(head);
        }
        check(getLength(head) == 21, "D02 重复编号后只新增 1 条");
        check(countId(head, 1001) == 1, "D02 原有 1001 未被破坏");
        check(countId(head, 1021) == 1, "D02 最终新增 1021");
        freeList(head);
    }

    // D03：空名称、含英文逗号名称和非法价格都必须重输，不能留下半成品。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("1021\n\n台灯,备用\n备用台灯\n生活\nabc\n-1\n0\n30.00\n小吴\n九成新\n2026-03-21\n");
            head = addItem(head);
        }
        Node* added = findById(head, 1021);
        check(added != nullptr && added->name == "备用台灯",
              "D03 非法名称输入后可重输为合法值");
        check(added != nullptr && std::fabs(added->price - 30.00) < 1e-6,
              "D03 非法价格输入后可重输为合法值");
        check(getLength(head) == 21, "D03 校验通过后只新增 1 条");
        freeList(head);
    }

    // D04：删除确认取消；再次确认后删除表头并更新 head。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("1001\nn\n");
            head = deleteItem(head);
        }
        check(getLength(head) == 20 && head != nullptr && head->id == 1001,
              "D04 取消删除后表不变");

        {
            StreamGuard input("1001\ny\n");
            head = deleteItem(head);
        }
        check(getLength(head) == 19, "D04 删除表头后长度为 19");
        check(head != nullptr && head->id == 1002, "D04 删除表头后 head 变为 1002");
        check(findById(head, 1001) == nullptr, "D04 被删表头已不存在");
        freeList(head);
    }

    // D05：删除中间结点与表尾结点。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("1010\ny\n");
            head = deleteItem(head);
        }
        {
            StreamGuard input("1020\ny\n");
            head = deleteItem(head);
        }
        check(getLength(head) == 18, "D05 删除中间和表尾后长度为 18");
        check(findById(head, 1010) == nullptr && findById(head, 1020) == nullptr,
              "D05 1010 与 1020 已删除");
        check(head != nullptr && head->id == 1001, "D05 删除中间/表尾后表头仍为 1001");
        check(tailId(head) == 1019, "D05 删除表尾后新表尾为 1019");
        freeList(head);
    }

    // D06：删除不存在的编号。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("9999\n");
            head = deleteItem(head);
        }
        check(getLength(head) == 20, "D06 未找到时条数不变");
        check(head != nullptr && head->id == 1001, "D06 未找到时表头不变");
        freeList(head);
    }

    // D07：删除唯一结点；空表再删除不崩溃。
    {
        Node* head = loadFresh("tests/data/one_item.txt");
        check(getLength(head) == 1, "D07 前置：单结点测试文件");
        {
            StreamGuard input("2001\ny\n");
            head = deleteItem(head);
        }
        check(head == nullptr && getLength(head) == 0, "D07 删除唯一结点后为空表");

        {
            StreamGuard input("");
            head = deleteItem(head);
        }
        check(head == nullptr, "D07 空表删除不崩溃");
        freeList(head);
    }

    // D08：修改价格和名称，编号/状态保持不变。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("1002\n3\n19.90\n");
            head = updateItem(head);
        }
        {
            StreamGuard input("1002\n1\n线性代数同济第七版（修订）\n");
            head = updateItem(head);
        }
        Node* p = findById(head, 1002);
        check(p != nullptr && std::fabs(p->price - 19.90) < 1e-6,
              "D08 价格修改成功");
        check(p != nullptr && p->name == "线性代数同济第七版（修订）",
              "D08 名称修改成功");
        check(p != nullptr && p->status == SOLD, "D08 修改后状态保持为 2");
        check(getLength(head) == 20, "D08 修改后条数不变");
        freeList(head);
    }

    // D09：修改未找到、非法字段、取消；编号/状态不可改。
    {
        Node* head = loadFresh("data/items.txt");
        {
            StreamGuard input("9999\n");
            head = updateItem(head);
        }
        check(getLength(head) == 20, "D09 修改未找到时条数不变");

        {
            StreamGuard input("1002\n9\n0\n");
            head = updateItem(head);
        }
        Node* p = findById(head, 1002);
        check(p != nullptr && p->name == "线性代数（第六版）" && p->status == SOLD,
              "D09 非法字段后取消，数据不变");
        freeList(head);
    }

    return 0;
}

int main()
{
    initConsole();
    mainChecks();
    std::cout << "\n通过 " << g_pass << " 项，失败 " << g_fail << " 项。\n";
    return g_fail == 0 ? 0 : 1;
}
