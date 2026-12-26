# Release 打包说明

> 作者：B（王玥鑫）。本文档记录 M3 阶段的 Release 准备工作，以及 M4 阶段出包与验证的具体步骤。

## 一、M3 阶段已完成（准备工作）

| 项目 | 状态 | 说明 |
|------|------|------|
| 一键编译脚本 | 已完成 | `build.bat`，自动检测 8 个模块文件是否齐全，缺文件时明确提示缺谁的文件 |
| 启动脚本 | 已完成 | `run.bat`，先 `cd /d %~dp0` 再启动，解决"双击 exe 读不到数据"的经典问题 |
| 打包脚本 | 已完成 | `pack_release.bat`，生成 `release\campus-secondhand-v1.0\` 与同名 zip |
| B 模块独立编译脚本 | 已完成 | `tests\build_test_B.bat`，有 `list.cpp` 时用真的，没有再退回 `stub_list.cpp` |
| 编码统一 | 已完成 | 三个 bat 均 `chcp 65001`，编译参数统一 `-finput-charset=UTF-8 -fexec-charset=UTF-8` |
| 静态链接 | 已完成 | 编译加 `-static`，exe 拷到没装 MinGW 的电脑也能运行 |

**当前阻塞**：仓库里还没有 `src/list.cpp`（A）与 C/D/E 的全部模块，`build.bat` 会在第一步就报告缺失并退出，这是设计好的行为，不是脚本 bug。等模块齐了直接双击即可出包。

## 二、M4 阶段出包步骤

### 步骤 1：拉齐代码

确认 `src/` 下 11 个 cpp 全部存在：

```text
main.cpp  list.cpp  fileio.cpp  ui.cpp
query.cpp  sort.cpp  stats.cpp
crud.cpp  status.cpp  recommend.cpp  input.cpp
```

### 步骤 2：编译

在仓库根目录双击 `build.bat`，或在命令行执行：

```bat
build.bat
```

成功标志：根目录出现 `campus.exe`，且没有 warning 级别的编译错误。

### 步骤 3：本地冒烟测试

双击 `run.bat`，依次验证：

1. 直接回车用默认路径，能加载 20 条；
2. 按 2 显示全部，表格 8 列对齐，末尾合计 799.30 元；
3. 按 3 查询"数学"，能查到 2 条；查询一个不存在的名称，出现"未找到"；
4. 按 11 保存，提示成功与条数；
5. 按 0 退出，退出前询问是否保存。

### 步骤 4：打包

双击 `pack_release.bat`，产物：

```text
release/
├─ campus-secondhand-v1.0/
│  ├─ campus.exe
│  ├─ run.bat
│  ├─ README.md
│  ├─ 版本说明.txt
│  ├─ data/items.txt
│  └─ docs/
│     ├─ 编译运行说明.md
│     ├─ 数据文件格式.md
│     └─ AI使用说明.md
└─ campus-secondhand-v1.0.zip
```

### 步骤 5：干净目录验证（关键，别省）

把 `release\campus-secondhand-v1.0\` **整个文件夹**复制到另一个盘的空白目录，例如 `D:\clean_test\`，然后：

1. 双击 `run.bat`，确认能正常启动、能加载 20 条数据；
2. 直接双击 `campus.exe`（不走 bat），确认此时提示"文件打开失败"——**这是预期行为**，说明相对路径逻辑正确，也说明为什么必须用 `run.bat` 启动；
3. 在干净目录里执行一次保存，确认 `data\items.txt` 被正确更新；
4. 确认没有依赖本机路径（把整个目录改名后仍能运行）。

这一步的意义：老师拿到的是 zip，不是你的开发目录。IDE 里能跑不等于解压后能跑。

### 步骤 6：源码 zip

从最终 tag 导出，而不是手动压缩工作目录（避免把 `.exe`、`.o`、IDE 缓存打进去）：

```bash
git archive --format=zip --prefix=campus-secondhand-src/ -o campus-secondhand-src.zip v1.0-final
```

GitHub 网页版等价操作：仓库首页 → Code → Download ZIP（下载的是当前分支最新提交的完整快照）。

## 三、常见问题

| 现象 | 原因 | 解决 |
|------|------|------|
| `build.bat` 提示 missing | 模块还没提交 | 等对应成员推代码，或用 `tests\build_test_B.bat` 单独跑 B 的测试 |
| 编译报 `undefined reference to appendNode` | 没链接 `list.cpp` | 确认 `src\list.cpp` 存在且被 `src\*.cpp` 匹配到 |
| 双击 bat 一闪而过 | 脚本执行出错后 `pause` 被跳过 | 在 cmd 里手动运行 bat，看报错 |
| exe 在别的电脑报缺少 dll | 没加 `-static` | 检查编译命令是否漏了 `-static` |
| 干净目录里能启动但读不到数据 | 工作目录不对 | 用 `run.bat` 启动，或把 `data\` 放在 exe 同层 |
| 打包后 zip 里中文文件名乱码 | 压缩工具编码问题 | 用 PowerShell `Compress-Archive`（脚本已采用），不要用老版本 WinRAR |

## 四、M4 出包检查清单

- [ ] `src/` 11 个 cpp 齐全，`build.bat` 无警告通过
- [ ] `campus.exe` 能在本机跑通完整演示流程
- [ ] `release\` 目录结构与上表一致
- [ ] 干净目录（另一个盘）双击 `run.bat` 可运行
- [ ] 干净目录里保存一次，数据文件被正确更新
- [ ] 源码 zip 从 tag 导出，不含 exe / o / 缓存
- [ ] `版本说明.txt` 里的日期与 commit 正确
- [ ] README 的编译运行命令与实际一致
- [ ] 把 zip 解压到第三台机器（或同学电脑）复验一次