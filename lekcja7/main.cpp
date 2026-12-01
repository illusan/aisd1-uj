#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "rpn.hpp"

void test_rpn() {
    std::vector<std::string> input1 { "2", "3", "+", "6", "*" };
    assert(rpn(input1) == 30);

    std::vector<std::string> input2 { "6", "2", "/" };
    assert(rpn(input2) == 3);

    std::vector<std::string> input3 { "+4", "-2", "-" };
    assert(rpn(input3) == 6);

    std::vector<std::string> input4 { "-6", "+2", "/" };
    assert(rpn(input4) == -3);

    std::vector<std::string> input5 { "42" };
    assert(rpn(input5) == 42);

    std::vector<std::string> input6 { "5", "1", "2", "+", "4", "*", "+", "3", "-" };
    assert(rpn(input6) == 14);

    std::vector<std::string> input7 { "7", "2", "/" };
    assert(rpn(input7) == 3);

    std::vector<std::string> input8 { "3", "10", "-" };
    assert(rpn(input8) == -7);
}

int main() {
    test_rpn();
    std::cout << "Wszystkie testy zakończone pomyślnie." << std::endl;
    return 0;
}
