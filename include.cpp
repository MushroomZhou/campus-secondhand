#pragma once

#include <array>
#include <cstddef>
#include <string>

// 固定类别与成色：输入校验、文件解析、统计共用同一套
inline constexpr std::array<const char*, 5> CATEGORIES = {
    "教材", "数码", "生活", "运动", "其他"
};

inline constexpr std::array<const char*, 4> CONDITIONS = {
    "全新", "九成新", "八成新", "七成新及以下"
};

inline constexpr std::array<const char*, 3> STATUS_NAMES = {
    "在售", "已预订", "已售出"
};

// 读整数，范围 [minVal, maxVal]，非法输入可重输
int readInt(const std::string& prompt, int minVal, int maxVal);

// 读价格：>0 且 <=99999.99，按两位小数四舍五入
double readPrice(const std::string& prompt);

// 读非空字符串；默认禁止英文逗号，默认最大 50 字节
std::string readNonEmpty(const std::string& prompt,
                         std::size_t maxLen = 50,
                         bool forbidComma = true);

// 读确认：y/yes/是 -> true；n/no/否 -> false
bool confirm(const std::string& prompt);

// 固定类别、固定成色、状态、日期
std::string readCategory(const std::string& prompt = "请输入类别");
std::string readCondition(const std::string& prompt = "请输入成色");
int readStatus(const std::string& prompt = "请输入状态");
std::string readDate(const std::string& prompt = "请输入日期");
