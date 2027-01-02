// ============================================================================
// test_query.cpp -- query 模块测试 (T1 按 ID 查询, T2 按类别查询)
// ============================================================================
#include <tuple>
#include <string>
#include <vector>
#include "node.h"
#include "query.h"
#include "test_framework.h"

using namespace std;

// T1: 按 ID 查询 -- 命中与未命中
static void testQueryById() {
    cout << "===== T1: 按 ID 查询命中与未命中 =====" << endl;
    vector<tuple<int,string,string,double>> data = {
        {101, "苹果", "水果", 5.5},
        {102, "白菜", "蔬菜", 3.0},
        {103, "香蕉", "水果", 4.2},
        {104, "土豆", "蔬菜", 2.8},
        {105, "牛奶", "饮品", 8.0}
    };
    Node* head = buildList(data);
    Node* r  = queryById(head, 103);
    CHECK(r != nullptr && r->name == "香蕉", "queryById(103) 命中, 返回正确记录");
    Node* r2 = queryById(head, 999);
    CHECK(r2 == nullptr, "queryById(999) 未命中, 返回 nullptr");
    Node* r3 = queryById(head, 101);
    CHECK(r3 != nullptr && r3->name == "苹果", "queryById(101) 命中首节点");
    freeList(head);
    cout << endl;
}

// T2: 按类别查询多条记录
static void testQueryByCategory() {
    cout << "===== T2: 按类别查询多条记录 =====" << endl;
    vector<tuple<int,string,string,double>> data = {
        {201, "手机",   "电子", 4999.0},
        {202, "笔记本", "电子", 6999.0},
        {203, "衬衫",   "服装", 299.0},
        {204, "平板",   "电子", 2999.0},
        {205, "外套",   "服装", 599.0}
    };
    Node* head = buildList(data);
    vector<Node*> results = queryByCategory(head, "电子");
    CHECK(results.size() == 3, "queryByCategory('电子') 返回 3 条记录");
    vector<Node*> empty = queryByCategory(head, "食品");
    CHECK(empty.empty(), "queryByCategory('食品') 返回空(未找到)");
    bool allCorrect = true;
    for (size_t i = 0; i < results.size(); i++)
        if (results[i]->category != "电子") { allCorrect = false; break; }
    CHECK(allCorrect, "返回记录的 category 字段全部为'电子'");
    freeList(head);
    cout << endl;
}

void testQuery() {
    testQueryById();
    testQueryByCategory();
}
