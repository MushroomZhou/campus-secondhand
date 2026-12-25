#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <iostream>
using namespace std;

// ============================================================================
// test_framework.h -- 轻量单元测试框架
//   提供全局通过/失败计数器、CHECK 断言宏，并声明各模块的测试入口函数。
//   计数器定义在 test_main.cpp，供各 test_*.cpp 通过 extern 共享。
// ============================================================================

extern int g_passed;
extern int g_failed;

// 断言宏：条件为真记 PASS，否则记 FAIL
#define CHECK(cond, msg) do { \
    if (cond) { cout << "  [PASS] " << msg << endl; g_passed++; } \
    else      { cout << "  [FAIL] " << msg << endl; g_failed++; } \
} while(0)

// 各模块测试入口（分别实现在 test_query.cpp / test_sort.cpp / test_stats.cpp）
void testQuery();     // T1 按ID查询, T2 按类别查询
void testSort();      // T3 按数值字段排序
void testStats();     // T4 统计功能, T5 空链表边界

#endif // TEST_FRAMEWORK_H
