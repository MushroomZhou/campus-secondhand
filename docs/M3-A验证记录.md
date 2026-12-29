# M3-A 集成与验证记录

日期：2026-12-28
环境：Windows 10 x64，Code::Blocks MinGW，g++ 14.2.0，C++17

## 1. 集成内容

- 将 C 的 M3 新实现放入 `src/query.cpp`、`src/sort.cpp`、`src/stats.cpp`，按实际函数签名重写 `include/query.h`、`include/sort.h`、`include/stats.h`，删除根目录旧版和重复上传文件。
- `main.cpp` 接入全部菜单：
  - 主菜单 3 查询：编号、名称（模糊）、类别、状态、价格区间、精确价格、卖家、成色、日期、全部；
  - 主菜单 4/5/6：D 的 `addItem / deleteItem / updateItem`；
  - 主菜单 7 排序：价格升/降、编号、日期从早到晚/从新到旧；
  - 主菜单 8 统计：`showStatistics`；
  - 主菜单 9 状态：预订、取消预订、成交、重新上架；
  - 主菜单 10 预算助手：`recommendByBudget`；
  - 主菜单 0 退出：使用 E 的 `confirm` 询问保存，然后 `freeList` 并置空表头。
- 子菜单文案同步更新；`A_M1.cbp` 加入全部 11 个 `src/*.cpp`，编译标准改为 C++17。
- `build.bat` 修复缺模块检查的括号引号问题、`echo ... -> campus.exe` 覆盖 exe 的问题、`recommend.cpp` 漏检问题，以及 status/recommend 检查行缺少空格导致误报的问题。
- `tests/build_test_B.bat`、`tests/test_B.cpp` 自动创建 `tests/out`；`tests/test_B.cpp` 使用 `std::filesystem::create_directories`，单独运行也能通过。

## 2. 编译结果

使用修复后的 `build.bat`：

```text
[1/3] Checking sources ...
[2/3] Compiling ...
[3/3] Done. Output: campus.exe

Run it with: run.bat
```

退出码 0；成功生成约 2.94 MB 的 `campus.exe`。  
另用 `g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/*.cpp -o manual_all.exe` 手动编译，无警告，退出码 0。

## 3. 模块自测结果

| 测试 | 结果 |
|---|---|
| `tests/test_list.cpp`（A 单链表边界） | 通过 19 项，失败 0 项 |
| `tests/test_B.cpp --auto`（B fileio/ui，真实 list） | 通过 31 项，失败 0 项 |
| `tests/test_module_c.cpp`（C 查询/排序/统计） | 通过 67 项，失败 0 项 |
| `tests/test_crud.cpp`（D 增删改） | 通过 30 项，失败 0 项 |
| `tests/test_status_recommend.cpp`（D 状态与预算助手） | 通过 30 项，失败 0 项 |

说明：C 的独立自测已整理到 `tests/test_module_c.cpp`。C 最新提交引用了 `sortAndCheck`，但此前头文件和实现中都缺失；M3 集成时在 `include/sort.h` 和 `src/sort.cpp` 补上声明与实现（排序前后各统计一次结点数并打印，空表也安全），并把 C 根目录新增的 `main.cpp` 合入 `src/main.cpp`、清理重复的根目录头文件。修复后 C 自测 67 项全部通过，主程序的完整查询/排序/统计/预算助手流程也已跑通。

## 4. 完整交互流程验证

把 `data/items.txt` 复制到 `tests/out/integration_items.txt` 后，自动化输入覆盖：

1. 启动加载 20 条 → 暂停进入菜单；
2. 查询：编号 1001；名称“数学”；类别“教材”；状态 0；价格区间 10—30；精确价格 28.00；卖家“李明”；成色“九成新”；日期“2026-12-18”对应的日期查询；全部；
3. 排序：价格升序、价格降序、编号、日期从早到晚、日期从新到旧；
4. 统计：输出物品总数、状态数量、类别金额、均价、最高/最低价；
5. 新增编号 9001、删除 9001（确认 y）；
6. 状态：1001 预订 → 取消预订；1001 成交 → 重新上架；
7. 预算助手：预算 100 元、按类别“数码”筛选、推荐 3 个，输出价格升序的前三个；
8. 保存：写入 20 条；退出：确认不重复保存，释放链表。

实际结果（输出保存于测试目录）：加载成功、查询命中、新增成功、删除成功、预订/取消/成交/重新上架成功、推荐结果按价格升序、保存成功、正常退出，全部符合预期；程序返回码 0，无崩溃。

## 5. 内存/生命周期检查

通过代码审查和重复流程验证确认：

- `loadFromPath` 只有在 `stats.opened == true` 时才 `freeList(head)` 并接管新链表；打不开时原表不动。
- 退出时 `freeList(head); head = nullptr;`。
- `deleteNodeById` 只释放目标结点，并在删除头/唯一结点时返回新的表头。
- 预算助手只在临时链表上排序，结束后 `freeList(temp)`，不释放主链表结点。
- `recommend.cpp` 复制结点时显式执行 `copy.next = nullptr`，临时链表不会把主链表串进去。

## 6. 仍待完成

- M3-complete tag 需在满足“5 人各 ≥6 次有效提交/≥3 个日期、报告初稿含截图、至少 30 条测试用例表、至少 5 个真实问题”等标准后再打。
- 报告 A 的章节已形成 Markdown 初稿，仍需按最终 Word 报告模板合并。
- 其余成员的报告/测试/提交日期核对由 E 汇总。
