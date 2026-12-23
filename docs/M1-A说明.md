# A 的 M1 交付说明

> 场景：校园二手物品交易管理系统（按之前的方案）。
> 本文件夹是 A 在 M1 阶段的代码接口、main 骨架和功能模块图，可直接复制到你们仓库的对应位置。

## 一、文件放哪里

把下面这些文件放进仓库：

```text
include/item.h                       # 数据结构与常量
include/list.h                       # 单链表接口声明
src/main.cpp                         # M1 菜单骨架（占位）
docs/diagrams/功能模块图.png          # 报告 3.1 用的功能模块图
A_M1.cbp                             # Code::Blocks 工程文件（可直接打开）
```

如果仓库里原来没有 `include/`、`src/`、`docs/diagrams/` 这些目录，先新建。

## 二、这份代码能做什么

- `item.h`：定义 `Item` 结点、8 个字段、状态常量、固定类别/成色、价格和编号范围。
- `list.h`：声明 A 在 M2 要实现的 7 个函数：
  - `initList`、`isEmpty`、`appendNode`、`findById`、`deleteNodeById`、`freeList`、`getLength`。
- `main.cpp`：完整主菜单循环已经能跑；业务功能目前打印“占位”，等 M2/M3 接入 B/C/D/E 的模块。
- 功能模块图：报告 3.1 可直接插入，图注建议写“图3-1 系统功能模块图”。

## 三、怎么编译

### 方式一：Code::Blocks（你用的）

**最快：** 双击 `A_M1.cbp`，或 Code::Blocks 里 File → Open 打开它，然后 Build → Build（`F9`），再 Run（`F10`）。

手动建工程也可以：

1. File → New → Project → Empty project，保存到项目目录。
2. Project → Add files，选择 `src/main.cpp`。
3. Project → Build options → Search directories → Compiler → Add，选择 `include` 文件夹。
4. Settings → Compiler → Compiler settings，勾选“Have g++ follow the C++11 ISO C++ language standard”（选 C++11/14/17 都可以，代码兼容 C++11）。
5. Build（`F9`）→ Run（`F10`）。

如果 Code::Blocks 提示找不到编译器：Settings → Compiler → Toolchain executables，编译器选 GNU GCC Compiler，检查路径；路径为空就装“Code::Blocks + MinGW”版本。

### 方式二：Dev-C++（最简单）

1. 打开 Dev-C++ → 文件 → 新建 → 项目 → Console Application（C++）。
2. 把 `src/main.cpp` 加入项目。
3. 项目属性 → 目录 → 包含目录，添加 `include` 文件夹。
4. 编译运行。

### 方式三：命令行（有 g++ 时）

在项目根目录执行：

```bash
g++ -std=c++17 -Iinclude src/main.cpp -o ItemSystem.exe
```

M1 阶段还没有 `list.cpp`，所以**只编译 main.cpp** 就能验证骨架；M2 写完 `list.cpp` 后再一起编译。

### 方式四：Visual Studio

1. 新建空项目，把 `src/main.cpp` 添加进去。
2. 项目属性 → C/C++ → 常规 → 附加包含目录，填 `include`。
3. C/C++ 语言标准选 C++17。
4. 生成并运行。

## 四、运行后应该看到什么

- 出现完整主菜单（1—11 和 0）。
- 输入 1—11：提示“占位，M2/M3 接入”。
- 输入 0：退出。
- 输入字母或越界数字：提示重新输入。
- M1 阶段**不会**真的加载数据、查询、增删改，这是正常的；M2 再接。

### 中文乱码怎么办

如果看到“M1 楠ㄦ灦”“鏍″洯浜屾墜”这类乱码，**不是程序逻辑错误**，是 Windows 控制台默认用 GBK（936）显示，而源码/字符串是 UTF-8。

新版 `main.cpp` 已经在程序启动时加了：

```cpp
SetConsoleOutputCP(CP_UTF8);
SetConsoleCP(CP_UTF8);
```

**把新的 `main.cpp` 覆盖进去，重新编译运行即可。** 工程文件里也加了 `-finput-charset=UTF-8 -fexec-charset=UTF-8`。

如果还是乱码：

1. 确认 `main.cpp`、`item.h`、`list.h` 保存的是 UTF-8（不是 GBK/ANSI）。
2. 确认 Code::Blocks 项目构建选项里有上面两个 `-f...charset=UTF-8` 参数。
3. 极少数旧控制台字体不支持中文，换一个支持中文的字体（如新宋体/等线）或换 Windows Terminal 运行。

## 五、M1 提交步骤

先只提交 A 的这部分：

```bash
git add include/item.h include/list.h src/main.cpp docs/diagrams/功能模块图.png docs/M1-A说明.md
git commit -m "feat(M1): 定义Item与单链表接口，建立main骨架，添加功能模块图"
git push
```

## 六、打 M1-design tag 之前必须确认

M1 是**全组**的里程碑，不是 A 一个人做完就 tag。打 tag 前确认：

- [ ] A：公开仓库、item.h/list.h、main 骨架、功能模块图、每人第一次提交
- [ ] B：数据文件格式、20 条样例数据、测试数据、fileio/ui 头文件、菜单草图、README 编译运行草稿
- [ ] C：query/sort/stats 头文件与设计说明、5 条测试用例
- [ ] D：crud/status/recommend 头文件、状态流转规则、5 条测试用例
- [ ] E：input.h、测试/开发日志/AI 模板、进度表、5 条测试用例
- [ ] 5 个人都有至少 1 次提交
- [ ] main 分支能编译

全组都齐了再执行：

```bash
git checkout main
git pull
git tag -a M1-design -m "M1 设计阶段：场景定义、数据格式、功能模块图、样例数据"
git push origin M1-design
```

查看确认：

```bash
git tag -n
git show M1-design --stat
```

**注意：**

- tag 必须打在 `main` 上，不要在个人分支上打。
- 已经推送的 tag 不要移动/删除。
- 如果 B/C/D/E 的 M1 材料还没交，先别打；等齐了再打，否则 M1 里程碑缺材料。

## 七、M2 你要接着做什么

M1 之后，A 的任务变成：

```text
实现 list.cpp：initList、isEmpty、appendNode、findById、deleteNodeById、freeList、getLength
把 main.cpp 里的占位改成真实调用
接 B 的 fileio / C 的查询 / D 的增删改 / E 的 input
Day 7 打 M2-basic tag
```

M2 详细任务见方案第七节 7.3。

## 八、当前场景提醒

这份代码按“校园二手物品交易管理系统”写的（`Item`、价格、卖家、成色、在售/已预订/已售出）。

如果你们实际已经改成“博物馆门票预约管理系统”（`museum-system` 里的 `ticket.h/order.h`），A 的 M1 任务会变成写 `ticket.h/order.h` 接口和 `main.cpp` 骨架；告诉我就按那个项目改。
