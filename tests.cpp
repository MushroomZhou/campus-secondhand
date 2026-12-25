#include "input.h"

#include <iostream>

int main()
{
    std::cout << "输入模块测试驱动\n";

    int x = readInt("请输入整数", 1, 10);
    std::cout << "readInt = " << x << "\n";

    double p = readPrice("请输入价格");
    std::cout << "readPrice = " << p << "\n";

    std::string name = readNonEmpty("请输入物品名称", 50, true);
    std::cout << "readNonEmpty = " << name << "\n";

    bool ok = confirm("是否确认");
    std::cout << "confirm = " << (ok ? "true" : "false") << "\n";

    std::string category = readCategory();
    std::cout << "readCategory = " << category << "\n";

    std::string condition = readCondition();
    std::cout << "readCondition = " << condition << "\n";

    int status = readStatus();
    std::cout << "readStatus = " << status << "\n";

    std::string date = readDate();
    std::cout << "readDate = " << date << "\n";

    return 0;
}
