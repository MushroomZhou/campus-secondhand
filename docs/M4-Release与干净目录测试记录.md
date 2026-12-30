# M4 Release 出包与干净空白目录测试记录

- 测试日期：2026-12-30
- 测试人：B（王玥鑫）
- 基准代码：GitHub `main` 分支最新提交 `ff71981`（含本人已上传的 M3 fileio 边界校验加固与界面文档）+ 本次 M4 脚本与文档修订
- 构建机器：Windows 11，Code::Blocks 25.03 自带 MinGW（`C:\Program Files\CodeBlocks\MinGW\bin\g++.exe`，版本 **g++ 14.2.0**）

## 一、Release 编译参数与产物指纹

编译命令（由 `pack_release.bat` 自动执行）：

```bat
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src\*.cpp -o campus.exe -static -finput-charset=UTF-8 -fexec-charset=UTF-8
```

- `-O2`：Release 优化开启；`-static`：静态链接 C++/GCC 运行库。
- `-finput-charset=UTF-8 -fexec-charset=UTF-8`：源文件与控制台运行编码统一为 UTF-8，配合程序首行 `initConsole()` 保证中文不乱码。
- **编译警告数：0**（`warning:` 计数为 0）。
- 产物 `campus.exe` 大小：**2,942,757 字节**（约 2.81 MiB / 2.94 MB）。
- 产物 `campus.exe` SHA256：`1FC2D28FF11FDE6FBCC3F6E22E89E05598131EFA6EB836A0A41319C73447B868`
- 发布压缩包 `campus-secondhand-v1.0.zip` 大小：**663,007 字节**（约 647 KB）。
- 发布压缩包 `campus-secondhand-v1.0.zip` SHA256：`4C2C17A45B0C05F4352DDB33BE950BFFC838937BD3FEF29DDD963C53D84B695C`

### 跨机运行依赖检查（`objdump -p campus.exe`）

查看 PE 导入表 `DLL Name`，`campus.exe` 只依赖：

- `KERNEL32.dll`（Windows 核心库）
- `api-ms-win-crt-convert/environment/filesystem/heap/locale/math/private/runtime/stdio/string/time/utility-l1-1-0.dll`（Windows 10/11 系统自带的通用 C 运行库 UCRT）

**未依赖 `libstdc++-6.dll`、`libgcc_s_*.dll`、`libwinpthread-1.dll` 等任何 MinGW 外部 DLL**，因此拷到没装 Code::Blocks / MinGW 的干净 Windows 10/11 电脑也能直接运行。

## 二、发布包结构核对

将 `campus-secondhand-v1.0.zip` 解压到全新创建的空目录，得到单一顶层文件夹 `campus-secondhand-v1.0/`，内部**恰好 8 个文件**，中文文件名（`版本说明.txt` 及 docs 文件名）无乱码：

```text
campus-secondhand-v1.0/
├── campus.exe
├── README.md
├── run.bat
├── 版本说明.txt
├── data/
│   └── items.txt
└── docs/
    ├── AI使用说明.md
    ├── 数据文件格式.md
    └── 编译运行说明.md
```

## 三、干净空白目录实测过程与结果

### 测试 A：`run.bat` 跨工作目录端到端启动与菜单流程（核心验收）

- 目录环境：把上述 zip 解压到全新空目录（不在源码仓库内，旁边没有任何 `.cpp`/编译器配置）。
- 启动方式：故意把当前工作目录设为**上一级外部目录**，再调用该目录里的 `run.bat`（检验脚本内 `cd /d "%~dp0"` 是否把工作目录切回程序目录）。
- 输入流程：启动路径直接回车（默认 `data/items.txt`）→ 回车继续 → 菜单 `2`（显示全部物品）→ 回车继续 → 菜单 `8`（统计信息）→ 回车继续 → 菜单 `11`（保存数据）→ 回车继续 → 菜单 `0`（退出）→ `n`（不再重复保存直接退出）。
- 实测关键输出摘录：

```text
加载成功：共读取 20 条，跳过 0 条。
共 20 条（在售 15 / 已预订 3 / 已售出 2），合计 799.30 元
===== 物品统计 =====
保存成功：共写入 20 条到 data/items.txt。
感谢使用，再见！
```

- 退出结果：`run.bat` 最终返回码 **`RUN_BAT_EXIT=0`**（正常退出，未卡死、未报错退出）。
- 落盘检查：保存后 `data\items.txt` 为 **1367 字节**（20 条完整写回），`data\` 目录下 `.tmp` / `.bak` 临时或备份残留文件数为 **0**（原子保存替换成功并清理完毕）。

### 测试 B：zip 解压目录重命名为中文目录后运行

- 在另一干净空目录解压 zip，把顶层文件夹改名为中文名称（如 `重命名后的发布目录`），仍通过 `run.bat` 启动：正常加载 20 条、打印列表合计 799.30 元，退出码 0。

### 测试 C（对照组）：不走 `run.bat`，从错误工作目录直接调用 `campus.exe`

- 工作目录停留在上级空目录，直接用绝对路径调用 `campus.exe`，路径提示处直接回车：正确输出
  `文件打开失败：data/items.txt（文件不存在或没有读取权限），当前数据未改变。`
  随后主菜单仍正常进入、可正常选择退出（退出码 0）。
- 该对照结果说明：找不到默认数据的根因是**相对路径相对当前工作目录解析**，并非程序故障；因此发布说明统一引导双击 `run.bat`（脚本先切到自身目录），在资源管理器直接双击 `campus.exe` 时因默认工作目录也是 exe 所在目录通常同样能读取。

## 四、结论

任务 1（Release exe）、任务 2（`run.bat`）、任务 3（干净空白目录 `exe + run.bat` 运行验证）均已实测达标。`run.bat` 与 `pack_release.bat` 均为纯 ASCII 批处理并配 CRLF 换行，规避中文系统代码页问题；中文文件名复制与压缩通过脚本内编码调用 PowerShell 完成，长期可复用。
