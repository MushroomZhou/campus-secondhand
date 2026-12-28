// test_module_c.cpp
// 成员C：查询 / 排序 / 统计模块的自测程序（对应方案 10.2 测试用例表、10.3 清单的 T08—T14、
// T26—T29、T31、T32、T35，并补充 C 自己模块的 C-36—C-45 共 10 条）。
// 编译（在项目根目录，与 src 一起）：
//   g++ -std=c++17 -Iinclude -Itests src/*.cpp tests/test_module_c.cpp -o build/test_module_c
// 说明：本程序在内存里构造附录A的20条样例数据，不依赖 B 的文件模块；
//       失败项用计数收集、不中断，跑完打印 RESULT 行（fail=0 才算全部通过）。
#include <iostream>
#include <string>

#include "item.h"
#include "list.h"
#include "query.h"
#include "sort.h"
#include "stats.h"

namespace {

int g_pass = 0;
int g_fail = 0;

struct Row { int id; const char* name; const char* category; double price; const char* seller;
             const char* cond; int status; const char* date; };

// 附录A：20条样例数据
const Row kRows[20] = {
    {1001, "高等数学同济第七版", "教材", 25.50, "小李", "九成新", 0, "2026-03-01"},
    {1002, "线性代数同济第六版", "教材", 18.00, "小王", "八成新", 0, "2026-03-02"},
    {1003, "大学英语四级真题",   "教材", 12.80, "小张", "九成新", 1, "2026-03-03"},
    {1004, "二手自行车",         "运动", 150.00,"小陈", "八成新", 0, "2026-03-04"},
    {1005, "篮球",               "运动", 45.00, "小刘", "九成新", 0, "2026-03-05"},
    {1006, "蓝牙耳机",           "数码", 80.00, "小赵", "九成新", 2, "2026-03-06"},
    {1007, "机械键盘",           "数码", 120.00,"小周", "八成新", 0, "2026-03-07"},
    {1008, "台灯",               "生活", 30.00, "小吴", "九成新", 0, "2026-03-08"},
    {1009, "收纳箱",             "生活", 15.00, "小郑", "七成新及以下", 1, "2026-03-09"},
    {1010, "计算器",             "数码", 35.00, "小孙", "九成新", 0, "2026-03-10"},
    {1011, "羽毛球拍",           "运动", 60.00, "小钱", "八成新", 0, "2026-03-11"},
    {1012, "考研英语词汇",       "教材", 20.00, "小冯", "九成新", 2, "2026-03-12"},
    {1013, "C++程序设计教材",    "教材", 28.00, "小陈", "八成新", 0, "2026-03-13"},
    {1014, "风扇",               "生活", 25.00, "小褚", "九成新", 0, "2026-03-14"},
    {1015, "鼠标",               "数码", 20.00, "小卫", "七成新及以下", 0, "2026-03-15"},
    {1016, "哑铃",               "运动", 50.00, "小蒋", "九成新", 1, "2026-03-16"},
    {1017, "床上小桌板",         "生活", 18.00, "小沈", "八成新", 0, "2026-03-17"},
    {1018, "英语听力耳机",       "数码", 15.00, "小韩", "九成新", 0, "2026-03-18"},
    {1019, "高等数学辅导书",     "教材", 10.00, "小杨", "八成新", 0, "2026-03-19"},
    {1020, "瑜伽垫",             "运动", 22.00, "小朱", "九成新", 0, "2026-03-20"}
};

void check(bool ok, const char* code, const std::string& desc)
{
    if (ok) { ++g_pass; std::cout << "[PASS] " << code << "  " << desc << std::endl; }
    else    { ++g_fail; std::cout << "[FAIL] " << code << "  " << desc << std::endl; }
}

Node* buildSample()
{
    Node* head = nullptr;
    for (int i = 0; i < 20; ++i) {
        Item it;
        it.id = kRows[i].id;
        it.name = kRows[i].name;
        it.category = kRows[i].category;
        it.price = kRows[i].price;
        it.seller = kRows[i].seller;
        it.condition = kRows[i].cond;
        it.status = kRows[i].status;
        it.date = kRows[i].date;
        it.next = nullptr;
        head = appendNode(head, it);
    }
    return head;
}

int idsOf(Node* head, int* buf, int cap)
{
    int n = 0;
    for (Node* p = head; p != nullptr && n < cap; p = p->next) buf[n++] = p->id;
    return n;
}

bool sameIds(const int* a, const int* b, int n)
{
    for (int i = 0; i < n; ++i) if (a[i] != b[i]) return false;
    return true;
}

Node* buildOne(int id, double price, const std::string& category, int status)
{
    Item it;
    it.id = id; it.name = "test"; it.category = category; it.price = price;
    it.seller = "test"; it.condition = "九成新"; it.status = status; it.date = "2026-03-01";
    it.next = nullptr;
    return appendNode(nullptr, it);
}

} // namespace

int main()
{
    std::cout << "========== 模块C自测（查询 / 排序 / 统计） ==========" << std::endl;

    // ---------- 查询 ----------
    Node* head = buildSample();
    check(countById(head, 1001) == 1,  "T08", "按编号查1001（存在）：命中1条");
    check(countById(head, 9999) == 0,  "T09", "按编号查9999（不存在）：0条，打印走“未找到”");
    check(countByName(head, "数学") == 2, "T10", "按名称部分匹配“数学”：1001、1019 共2条");
    check(countByCategory(head, "数码") == 5 && countByCategory(head, "其他") == 0,
          "T11", "按类别查“数码”5条 / “其他”0条");
    check(countByStatus(head, 1) == 3, "T12", "按状态查1（已预订）：1003、1009、1016 共3条");
    check(countByPriceRange(head, 20, 50) == 10, "T13", "价格区间20—50（闭区间，含边界）：10条");
    Node* empty = nullptr;
    check(countAll(empty) == 0, "T14a", "空链表计数0");
    queryAll(empty);
    check(true, "T14b", "空链表 queryAll / showStatistics 不崩溃");
    showStatistics(empty);
    check(countAll(head) == 20, "C-46", "样例数据加载后共20条");

    // ---------- 排序 ----------
    int beforeIds[64]; int beforeIdsLen = idsOf(head, beforeIds, 64);

    head = sortByPrice(head, true);
    check(isSortedByPrice(head, true) && head->id == 1019 && getLength(head) == 20,
          "T26", "按价格升序：首条10.00(1019)，链表有序，共20条");
    Node* tail = head; while (tail->next != nullptr) tail = tail->next;
    check(tail->id == 1004 && tail->next == nullptr, "C-47", "升序末条150.00(1004)，尾指针为空未断链");
    head = sortByPrice(head, false);
    check(isSortedByPrice(head, false) && head->id == 1004 && getLength(head) == 20,
          "T27", "按价格降序：首条150.00(1004)，不丢结点");
    head = sortById(head);
    check(isSortedById(head), "T28", "按编号升序：1001—1020 有序");
    head = sortByDate(head, true);
    check(isSortedByDate(head, true) && head->id == 1020, "C-48", "按日期最新在前：首条2026-03-20(1020)");
    head = sortByDate(head, false);
    check(isSortedByDate(head, false) && head->id == 1001, "C-49", "按日期最早在前：首条2026-03-01(1001)");

    // ---------- 排序前后节点数核对（T35） ----------
    struct SortCase { const char* name; int before; Node* after; };
    head = sortById(head);                       // 归一到编号序，便于复现
    int lenB = getLength(head);
    Node* s1 = sortByPrice(head, true);
    SortCheckResult r1 = checkAfterSort(lenB, s1);
    std::cout << formatSortCheck(r1) << std::endl;
    check(r1.passed, "T35a", "按价格升序：排序前后结点数一致、无环、无重复");
    Node* s2 = sortByPrice(s1, false);
    SortCheckResult r2 = checkAfterSort(lenB, s2);
    std::cout << formatSortCheck(r2) << std::endl;
    check(r2.passed, "T35b", "按价格降序：核对通过");
    Node* s3 = sortById(s2);
    SortCheckResult r3 = checkAfterSort(lenB, s3);
    check(r3.passed, "T35c", "按编号升序：核对通过");
    Node* s4 = sortByDate(s3, true);
    SortCheckResult r4 = checkAfterSort(lenB, s4);
    check(r4.passed, "T35d", "按日期排序：核对通过");
    head = s4;

    // 排序不改变结点集合（编号求和 + 平方和 + 价格总分一致）
    long long sumA = 0, sumB = 0, sqA = 0, sqB = 0, centA = 0, centB = 0;
    int afterIds[64]; int afterIdsLen = idsOf(head, afterIds, 64);
    for (int i = 0; i < beforeIdsLen; ++i) { sumA += beforeIds[i]; sqA += 1LL * beforeIds[i] * beforeIds[i]; }
    for (int i = 0; i < afterIdsLen; ++i) { sumB += afterIds[i]; sqB += 1LL * afterIds[i] * afterIds[i]; }
    Node* origin = buildSample();
    for (Node* p = origin; p != nullptr; p = p->next) centA += priceToCents(p->price);
    for (Node* p = head; p != nullptr; p = p->next) centB += priceToCents(p->price);
    freeList(origin);
    check(sumA == sumB && sqA == sqB && centA == centB && beforeIdsLen == afterIdsLen,
          "C-50", "排序前后结点集合完全一致（计数/编号多重集/价格总分均相等）");

    // 稳定性：相同价格保持原顺序
    Node* stability = buildSample();
    stability = sortByPrice(stability, true);
    int order[64]; int orderLen = idsOf(stability, order, 64);
    int pos1012 = -1, pos1015 = -1, pos1002 = -1, pos1017 = -1;
    for (int i = 0; i < orderLen; ++i) {
        if (order[i] == 1012) pos1012 = i;
        if (order[i] == 1015) pos1015 = i;
        if (order[i] == 1002) pos1002 = i;
        if (order[i] == 1017) pos1017 = i;
    }
    check(pos1012 >= 0 && pos1012 < pos1015 && pos1002 < pos1017,
          "C-36", "相同价格（20.00 的 1012/1015、18.00 的 1002/1017）保持原先后顺序——插入排序稳定");
    freeList(stability);

    // 空表 / 单结点
    check(sortByPrice(empty, true) == nullptr, "C-38a", "空表排序返回 nullptr，不崩溃");
    Node* solo = buildOne(2001, 9.90, "其他", 0);
    int soloLen = getLength(solo);
    Node* soloSorted = sortByPrice(solo, true);
    SortCheckResult rs = checkAfterSort(soloLen, soloSorted);
    check(rs.passed && getLength(soloSorted) == 1, "C-38b", "单结点排序：仍是1个结点，核对通过");
    freeList(soloSorted);

    // 判环自检：先确认正常链表无环，再造一个环确认能被抓到
    check(!hasCycle(head), "C-40a", "正常链表判环结果为“无环”");
    Node* n1 = buildOne(3001, 1.00, "其他", 0);
    Node* n2 = buildOne(3002, 2.00, "其他", 0);
    n1->next = n2; n2->next = n1;                 // 人为造环（仅用于验证检测函数）
    bool caught = hasCycle(n1);
    n2->next = nullptr; freeList(n1);              // 拆环后再释放，避免重复释放
    check(caught, "C-40b", "人为造环后 hasCycle 能检出，可守住“排序后成环”这类bug");

    // 浮点容差
    check(!priceLess(39.97, 39.9700000001), "C-37", "价格比较带1e-9容差：39.97 与 39.9700000001 视为相等");
    check(priceLess(10.00, 150.00), "C-51", "价格比较正常：10.00 小于 150.00");

    // 参数非法（失败路径）
    check(countByPriceRange(head, 50, 20) == -1, "C-44a", "价格区间下限大于上限：返回-1，查询提示区间不合法");
    check(countByStatus(head, 5) == -1, "C-44b", "状态越界（5）：返回-1");
    check(countByName(head, "") == -1, "C-44c", "名称关键词为空：返回-1");
    check(countByPriceRange(head, 10, 10) == 1 && countByPriceRange(head, 150, 150) == 1,
          "C-43", "区间上下限相等时命中1条（10.00 / 150.00 各1条）");

    // ---------- 统计 ----------
    StatsSummary st;
    bool okStats = collectStats(head, st);
    check(okStats && st.total == 20, "T29a", "统计总数=20");
    check(st.statusCount[ON_SALE] == 15 && st.statusCount[RESERVED] == 3 && st.statusCount[SOLD] == 2,
          "T29b", "状态数量 15 / 3 / 2");
    check(st.categoryCount[0] == 6 && st.categoryCount[1] == 5 && st.categoryCount[2] == 4
          && st.categoryCount[3] == 5 && st.categoryCount[4] == 0, "T29c", "类别数量 教材6/数码5/生活4/运动5/其他0");
    check(st.categoryPrice[0] == 114.30 && st.categoryPrice[1] == 270.00
          && st.categoryPrice[2] == 88.00 && st.categoryPrice[3] == 327.00
          && st.categoryPrice[4] == 0.00, "T29d", "类别总价 114.30 / 270.00 / 88.00 / 327.00 / 0.00");
    check(st.totalPrice == 799.30, "T29e", "全部物品总价 799.30");
    check(st.onSalePrice == 621.50, "T29f", "在售物品总价 621.50");
    check(st.avgPrice == 39.97, "T29g", "全部物品均价按整数分四舍五入为 39.97（不是39.96）");
    check(st.onSaleAvgPrice == 41.43, "T29h", "在售物品均价 41.43");
    check(st.maxPrice == 150.00 && st.maxId == 1004, "T29i", "最高价 150.00 / 编号1004");
    check(st.minPrice == 10.00 && st.minId == 1019, "T29j", "最低价 10.00 / 编号1019");
    check(averageCentsRounded(79930, 20) == 3997, "C-42", "整数分均价函数：79930分/20 -> 3997分");
    check(!collectStats(empty, st) && st.empty, "C-41", "空表统计返回 false，只置 empty 标记");
    showStatistics(head);

    // ---------- 支持D：预算助手（临时链表 + 复用排序模块） ----------
    int mainIdsBefore[64]; int mainIdsBeforeLen = idsOf(head, mainIdsBefore, 64);
    Node* temp = filterToNewList(head, ON_SALE, "数码", 100.00);
    check(getLength(temp) == 3, "T31a", "预算100/数码/在售 命中3条（排除已售出1006、超预算1007）");
    temp = sortByPrice(temp, true);               // 复用C的排序模块，不改动主链表
    int tempIds[16]; int tempIdsLen = idsOf(temp, tempIds, 16);
    check(tempIdsLen == 3 && tempIds[0] == 1018 && tempIds[1] == 1015 && tempIds[2] == 1010,
          "T31b", "临时链表升序后TopN为 1018(15.00) / 1015(20.00) / 1010(35.00)");
    int mainIdsAfter[64]; int mainIdsAfterLen = idsOf(head, mainIdsAfter, 64);
    check(mainIdsBeforeLen == mainIdsAfterLen && sameIds(mainIdsBefore, mainIdsAfter, mainIdsBeforeLen),
          "T31c", "推荐全程主链表顺序与结点完全未被改动");
    freeList(temp);

    Node* temp2 = filterToNewList(head, ON_SALE, "其他", 5000.00);
    check(temp2 == nullptr, "T32a", "无匹配条件时筛选返回空表，D侧据此输出“未找到符合条件的物品”");
    Node* temp3 = filterToNewList(head, -1, "", -1);
    check(getLength(temp3) == 20, "C-52", "不限状态/类别/预算时筛选出全部20条（临时链表独立）");
    freeList(temp3);
    Node* temp4 = filterToNewList(head, ON_SALE, "", 100.00);
    check(getLength(temp4) == 13, "C-53", "不限类别、预算100的在售物品13条（排除150元自行车与120元键盘）");
    freeList(temp4);

    // ---------- 收尾 ----------
    int finalLen = getLength(head);
    freeList(head);
    check(finalLen == 20, "C-54", "全程结束后主链表仍是20条，释放无异常");

    std::cout << "====================================================" << std::endl;
    std::cout << "RESULT pass=" << g_pass << " fail=" << g_fail << std::endl;
    return g_fail == 0 ? 0 : 1;
}
