#include <iostream>
#include <sstream>
#include <string>

#include "fileio.h"
#include "list.h"
#include "recommend.h"
#include "status.h"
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

// 接管 cin/cout，用字符串模拟用户输入，并保留程序输出供断言。
class CaptureGuard
{
public:
    explicit CaptureGuard(const std::string& input)
        : in(input),
          oldIn(std::cin.rdbuf(in.rdbuf())),
          oldOut(std::cout.rdbuf(out.rdbuf()))
    {
    }

    ~CaptureGuard()
    {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
        std::cin.clear();
    }

    std::string output() const
    {
        return out.str();
    }

private:
    std::istringstream in;
    std::ostringstream out;
    std::streambuf* oldIn;
    std::streambuf* oldOut;
};

static Node* loadFresh(const std::string& path)
{
    CaptureGuard quiet("");
    LoadStats stats;
    return loadItemsFromFile(path, stats);
}

static std::string orderOf(Node* head)
{
    std::ostringstream os;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        os << p->id << ',';
    }
    return os.str();
}

template <typename Fn>
static std::string runStatus(Node*& head, const std::string& input, Fn fn)
{
    CaptureGuard guard(input);
    head = fn(head);
    return guard.output();
}

static std::string runRecommend(Node* head, const std::string& input)
{
    CaptureGuard guard(input);
    recommendByBudget(head);
    return guard.output();
}

static bool inOrder(const std::string& text, const std::string& a,
                    const std::string& b, const std::string& c)
{
    std::size_t pa = text.find(a);
    std::size_t pb = text.find(b);
    std::size_t pc = text.find(c);
    return pa != std::string::npos && pb != std::string::npos &&
           pc != std::string::npos && pa < pb && pb < pc;
}

static bool inOrder4(const std::string& text, const std::string& a,
                     const std::string& b, const std::string& c,
                     const std::string& d)
{
    std::size_t pa = text.find(a);
    std::size_t pb = text.find(b);
    std::size_t pc = text.find(c);
    std::size_t pd = text.find(d);
    return pa != std::string::npos && pb != std::string::npos &&
           pc != std::string::npos && pd != std::string::npos &&
           pa < pb && pb < pc && pc < pd;
}

static int mainChecks()
{
    // D10：合法流转全路径。
    {
        Node* head = loadFresh("data/items.txt");
        std::string out;

        out = runStatus(head, "1001\n", [](Node* h) { return reserveItem(h); });
        check(out.find("预订成功") != std::string::npos &&
                  findById(head, 1001)->status == RESERVED,
              "D10 1001 在售 -> 已预订");

        out = runStatus(head, "1001\n", [](Node* h) { return cancelReserve(h); });
        check(out.find("取消成功") != std::string::npos &&
                  findById(head, 1001)->status == ON_SALE,
              "D10 1001 已预订 -> 在售");

        out = runStatus(head, "1001\n", [](Node* h) { return reserveItem(h); });
        check(out.find("预订成功") != std::string::npos &&
                  findById(head, 1001)->status == RESERVED,
              "D10 1001 再次预订");

        out = runStatus(head, "1001\n", [](Node* h) { return dealItem(h); });
        check(out.find("成交成功") != std::string::npos &&
                  findById(head, 1001)->status == SOLD,
              "D10 1001 已预订 -> 已售出");

        out = runStatus(head, "1004\n", [](Node* h) { return dealItem(h); });
        check(out.find("成交成功") != std::string::npos &&
                  findById(head, 1004)->status == SOLD,
              "D10 1004 在售 -> 已售出");

        out = runStatus(head, "1006\n", [](Node* h) { return relistItem(h); });
        check(out.find("重新上架成功") != std::string::npos &&
                  findById(head, 1006)->status == ON_SALE,
              "D10 1006 已售出 -> 在售");

        check(getLength(head) == 20, "D10 合法流转后结点数不变");
        freeList(head);
    }

    // D11：7 种非法组合 + 不存在编号，状态保持不变。
    {
        Node* head = loadFresh("data/items.txt");
        std::string out;

        out = runStatus(head, "1003\n", [](Node* h) { return reserveItem(h); });
        check(out.find("操作失败") != std::string::npos, "D11 已预订再预订被拒绝");

        out = runStatus(head, "1006\n", [](Node* h) { return reserveItem(h); });
        check(out.find("操作失败") != std::string::npos, "D11 已售出预订被拒绝");

        out = runStatus(head, "1001\n", [](Node* h) { return cancelReserve(h); });
        check(out.find("操作失败") != std::string::npos, "D11 在售取消预订被拒绝");

        out = runStatus(head, "1006\n", [](Node* h) { return cancelReserve(h); });
        check(out.find("操作失败") != std::string::npos, "D11 已售出取消预订被拒绝");

        out = runStatus(head, "1006\n", [](Node* h) { return dealItem(h); });
        check(out.find("操作失败") != std::string::npos, "D11 已售出成交被拒绝");

        out = runStatus(head, "1001\n", [](Node* h) { return relistItem(h); });
        check(out.find("操作失败") != std::string::npos, "D11 在售重新上架被拒绝");

        out = runStatus(head, "1003\n", [](Node* h) { return relistItem(h); });
        check(out.find("操作失败") != std::string::npos, "D11 已预订重新上架被拒绝");

        out = runStatus(head, "9999\n", [](Node* h) { return reserveItem(h); });
        check(out.find("未找到编号为9999的物品") != std::string::npos,
              "D11 不存在编号被拒绝");

        check(findById(head, 1001)->status == ON_SALE &&
                  findById(head, 1003)->status == RESERVED &&
                  findById(head, 1006)->status == SOLD,
              "D11 非法流转后原状态不变");
        check(getLength(head) == 20, "D11 非法流转后结点数不变");
        freeList(head);
    }

    // D11 补充：空表状态操作不崩溃。
    {
        Node* head = loadFresh("tests/data/empty.txt");
        std::string out = runStatus(head, "", [](Node* h) { return reserveItem(h); });
        check(head == nullptr && out.find("当前没有物品") != std::string::npos,
              "D11 空表状态操作提示且不崩溃");
        freeList(head);
    }

    // D12：正常推荐 100 / 数码 / N=3，主链表顺序不变。
    {
        Node* head = loadFresh("data/items.txt");
        std::string before = orderOf(head);
        std::string out = runRecommend(head, "100\ny\n数码\n3\n");

        check(out.find("已推荐3个") != std::string::npos, "D12 输出已推荐3个");
        check(inOrder(out, "1018", "1015", "1010"),
              "D12 结果按价格升序为 1018、1015、1010");
        check(out.find("1005") == std::string::npos &&
                  out.find("1007") == std::string::npos,
              "D12 第4名 1005 与超预算 1007 不出现");
        check(before == orderOf(head), "D12 主链表顺序不变");
        freeList(head);
    }

    // D13：无匹配、非法预算、N 越界、候选不足 N、类别过滤、空表。
    {
        Node* head = loadFresh("data/items.txt");
        std::string before = orderOf(head);

        std::string out = runRecommend(head, "1.00\nn\n3\n");
        check(out.find("未找到符合条件的物品") != std::string::npos,
              "D13 低预算无匹配");

        out = runRecommend(head, "-1\n0\n100\ny\n数码\n0\n6\n5\n");
        check(out.find("已推荐4个") != std::string::npos,
              "D13 非法预算/编号被重输，最终推荐4个");
        check(inOrder4(out, "1018", "1015", "1010", "1005"),
              "D13 4条结果按价格升序为 1018、1015、1010、1005");
        check(out.find("1007") == std::string::npos, "D13 超预算 1007 不出现");

        out = runRecommend(head, "100\ny\n其他\n5\n");
        check(out.find("未找到符合条件的物品") != std::string::npos,
              "D13 类别“其他”无匹配");

        for (int i = 0; i < 5; ++i)
        {
            out = runRecommend(head, "100\ny\n数码\n5\n");
        }
        check(out.find("已推荐4个") != std::string::npos,
              "D13 连续推荐仍输出4个");
        check(before == orderOf(head), "D13 连续推荐后主链表顺序不变");
        freeList(head);
    }

    // D13 补充：空表。
    {
        Node* head = loadFresh("tests/data/empty.txt");
        std::string out = runRecommend(head, "");
        check(head == nullptr && out.find("当前没有物品") != std::string::npos,
              "D13 空表预算助手提示且不崩溃");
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
