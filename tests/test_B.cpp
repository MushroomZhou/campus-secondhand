// ============================================================
// test_B.cpp —— B 的模块验收与演示程序
//
// 两种跑法：
//   test_B.exe           交互模式：逐项演示，每步等回车（录视频用这个）
//   test_B.exe --auto    自动模式：一次性跑完全部用例并打印 PASS/FAIL
//
// 覆盖的验收点：
//   T01 正常加载 20 条
//   T02 表格打印（中文对齐）
//   T03 保存后条数正确
//   T04 保存 → 重新加载 往返一致
//   T05 脏数据逐行跳过并报行号
//   T06 空文件不报错、显示"当前没有物品。"
//   T07 文件不存在时提示且原数据不变
//   T08 保存失败（目录不存在）不破坏原文件
//   T09 带 BOM + CRLF 的文件能正常读取（M3 加固）
//   T10 全脏文件返回空链表且不崩溃（M3 加固）
//   T11 空链表保存后能重新加载（M3 加固）
//   T12 边界脏数据拦截：价格0/超上限/三位小数、成色非枚举、日期非法（M3 遗留修复）
// ============================================================

#include "ui.h"
#include "fileio.h"
#include "item.h"
#include "list.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdio>
#include <filesystem>

static int g_pass = 0;
static int g_fail = 0;
static bool g_auto = false;

static void check(const std::string& name, bool ok, const std::string& detail)
{
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name;
    if (!detail.empty()) std::cout << "  —— " << detail;
    std::cout << std::endl;
    if (ok) ++g_pass; else ++g_fail;
}

static void step(const std::string& title)
{
    std::cout << "\n==================================================\n"
              << " " << title << "\n"
              << "==================================================" << std::endl;
}

static void waitEnter()
{
    if (!g_auto) pause();
}

int main(int argc, char** argv)
{
    initConsole();
    std::filesystem::create_directories("tests/out");

    g_auto = (argc > 1 && std::string(argv[1]) == "--auto");

    std::cout << "\n"
              << "##################################################\n"
              << "#   B 模块验收程序：fileio + ui                     \n"
              << "#   模式：" << (g_auto ? "自动（--auto）" : "交互演示") << "\n"
              << "##################################################\n";

    // ---------- 菜单展示 ----------
    step("T00 主菜单与子菜单展示");
    showMainMenu();
    std::cout << std::endl;
    showQueryMenu();
    showSortMenu();
    showStatusMenu();
    waitEnter();

    // ---------- T01 正常加载 ----------
    step("T01 加载正式样例数据 data/items.txt");
    LoadStats st;
    Node* head = loadItemsFromFile("data/items.txt", st);

    check("文件成功打开", st.opened, "opened=" + std::string(st.opened ? "true" : "false"));
    check("读取 20 条", st.loaded == 20, "loaded=" + std::to_string(st.loaded));
    check("跳过 0 条", st.skipped == 0, "skipped=" + std::to_string(st.skipped));
    check("链表长度 20", getLength(head) == 20, "getLength=" + std::to_string(getLength(head)));

    // ---------- T02 表格打印 ----------
    step("T02 表格打印（验证中文对齐）");
    printAll(head);
    waitEnter();

    // ---------- T03 保存 ----------
    step("T03 保存到 tests/out/items_saved.txt");
    int saved = 0;
    std::string err;
    std::remove("tests/out/items_saved.txt");
    bool okSave = saveItemsToFile(head, "tests/out/items_saved.txt", saved, &err);
    check("保存成功", okSave, okSave ? "" : err);
    check("写入 20 条", saved == 20, "saved=" + std::to_string(saved));

    // ---------- T04 往返一致 ----------
    step("T04 重新加载刚保存的文件，验证往返一致");
    LoadStats st2;
    Node* head2 = loadItemsFromFile("tests/out/items_saved.txt", st2);
    check("重新加载 20 条", st2.loaded == 20, "loaded=" + std::to_string(st2.loaded));
    check("与内存数据条数一致", getLength(head2) == getLength(head),
          std::to_string(getLength(head2)) + " vs " + std::to_string(getLength(head)));

    // 逐条比对关键字段，确认没有在读写中丢失精度或截断
    bool same = true;
    std::string diffDesc;
    Node* a = head;
    Node* b = head2;
    while (a != nullptr && b != nullptr)
    {
        if (a->id != b->id || a->name != b->name || a->category != b->category ||
            a->status != b->status || a->condition != b->condition ||
            (a->price > b->price ? a->price - b->price : b->price - a->price) > 1e-6)
        {
            same = false;
            diffDesc = "首处差异出现在编号 " + std::to_string(a->id);
            break;
        }
        a = a->next;
        b = b->next;
    }
    check("逐字段内容一致", same && a == nullptr && b == nullptr, diffDesc);
    freeList(head2);

    // ---------- T05 脏数据 ----------
    step("T05 加载脏数据 tests/data/bad_items.txt（应逐行报错）");
    LoadStats st3;
    Node* bad = loadItemsFromFile("tests/data/bad_items.txt", st3);
    check("读取 2 条正常记录", st3.loaded == 2, "loaded=" + std::to_string(st3.loaded));
    check("跳过 8 条脏数据", st3.skipped == 8, "skipped=" + std::to_string(st3.skipped));
    check("非空行合计 10", st3.total == 10, "total=" + std::to_string(st3.total));
    std::cout << "-- 脏文件里能读出来的两条 --\n";
    printAll(bad);
    freeList(bad);
    waitEnter();

    // ---------- T06 空文件 ----------
    step("T06 加载空文件 tests/data/empty.txt");
    LoadStats st4;
    Node* emptyHead = loadItemsFromFile("tests/data/empty.txt", st4);
    check("文件成功打开", st4.opened, "");
    check("读取 0 条", st4.loaded == 0, "loaded=" + std::to_string(st4.loaded));
    check("返回空链表", emptyHead == nullptr, "");
    printAll(emptyHead);
    waitEnter();

    // ---------- T07 文件不存在 ----------
    step("T07 加载不存在的文件 tests/data/not_exist_xxx.txt");
    LoadStats st5;
    Node* none = loadItemsFromFile("tests/data/not_exist_xxx.txt", st5);
    check("打开失败被识别", !st5.opened, "");
    check("返回 nullptr", none == nullptr, "");
    check("原链表未受影响", getLength(head) == 20,
          "head 仍有 " + std::to_string(getLength(head)) + " 条");
    waitEnter();

    // ---------- T08 保存失败 ----------
    step("T08 保存到不存在的目录，验证失败处理");
    int saved2 = 0;
    std::string err2;
    bool okSave2 = saveItemsToFile(head, "tests/no_such_dir/out.txt", saved2, &err2);
    check("保存返回 false", !okSave2, okSave2 ? "却返回了 true" : err2);
    check("来源链表仍完整", getLength(head) == 20,
          std::to_string(getLength(head)) + " 条");
    waitEnter();

    // ---------- T09 BOM + CRLF ----------
    step("T09 加载带 BOM 且使用 CRLF 换行的文件");
    LoadStats st6;
    Node* bom = loadItemsFromFile("tests/data/bom_crlf.txt", st6);
    check("BOM 已被正确去掉", st6.loaded == 3,
          "loaded=" + std::to_string(st6.loaded) + "（若 BOM 未去掉，首条会因编号非法被跳过）");
    check("脏行照常跳过", st6.skipped == 1, "skipped=" + std::to_string(st6.skipped));
    check("首条编号为 4001", bom != nullptr && bom->id == 4001,
          bom ? ("id=" + std::to_string(bom->id)) : "链表为空");
    printAll(bom);
    freeList(bom);
    waitEnter();

    // ---------- T10 全脏文件 ----------
    step("T10 加载 3 行全脏的文件，应返回空链表且不崩溃");
    LoadStats st7;
    Node* allbad = loadItemsFromFile("tests/data/all_bad.txt", st7);
    check("文件仍能打开", st7.opened, "");
    check("一条都没读进来", st7.loaded == 0, "loaded=" + std::to_string(st7.loaded));
    check("3 行全部计入跳过", st7.skipped == 3, "skipped=" + std::to_string(st7.skipped));
    check("返回空链表", allbad == nullptr, "");
    waitEnter();

    // ---------- T11 空链表保存 ----------
    step("T11 把空链表保存成文件，再加载回来");
    int saved3 = 0;
    std::string err3;
    std::remove("tests/out/empty_saved.txt");
    bool okSave3 = saveItemsToFile(nullptr, "tests/out/empty_saved.txt", saved3, &err3);
    check("空链表保存不报错", okSave3, okSave3 ? "" : err3);
    check("写入 0 条", saved3 == 0, "saved=" + std::to_string(saved3));
    LoadStats st8;
    Node* back = loadItemsFromFile("tests/out/empty_saved.txt", st8);
    check("空文件能重新加载", st8.opened, "");
    check("重新加载 0 条", st8.loaded == 0, "loaded=" + std::to_string(st8.loaded));
    freeList(back);
    waitEnter();

    // ---------- T12 边界校验（A 反馈的 fileio 遗留问题） ----------
    step("T12 加载边界脏数据 tests/data/boundary_bad.txt");
    LoadStats stB;
    Node* bnd = loadItemsFromFile("tests/data/boundary_bad.txt", stB);
    check("边界测试文件成功打开", stB.opened, "");
    check("非空行共 8 条（6 坏 + 2 好）", stB.total == 8, "total=" + std::to_string(stB.total));
    check("6 条越界/非法数据全部跳过", stB.skipped == 6,
          "skipped=" + std::to_string(stB.skipped) + "（价格0、100000、1.234、成色随便、not-a-date、02-30）");
    check("只读入 2 条临界合法数据", stB.loaded == 2 && getLength(bnd) == 2,
          "loaded=" + std::to_string(stB.loaded) + "（0.01 元与 99999.99 元）");
    check("合法两条编号为 6007、6008，无坏数据混入",
          bnd != nullptr && bnd->id == 6007 && bnd->next != nullptr && bnd->next->id == 6008,
          "loaded IDs 校验");
    printAll(bnd);
    freeList(bnd);
    waitEnter();

    // ---------- 汇总 ----------
    step("验收汇总");
    std::cout << " 通过 " << g_pass << " 项，失败 " << g_fail << " 项\n";
    std::cout << (g_fail == 0
                  ? " 结论：B 的 fileio 与 ui 全部验收点通过。\n"
                  : " 结论：存在失败项，先修再提交。\n");
    std::cout << "==================================================" << std::endl;

    freeList(head);

    if (!g_auto)
    {
        std::cout << "\n按回车退出...";
        std::cin.get();
    }
    return g_fail == 0 ? 0 : 2;
}