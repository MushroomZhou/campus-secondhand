# Release 打包说明

> 作者：B（王玥鑫）。本文档说明 Release 发布包的结构、出包与验证方法。M4 已于 2026-12-30 实跑出包并完成干净目录测试（实测数据见 `docs/M4-Release与干净目录测试记录.md`）。

## 一、M3 阶段已完成（准备工作）

| 项目 | 状态 | 说明 |
|------|------|------|
| 一键编译脚本 | 已完成 | `build.bat`，自动检测 8 个模块文件是否齐全，缺文件时明确提示缺谁的文件 |
| 启动脚本 | 已完成 | `run.bat`，先 `cd /d %~dp0` 再启动，解决"双击 exe 读不到数据"的经典问题 |
| 打包脚本 | 已完成 | `pack_release.bat`，生成 `release\campus-secondhand-v1.0\` 与同名 zip |
| B 模块独立编译脚本 | 已完成 | `tests\build_test_B.bat`，有 `list.cpp` 时用真的，没有再退回 `stub_list.cpp` |
| 编码统一 | 已完成 | 三个 bat 均 `chcp 65001`，编译参数统一 `-finput-charset=UTF-8 -fexec-charset=UTF-8` |
| 静态链接 | 已完成 | 编译加 `-static`，exe 拷到没装 MinGW 的电脑也能运行 |

**M4 状态（2026-12-30）**：`src/` 下 11 个模块源码均已合入 `main`，`pack_release.bat` 已升级并实跑通过——它会直接用 `-std=c++17 -O2 -Wall -Wextra -static` 重新编译 Release 版 `campus.exe`（约 2.94 MB，只依赖系统 DLL），自动拷贝 `run.bat`、`README.md`、`data\items.txt` 与 3 份说明文档，生成 UTF-8 的 `版本说明.txt`，再压缩成内部带单一顶层目录的 `campus-secondhand-v1.0.zip`（解压后得到完整文件夹，不会散文件）。脚本已处理 `g++` 不在 PATH 时自动寻找 Code::Blocks 自带 MinGW 路径，且批处理内嵌编码输出避开中文代码页与括号转义坑。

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
2. **相对路径原理验证**：在 cmd 里先切到别的目录，再用绝对路径运行 `campus.exe`（不走 `run.bat`），直接回车使用默认路径时会提示「文件打开失败：data/items.txt（文件不存在或没有读取权限），当前数据未改变。」但仍可正常进入菜单——这证明相对路径是相对**当前工作目录**而非 exe 目录，也说明统一用 `run.bat` 的必要性（补充实测：在资源管理器里直接双击 `campus.exe`，工作目录默认就是 exe 所在目录，所以也能正常读到同层 `data\items.txt`）；
3. 在干净目录里执行一次保存，确认 `data\items.txt` 被正确更新；
4. 确认没有依赖本机路径（把整个目录改名后仍能运行）。

这一步的意义：老师拿到的是 zip，不是你的开发目录。IDE 里能跑不等于解压后能跑。

### 步骤 6：源码 zip

从最终 tag 导出，而不是手动压缩工作目录（避免把 `.exe`、`.o`、IDE 缓存打进去）：

```bash
git archive --format=zip --prefix=campus-secondhand-src/ -o campus-secondhand-src.zip v1.0-final
```

**截至 2026-12-30 本仓库网页版操作现状与规范做法**：远程当前只有 `M1-design`、`M2-basic` 两个标签，尚未创建 `v1.0-final`（也没有 GitHub Releases）。用**纯网页**从最终标签导出官方源码 zip 的步骤如下：

1. 把所有最终代码与文档合入 `main` 后，打开仓库首页，点击右侧栏的 **Releases**（或页面顶部 **Add file** 旁的 **Releases** 入口），再点 **Draft a new release / Create a new release**。
2. 点击 **Choose a tag** 下拉框，输入 `v1.0-final`，选择 **+ Create new tag: v1.0-final on publish**（目标分支选 `main`）。
3. 发布标题填 `v1.0-final`，说明可附 M4 验收摘要；如需附上发布包，把 `campus-secondhand-v1.0.zip` 拖到 **Attach binaries by dropping them here or selecting them** 区域。
4. 点绿色按钮 **Publish release**，标签与 Release 即正式发布。
5. 在该 Release 页面下方 **Assets** 区域直接点击 **`Source code (zip)`**——这份 zip 就是 GitHub 官方**从 `v1.0-final` 标签精确导出**的源码包，自动不含 `.exe`、`.o` 和 `.git` 目录。
6. 备用方式：仓库首页左上角分支下拉框切换到 Tags → 选 `v1.0-final` → 点 **Code → Download ZIP**，得到的也是该标签的快照。

## 三、常见问题

| 现象 | 原因 | 解决 |
|------|------|------|
| `build.bat` 提示 missing | 模块还没提交 | 等对应成员推代码，或用 `tests\build_test_B.bat` 单独跑 B 的测试 |
| 编译报 `undefined reference to appendNode` | 没链接 `list.cpp` | 确认 `src\list.cpp` 存在且被 `src\*.cpp` 匹配到 |
| 双击 bat 一闪而过 | 脚本执行出错后 `pause` 被跳过 | 在 cmd 里手动运行 bat，看报错 |
| exe 在别的电脑报缺少 dll | 没加 `-static` | 检查编译命令是否漏了 `-static` |
| 干净目录里能启动但读不到数据 | 工作目录不对 | 用 `run.bat` 启动，或把 `data\` 放在 exe 同层 |
| 打包后 zip 里中文文件名乱码 | 压缩工具编码问题 | 用 PowerShell `Compress-Archive`（脚本已采用），不要用老版本 WinRAR |

## 四、M4 出包检查清单（2026-12-30 本机实测核对）

- [x] `src/` 11 个 cpp 齐全，`pack_release.bat` 内 `-O2 -Wall -Wextra -static` 编译零警告通过
- [x] `campus.exe` 在干净目录跑通加载、列表（合计 799.30 元）、统计、保存（写入 20 条）与退出流程
- [x] `release\` 目录结构与上表一致（`campus.exe`、`run.bat`、`README.md`、`版本说明.txt`、`data/items.txt` 与 `docs/` 三份说明）
- [x] 干净目录下通过 `run.bat` 启动并退出码为 0（含从外部工作目录启动验证 `cd /d %~dp0` 生效）
- [x] 干净目录里执行菜单 11 保存一次，提示「保存成功：共写入 20 条」，且原目录无 `.tmp`/`.bak` 残留
- [x] Release zip 解压后中文文件名无乱码；解压目录改为中文名称后运行仍正常
- [ ] 源码 zip 从 **`v1.0-final` 最终标签**导出（当前已提供基于最新 main 快照的官方源码候选 zip；标签需全组确认验收后在网页 Releases 创建，创建后按本文步骤 6 下载官方 `Source code (zip)` 即为最终版）
- [x] `版本说明.txt` 里的构建日期与编译器版本为实跑生成
- [x] README 与编译运行说明中的文件名、命令、测试项数与实际一致
- [ ] 把 zip 发给另一位组员电脑（无 MinGW 环境）双击 `run.bat` 交叉复验一次（本机静态依赖已验证，建议组内互测留截图）