# D 的 M3 交付说明

> 角色：D 刘星曈（学号 26123398，GitHub：XINGTONG1020）
> 日期：2026-12-28
> 分支：`feature/crud-status`（PR #4）
> 本地验证基线：`main` 的 `eb244f0` + 本分支的 D 文件

## 一、本批文件

| 文件 | 状态 |
|------|------|
| `src/status.cpp` | 完成 `reserveItem`、`cancelReserve`、`dealItem`、`relistItem` |
| `src/recommend.cpp` | 完成 `recommendByBudget` |
| `tests/test_status_recommend.cpp` | D10—D13 自动回归，30 个检查点 |
| `include/crud.h`、`include/status.h`、`include/recommend.h` | 更新头文件注释：函数体已实现 |
| `docs/M3-D说明.md` | 本文件 |

M2 的 `src/crud.cpp` 与 `tests/test_crud.cpp` 保持原样。

## 二、状态管理实现（`src/status.cpp`）

四个公开函数通过一个 `static` 辅助函数 `changeStatus` 共用以下流程：

1. 空表：输出 `当前没有物品。`，不读编号；
2. `readInt(..., MIN_ID, MAX_ID)` 读取编号，`findById` 查找；
3. 找不到：输出 `操作失败：未找到编号为X的物品。`；
4. 当前状态不在允许集合：输出 `操作失败：当前状态为<状态>，不能<动作>。`；
5. 允许：只修改 `p->status`，输出成功提示，返回原表头。

| 函数 | 允许状态 | 目标状态 | 成功提示 |
|------|----------|----------|----------|
| `reserveItem` | `ON_SALE` | `RESERVED` | `预订成功` |
| `cancelReserve` | `RESERVED` | `ON_SALE` | `取消成功` |
| `dealItem` | `ON_SALE` / `RESERVED` | `SOLD` | `成交成功` |
| `relistItem` | `SOLD` | `ON_SALE` | `重新上架成功` |

状态函数不改变结点数和表头，不调用 `pause`。非法组合全部拒绝，具体规则见 M1 的 `docs/状态流转规则.md`。

## 三、预算助手实现（`src/recommend.cpp`）

按任务书 3.6 实现：

1. 空表直接输出 `当前没有物品。`；
2. 用 E 的 `readPrice` 读预算；用一次 `confirm("是否按类别筛选？")` 决定是否限制类别，选 y 再调用 `readCategory`，不选则内部用“全部”；
3. 用 `readInt` 读 N（1—5）；
4. 遍历主链表，筛选 `status == ON_SALE`、`price <= budget`、类别匹配的物品；
5. 把数据复制到临时单链表（`copy.next = nullptr`），不改主链表；
6. 调用 C 的 `sortByPrice(temp, true)` 对临时链表按价格升序排序；
7. 调用 `printItem` 输出前 N 个，统计实际输出条数，输出 `已推荐X个。`；
8. 调用 `freeList(temp)` 释放临时链表。

C 的排序接口要求为 `Node* sortByPrice(Node* head, bool ascending)`。当前 `main` 的 C 模块文件还在根目录、且 `include/sort.h` 尚未就位；D 的代码按冻结接口调用，C 模块归位后才能整机编译。本机验证时临时使用了 C 的 `sort (2).cpp` 算法和匹配冻结接口的临时 `sort.h`，这些临时文件没有放进本分支。

## 四、验证结果

本机编译命令（在仓库根目录；需要 C 的 `include/sort.h` 与 `src/sort.cpp`）：

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude \
  src/list.cpp src/fileio.cpp src/ui.cpp src/input.cpp \
  src/crud.cpp src/status.cpp src/recommend.cpp src/sort.cpp \
  tests/test_status_recommend.cpp \
  -o tests/test_status_recommend.exe -static \
  -finput-charset=UTF-8 -fexec-charset=UTF-8
```

本机使用 TDM-GCC 9.2.0，结果：

```text
通过 30 项，失败 0 项。
```

覆盖内容：

- D10：在售→已预订→在售→已预订→已售出、在售→已售出、已售出→在售；
- D11：7 种非法组合、编号不存在、空表；
- D12：100 元/数码/N=3 输出 1018、1015、1010，主链表不变；
- D13：低预算无匹配、负预算/0 元/N 越界的重输、类别“其他”无匹配、候选不足 N、连续调用、空表。

M2 的 `tests/test_crud.cpp` 在同一基线上也复跑通过：**30 项通过，0 项失败**。

## 五、需要 A 和 C 配合的事项

1. **C**：把正确的 `sort.h` 放到 `include/sort.h`、把实现放到 `src/sort.cpp`，提供 `sortByPrice(Node*, bool)`；当前 main 根目录的 `sort.h` 仍包含旧版 `node.h`。
2. **C**：继续把 `query/sort/stats` 的 `src/`、`include/` 文件归位；完整 `build.bat` 仍会因缺这些文件失败。
3. **A**：在 `src/main.cpp` 增加 `#include "status.h"`、`#include "recommend.h"`；把菜单 9 接到状态子菜单，菜单 10 调用 `recommendByBudget(head)`，并在操作后 `pause()`。
4. **A**：把 `src/crud.cpp`、`src/status.cpp`、`src/recommend.cpp` 加入 `A_M1.cbp`；M2 的菜单 4—6 接入仍按 `docs/M2-D说明.md` 执行。
5. D 没有改 `src/main.cpp`、`A_M1.cbp` 或 C 的文件。

## 六、M3 收尾

- 报告 4.2 的 D 模块文字、D 的测试截图和 3—5 分钟视频需要 D 本人完成；
- 当前代码和测试为 AI 辅助生成的参考实现，按课程要求需本人理解、重写并登记 AI 使用。
