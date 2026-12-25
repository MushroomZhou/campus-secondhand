// ============================================================================
// test_stats.cpp -- stats 模块测试 (T4 统计功能, T5 空链表边界条件)
// ============================================================================
#include <tuple>
#include <string>
#include <vector>
#include <cmath>
#include "node.h"
#include "query.h"
#include "sort.h"
#include "stats.h"
#include "test_framework.h"

using namespace std;

// T4: 统计功能 -- 求和、平均值、最大/最小值
static void testStatsCore() {
    cout << "===== T4: 统计功能(求和、平均值、极值) =====" << endl;
    vector<tuple<int,string,string,double>> data = {
        {401, "课程A", "必修", 85.0},
        {402, "课程B", "必修", 92.5},
        {403, "课程C", "选修", 78.0},
        {404, "课程D", "选修", 88.0},
        {405, "课程E", "必修", 95.5}
    };
    Node* head = buildList(data);
    CHECK(countRecords(head) == 5, "countRecords() == 5");
    CHECK(countByCategory(head, "必修") == 3, "countByCategory('必修') == 3");
    CHECK(countByCategory(head, "选修") == 2, "countByCategory('选修') == 2");
    CHECK(fabs(sumValue(head) - 439.0) < 1e-9, "sumValue() == 439.0");
    CHECK(fabs(avgValue(head) - 87.8) < 1e-9, "avgValue() == 87.8");
    Node* mx = maxValue(head);
    CHECK(mx != nullptr && fabs(mx->value - 95.5) < 1e-9, "maxValue() 正确定位最大值");
    Node* mn = minValue(head);
    CHECK(mn != nullptr && fabs(mn->value - 78.0) < 1e-9, "minValue() 正确定位最小值");
    freeList(head);
    cout << endl;
}

// T5: 空链表边界条件
static void testEdgeCase() {
    cout << "===== T5: 空链表边界条件处理 =====" << endl;
    Node* head = nullptr;
    CHECK(queryById(head, 1) == nullptr, "空链表 queryById 返回 nullptr");
    CHECK(queryByName(head, "test") == nullptr, "空链表 queryByName 返回 nullptr");
    vector<Node*> r = queryByCategory(head, "电子");
    CHECK(r.empty(), "空链表 queryByCategory 返回空 vector");
    CHECK(countRecords(head) == 0, "空链表 countRecords() == 0");
    CHECK(fabs(sumValue(head)) < 1e-9, "空链表 sumValue() == 0");
    CHECK(fabs(avgValue(head)) < 1e-9, "空链表 avgValue() == 0(不除零崩溃)");
    CHECK(maxValue(head) == nullptr, "空链表 maxValue() 返回 nullptr");
    CHECK(minValue(head) == nullptr, "空链表 minValue() 返回 nullptr");
    sortById(head, true);
    sortByValue(head, true);
    sortByName(head, true);
    CHECK(head == nullptr, "空链表排序后仍为 nullptr(无崩溃)");
    cout << endl;
}

void testStats() {
    testStatsCore();
    testEdgeCase();
}
