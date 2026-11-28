#include "utils.h"
#include <iostream>
#include <string>

int main() {
    const std::string original = "hello, cafe # ";
    const std::wstring wide = from_utf8(original);
    const std::string result = to_utf8(wide);

    std::cout << result << '\n';
    return result == original ? 0 : 1;


}
