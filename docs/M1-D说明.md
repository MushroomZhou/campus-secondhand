# D 的 M1 交付说明

> 角色：D 刘星曈（学号 26123398，GitHub：XINGTONG1020）
> 日期：2026-12-25
> 基线：`main` 分支 `b492c88c`
> 分支：`feature/crud-status`

## 一、M1 产出

| 文件 | 内容 |
|------|------|
| `include/crud.h` | 新增、删除、修改的函数声明与 M1 接口契约 |
| `include/status.h` | 预订、取消预订、成交、重新上架的声明 |
| `include/recommend.h` | 预算助手 `recommendByBudget` 的声明 |
| `docs/状态流转规则.md` | 3 种状态、5 条合法流转、7 种非法组合、提示文案和边界 |
| `docs/增删改功能清单.md` | 菜单 4/5/6 的流程、字段输入、确认、失败路径、依赖和 M2 清单 |
| `docs/预算助手设计.md` | 筛选 → 临时链表 → 排序 → TopN → 释放的算法设计（M3 实现） |
| `docs/测试用例-D模块.md` | 13 条设计用例，覆盖 T15—T25、T30—T32，当前均“待执行” |

M1 没有添加 `src/crud.cpp`、`src/status.cpp`、`src/recommend.cpp`，也没有实现函数体；这符合“M1 只冻结接口、M2/M3 写实现”的阶段划分。

## 二、与团队仓库 `main` 的对齐情况

- `include/item.h`：实际常量是 `ON_SALE` / `RESERVED` / `SOLD`，编号范围是 `MIN_ID = 1`、`MAX_ID = 999999`，并定义了 `using Node = Item;`。本包按这些实际定义编写。
- `include/list.h`：使用 `findById`、`appendNode`、`deleteNodeById`、`freeList`；删除的指针处理由 A 的 `deleteNodeById` 负责。
- `include/ui.h`：使用 `statusText`、`printItem`；`pause` 由 main 统一调用，D 的状态/增删改/推荐函数不重复暂停（团队 README 7.4）。
- `input`（E）：main 根目录目前有 E 上传的 `include.cpp` / `src.cpp` / `tests.cpp`，内容实际是 `input.h` / `input.cpp` / 输入测试。D 已按其中实际签名设计：`readCategory(const std::string& prompt)`（没有 `bool allowAll`）、`confirm` 自动追加 `(y/n)`；等 E 把文件归位到 `include/input.h`、`src/input.cpp` 后即可接入。
- `data/items.txt`：测试用例和预算助手示例已改用当前仓库的 20 条数据，而不是任务书附录 A 的旧样例。
- 分支名按 README 10.1 使用 `feature/crud-status`，不使用之前的 `feature/d-m1-design`。

### 发现的一处文档不一致

README 9.1 仍写作 `STATUS_ON_SALE` / `STATUS_RESERVED` / `STATUS_SOLD`，但 `include/item.h` 实际定义的是 `ON_SALE` / `RESERVED` / `SOLD`。本包以实际头文件为准，建议 B 后续同步 README，避免 M2 误用常量名。

## 三、状态规则摘要

- 在售(0) → 已预订(1)：`reserveItem`。
- 已预订(1) → 在售(0)：`cancelReserve`。
- 在售(0) 或 已预订(1) → 已售出(2)：`dealItem`。
- 已售出(2) → 在售(0)：`relistItem`。
- 其余组合全部拒绝，输出当前状态和不能执行的动作。
- 新增状态固定为 0；修改功能不能改状态；状态只由 `status.h` 的 4 个函数改变。

完整规则和全部提示见 `docs/状态流转规则.md`。

## 四、M1 测试用例

`docs/测试用例-D模块.md` 设计了 13 条用例，超过 M1 要求的 5 条：

- D01—D03：新增正常、重复编号、非法输入。
- D04—D07：删除取消、表头、中间/表尾、唯一结点、不存在。
- D08—D09：修改正常、修改非法/禁止字段。
- D10—D11：合法流转全路径、7 种非法组合和不存在编号。
- D12—D13：预算助手正常推荐、无匹配/边界/连续调用/临时链表释放。

**全部用例尚未执行**，实际输出、结果、日期和 commit 需要 M2/M3 真实运行后填写。

## 五、待确认与后续依赖

| 事项 | 找谁 | 说明 |
|------|------|------|
| 输入函数归位 | E | 当前 `main` 根目录的 `include.cpp` / `src.cpp` / `tests.cpp` 需归位为 `include/input.h`、`src/input.cpp`、输入测试；D 的 M2 代码依赖 `input.h` |
| 重复常量冲突 | E / A | E 的输入头里又定义了 `CATEGORIES` / `CONDITIONS`，与 `item.h` 的同名数组类型不同；归位后会重定义，建议 E 复用 `item.h` 的数组并删掉重复定义 |
| 预算读取 | E / A | 当前用 `readPrice`（>0），所以 0 元预算会被拒绝；如果团队允许 0，需要 E 增加允许 0 的读取函数 |
| 推荐排序 | C | M3 的 `sortByPrice(Node*, bool ascending)` 可用；相同价格的顺序建议稳定 |
| 状态提示 | B / A | 状态成功提示是否带句号，统一后照做 |
| README 常量名 | B | README 9.1 的 `STATUS_*` 与实际 `item.h` 的 `ON_*` 不一致，需修正 |

## 六、M1 自检

- [x] crud / status / recommend 三个头文件已有声明
- [x] 状态流转规则文档
- [x] 增删改清单与预算助手设计
- [x] 至少 5 条 D 模块测试用例设计（实际 13 条）
- [x] 按 `item.h`/`list.h`/`ui.h` 当前实际接口对齐
- [ ] 测试执行（M2/M3）
- [ ] `src/crud.cpp`、`src/status.cpp`、`src/recommend.cpp`（M2/M3）
- [ ] 最终报告 4.2 的 D 模块文字和测试截图（M2/M3）

---

> AI 使用提示：本说明、头文件与四份设计/测试文档为 M1 阶段由 AI 辅助起草的初稿；D 本人需要核对并登记到团队的 AI 使用说明中。M2/M3 的核心代码必须由 D 本人实现，不能把 AI 生成的函数体直接当成本人代码提交。
