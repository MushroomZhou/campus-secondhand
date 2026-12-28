#ifndef INPUT_H
#define INPUT_H

#include <cstddef>
#include <string>
#include "item.h"   // 复用 Item、CATEGORIES、CONDITIONS、状态和价格范围

// 读整数，范围 [minVal, maxVal]，非法输入可重输
int readInt(const std::string& prompt, int minVal, int maxVal);

// 读价格：范围使用 item.h 的 MIN_PRICE ~ MAX_PRICE，保留两位小数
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

#endif // INPUT_H
