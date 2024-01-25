#include <iostream>
#include <typeinfo>

/**
 * std::remove_all_extents
 * C++11引入的类模板，能力是，把一个数组中的数组类型部分移除掉，只保留元素类型
 */

int main(int argc, char const* argv[])
{
    float a[12];     // b的类型float[12]
    int b[5][8];     // b的类型int[5][8]
    char c[5][8][2]; // b的类型char[5][8][2]

    std::cout << typeid(std::remove_all_extents<decltype(a)>::type).name() << std::endl;
    std::cout << typeid(std::remove_all_extents<decltype(b)>::type).name() << std::endl;
    std::cout << typeid(std::remove_all_extents<decltype(c)>::type).name() << std::endl;
    return 0;
}