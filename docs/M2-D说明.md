# D 的 M2 交付说明

> 角色：D 刘星曈（学号 26123398，GitHub：XINGTONG1020）
> 日期：2026-12-27
> 基线：`main` @ `785684f2`
> 分支：`feature/crud-status`
>
> 更新（2026-12-28）：M3 已在本分支完成，`src/status.cpp` 和 `src/recommend.cpp` 已替换为完整实现，详见 `docs/M3-D说明.md`。本文件保留 M2 阶段记录。

## 一、本批文件

| 文件 | 阶段 | 状态 |
|------|------|------|
| `src/crud.cpp` | M2 | 完成 `addItem`、`deleteItem`、`updateItem` |
| `tests/test_crud.cpp` | M2 | D01—D09 自动回归，30 个检查点 |
| `src/status.cpp` | M3 | 已由后续提交完成，见 `docs/M3-D说明.md` |
| `src/recommend.cpp` | M3 | 已由后续提交完成，见 `docs/M3-D说明.md` |
| `docs/M2-D说明.md` | 文档 | 本文件 |

M2 只实现 `crud`；状态和预算助手按任务书 7.3 允许“先占位”，完整实现与 D10—D13 测试已在后续 M3 提交完成（见 `docs/M3-D说明.md`）。

## 二、实现要点

- `addItem`：先用 `readInt` 读取编号并 `findById` 查重；重复只重输编号；全部字段经 E 的输入函数校验后设置 `status = ON_SALE`、`next = nullptr`，再调用 A 的 `appendNode` 尾插，最后输出成功编号。
- `deleteItem`：空表直接提示；按编号查找后先 `printItem` 再 `confirm`；确认后调用 A 的 `deleteNodeById` 并用 `removed` 判断结果；删除表头/唯一结点时使用返回的新 `head`。
- `updateItem`：按编号查找并显示；只提供 1—6 六个可改字段和 0 返回，不提供编号、状态；新值全部经 E 的输入函数读取；不修改 `next` 和结点数量。
- 三个函数统一依赖 A 的 `list`、E 的 `input`、B 的 `printItem`；D 不在 crud 内直接 `new/delete` 主链表结点。
- 函数内不调用 `pause`；暂停由 main 负责（README 7.4）。
- 状态固定与非法流转不放在 crud 内；`updateItem` 不改变 `status`。

## 三、验证

编译命令（在仓库根目录）：

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude \
  src/list.cpp src/fileio.cpp src/ui.cpp src/input.cpp \
  src/crud.cpp src/status.cpp src/recommend.cpp tests/test_crud.cpp \
  -o tests/test_crud.exe -static \
  -finput-charset=UTF-8 -fexec-charset=UTF-8
```

本机临时使用 TDM-GCC 9.2.0 编译并运行；编译无警告，测试结果：

```text
通过 30 项，失败 0 项。
```

验证覆盖 D01—D09：

| 用例 | 覆盖内容 |
|------|----------|
| D01 | 合法新增：编号范围、状态固定 0、尾插、长度 21 |
| D02 | 重复编号 1001：重输 1021，不产生重复结点 |
| D03 | 空名称、含英文逗号名称、非法价格：重输后只新增 1 条 |
| D04 | 删除确认取消；再次确认后删除表头 1001，head 变为 1002 |
| D05 | 删除中间 1010 和表尾 1020，新表尾为 1019 |
| D06 | 删除不存在编号 9999，链表不变 |
| D07 | `one_item.txt` 删除唯一结点 2001，空表再删除不崩溃 |
| D08 | 修改 1002 的价格和名称，ID/状态不变 |
| D09 | 修改不存在编号、非法字段、0 取消；数据不变 |

说明：

- 完整 `build.bat` 目前仍不能通过，因为 C 的 `src/query.cpp`、`src/sort.cpp`、`src/stats.cpp` 还没放到 `src/`；这是 C 模块待办，不是 D 的失败。
- 本文件记录 M2 时点；`src/status.cpp` 和 `src/recommend.cpp` 的完整实现与 M3 测试见 `docs/M3-D说明.md`。
- 当前主程序 `src/main.cpp` 的菜单 4—6 仍是占位；下面的接入步骤由 A 完成，D 尚未改 A 的 main。

## 四、请 A 接入 main

1. 在 `src/main.cpp` 增加：

```cpp
#include "crud.h"
```

2. 将菜单 4—6 的占位替换为：

```cpp
case 4:
    head = addItem(head);
    pause();
    break;
case 5:
    head = deleteItem(head);
    pause();
    break;
case 6:
    head = updateItem(head);
    pause();
    break;
```

3. 若继续用 Code::Blocks 工程 `A_M1.cbp`，把 `src/crud.cpp` 加入工程；`build.bat` 用 `src\*.cpp` 自动包含它。
4. M3 已实现菜单 9/10 的模块代码；main 的接入和 `A_M1.cbp` 工程文件仍由 A 统一处理，具体接口见 `docs/M3-D说明.md`。

## 五、M3 后续

- 状态流转与预算助手已在本分支完成，见 `docs/M3-D说明.md`；
- D10—D13 已由 `tests/test_status_recommend.cpp` 自动回归，结果为 30 个检查点通过、0 失败；
- 报告 4.2、截图和视频仍属于后续收尾内容。

## 六、AI 使用提醒

本批 M2 代码与测试是在 D 的 GitHub 账号授权下，由 AI（DeepSeek Harness，deepseek-flash）生成的参考实现，并按 AI 助手本地编译结果记录。

按团队 README 8.1 与 `docs/AI使用说明.md` 的规则，核心代码要求由本人理解、重写并在 AI 使用说明中如实登记。是否把本批代码作为最终提交，需要 D 本人核对和决定；建议至少完整走一遍 30 个检查点，并能向老师和同组同学讲清三个函数。
