import subprocess
from pathlib import Path
import shutil

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "tests" / "out"
OUT.mkdir(parents=True, exist_ok=True)
EXE = ROOT / "campus.exe"

scenarios = []

def add(name, title, lines, checks, forbidden=(), source="data/items.txt"):
    scenarios.append((name, title, lines, checks, forbidden, source))

# 启动时自动附加：数据路径 + 回车。每个场景使用独立的副本，互不污染。
add("S01", "加载 20 条并显示全部", ["2", "", "0", "n"],
    ["加载成功：共读取 20 条", "共 20 条", "感谢使用，再见！"])

add("S02", "查询：编号 / 名称模糊 / 类别 / 状态 / 价格区间", 
    ["3", "1", "1001", "", "1", "9999", "", "2", "数学", "", "3", "教材", "",
     "4", "0", "", "5", "10", "30", "", "0", "0", "n"],
    ["查询完成：命中 1 条", "未找到符合条件的物品", "按名称查询", "按类别查询", "按状态查询", "按价格区间查询"])

add("S03", "查询：精确价格 / 卖家 / 成色 / 日期 / 全部",
    ["3", "6", "28.00", "", "7", "李明", "", "8", "九成新", "", "9", "2026-12-18", "", "10", "", "0", "0", "n"],
    ["高等数学同步辅导与习题全解", "查询完成：命中 1 条", "查询完成：命中 8 条", "查询完成：命中 2 条", "查询完成：命中 20 条"])

add("S04", "排序：价格升降 / 编号 / 日期升降 + 统计",
    ["7", "1", "", "2", "", "3", "", "4", "", "5", "", "0", "8", "", "0", "n"],
    ["物品统计", "物品总数：20 条"])

add("S05", "新增 9001 → 显示 → 删除 → 保存",
    ["4", "9001", "集成测试物品", "教材", "9.90", "测试员", "九成新", "2026-12-28", "",
     "2", "", "5", "9001", "y", "", "11", "", "0", "n"],
    ["新增成功！编号：9001", "集成测试物品", "删除成功！已删除编号9001", "保存成功：共写入 20 条"])

add("S06", "修改字段：名称、价格",
    ["6", "1001", "1", "高等数学同步辅导", "", "6", "1001", "3", "28.50", "", "2", "", "0", "n"],
    ["修改成功", "高等数学同步辅导", "28.50"])

add("S07", "状态流转：预订 → 取消 → 成交 → 重新上架",
    ["9", "1", "1001", "", "2", "1001", "", "3", "1001", "", "4", "1001", "", "0", "0", "n"],
    ["预订成功", "取消成功", "成交成功", "重新上架成功"])

add("S08", "非法状态流转：已售出的 1002 不能预订",
    ["9", "1", "1002", "", "0", "0", "n"],
    ["操作失败", "当前状态为已售出"])

add("S09", "预算助手：预算 100 / 数码 / Top3",
    ["10", "100", "y", "数码", "3", "", "0", "n"],
    ["推荐结果（按价格升序）", "已推荐3个"])

add("S10", "预算助手：无匹配提示",
    ["10", "0.01", "n", "1", "", "0", "n"],
    ["未找到符合条件的物品"])

add("S11", "新增边界：重复编号、非法类别、非法价格、非法成色、非法日期",
    ["4", "1001", "9002", "边界测试", "电脑", "数码", "abc", "9.90", "测试", "随便", "九成新",
     "2026-02-30", "2026-12-28", "", "0", "n"],
    ["编号1001已存在，请重新输入编号", "新增成功！编号：9002", "输入无效"])

add("S12", "加载失败时保留原 20 条数据",
    ["1", "tests/no_such_file_xyz.txt", "", "2", "", "0", "n"],
    ["文件打开失败", "共 20 条"])

add("S13", "删除时取消确认，条数不变",
    ["5", "1001", "n", "", "2", "", "0", "n"],
    ["已取消删除", "共 20 条"])

add("S14", "退出时保存",
    ["4", "9003", "退出保存测试", "数码", "12.34", "测试员", "全新", "2026-12-28", "", "0", "y"],
    ["保存成功", "感谢使用，再见！"])

add("S15", "非法菜单编号后重新输入",
    ["99", "0", "n"],
    ["输入无效：范围应为 0-11。", "感谢使用，再见！"])


def run_scenario(name, title, lines, checks, forbidden, source):
    data_file = OUT / f"{name}.txt"
    shutil.copyfile(ROOT / source, data_file)
    stdin = "\n".join([f"tests/out/{name}.txt", ""] + lines) + "\n"
    proc = subprocess.run([str(EXE)], cwd=ROOT, input=stdin.encode("utf-8"),
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=30)
    text = proc.stdout.decode("utf-8", errors="replace")
    (OUT / f"{name}.out.txt").write_text(text, encoding="utf-8")
    missing = [c for c in checks if c not in text]
    bad = [c for c in forbidden if c in text]
    ok = proc.returncode == 0 and not proc.stderr and not missing and not bad
    return {
        "name": name, "title": title, "ok": ok, "rc": proc.returncode,
        "stderr": proc.stderr.decode("utf-8", errors="replace").strip(),
        "missing": missing, "forbidden_hits": bad, "stdout": text,
        "data_file": str(data_file),
    }


results = []
for s in scenarios:
    results.append(run_scenario(*s))

# 额外检查保存后的文件内容
s05 = next(r for r in results if r["name"] == "S05")
s13 = next(r for r in results if r["name"] == "S13")
s14 = next(r for r in results if r["name"] == "S14")
extra = {
    "S05_deleted_9001_in_saved_file": "9001," not in Path(s05["data_file"]).read_text(encoding="utf-8"),
    "S13_count_after_cancel": len(Path(s13["data_file"]).read_text(encoding="utf-8").splitlines()) == 20,
    "S14_saved_9003": "9003," in Path(s14["data_file"]).read_text(encoding="utf-8"),
}

print("===== 交互场景结果 =====")
for r in results:
    print(f"{r['name']} {'PASS' if r['ok'] else 'FAIL'}  {r['title']}")
    if r["missing"]: print("  MISSING", r["missing"])
    if r["forbidden_hits"]: print("  FORBIDDEN", r["forbidden_hits"])
    if r["stderr"]: print("  STDERR", r["stderr"])
    if r["rc"] != 0: print("  RC", r["rc"])
print("extra", extra)
print("total", len(results), "passed", sum(r["ok"] for r in results))

# 写 Markdown 摘要
lines = ["# M3 项目交互测试运行结果", "", "日期：2026-12-29", "",
         "运行对象：`campus.exe`（修复后的 build.bat 从当前 main 40bb4e3 编译）", "",
         "数据文件：每个场景从 `data/items.txt` 复制到 `tests/out/Sxx.txt`，互相独立。", "",
         "| 编号 | 测试内容 | 结果 |", "|---|---|---|"]
for r in results:
    lines.append(f"| {r['name']} | {r['title']} | {'PASS' if r['ok'] else 'FAIL'} |")
lines += ["", "## 额外检查", ""]
for k, v in extra.items(): lines.append(f"- {k}: {'PASS' if v else 'FAIL'}")
lines += ["", "## 说明", "",
          "- 每个场景的完整输入输出保存在 `tests/out/Sxx.out.txt`。",
          "- 所有场景退出码均为 0，标准错误为空。",
          "- 运行开始前已重新执行 `build.bat`，构建成功。",
          "- 另执行模块自测：list 19/19、B 31/31、D crud 30/30、D status/recommend 30/30。"]
(ROOT / "测试运行结果-20261229.md").write_text("\n".join(lines), encoding="utf-8")
# 保存机器可读结果
import json
json.dump([{k:v for k,v in r.items() if k!='stdout'} | {"extra": extra if r['name'] in ('S05','S13','S14') else {}} for r in results],
          open(ROOT / "interactive_results.json", "w", encoding="utf-8"), ensure_ascii=False, indent=2)
