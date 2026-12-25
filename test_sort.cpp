// ============================================================================
// test_sort.cpp -- sort 模块测试 (T3 按数值字段排序: 升序与降序)
// ============================================================================
#include <tuple>
#include <string>
#include <vector>
#include <cmath>
#include "node.h"
#include "sort.h"
#include "test_framework.h"

using namespace std;

// T3: 按数值字段排序 -- 升序与降序
static void testSortByValue() {
    cout << "===== T3: 按数值字段排序(升序与降序) =====" << endl;
    vector<tuple<int,string,string,double>> data = {
        {301, "大米",   "粮食", 15.0},
        {302, "盐",     "调味", 3.5},
        {303, "酱油",   "调味", 12.0},
        {304, "糖",     "调味", 6.0},
        {305, "食用油", "调味", 45.0}
    };
    Node* head = buildList(data);
    sortByValue(head, true);
    double ascExpected[] = {3.5, 6.0, 12.0, 15.0, 45.0};
    bool ascOk = true; int idx = 0;
    for (Node* cur = head; cur && idx < 5; cur = cur->next, ++idx)
        if (fabs(cur->value - ascExpected[idx]) > 1e-9) { ascOk = false; break; }
    CHECK(ascOk, "sortByValue(ascending) 结果正确");
    sortByValue(head, false);
    double descExpected[] = {45.0, 15.0, 12.0, 6.0, 3.5};
    bool descOk = true; idx = 0;
    for (Node* cur = head; cur && idx < 5; cur = cur->next, ++idx)
        if (fabs(cur->value - descExpected[idx]) > 1e-9) { descOk = false; break; }
    CHECK(descOk, "sortByValue(descending) 结果正确");
    freeList(head);
    cout << endl;
}

void testSort() {
    testSortByValue();
}
