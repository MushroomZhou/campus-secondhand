// ============================================================================
// test_main.cpp -- 测试总入口
//   定义全局计数器，按序调用 query / sort / stats 三个模块的测试，输出汇总。
//   各测试实现分别位于 test_query.cpp / test_sort.cpp / test_stats.cpp。
// ============================================================================
#include <iostream>
#include "test_framework.h"

using namespace std;

// 全局计数器定义(各 test_*.cpp 通过 extern 共享)
int g_passed = 0;
int g_failed = 0;

int main() {
    cout << "============================================" << endl;
    cout << "  query / sort / stats 模块 单元测试" << endl;
    cout << "============================================" << endl << endl;

    testQuery();   // T1, T2
    testSort();    // T3
    testStats();   // T4, T5

    cout << "--------------------------------------------" << endl;
    cout << "测试汇总: 通过 " << g_passed << " 项, 失败 " << g_failed << " 项" << endl;
    if (g_failed == 0) cout << ">>> 全部测试用例通过 <<<" << endl;
    else               cout << ">>> 存在失败用例, 请检查 <<<" << endl;
    cout << "--------------------------------------------" << endl;
    return g_failed;
}
