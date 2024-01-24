#include <iostream>

/**
 * std::conditional
 * C++11引入的类模板，表示的是一种编译器的分支逻辑
 */

int main(int argc, char const* argv[])
{
    // std::conditional<true, int, double>::type tmp1;  // int
    // std::conditional<false, int, double>::type tmp2; // double

    // std::cout << "tmp1 type: " << typeid(decltype(tmp1)).name() << std::endl;
    // std::cout << "tmp2 type: " << typeid(decltype(tmp2)).name() << std::endl;

    constexpr int j = 35;

    std::conditional<
        (j > 100),
        double,
        std::conditional<
            (j > 80),
            float,
            std::conditional<(j > 40), int, char>::type>::type>::type tsvar;
    std::cout << "tsvar type: " << typeid(decltype(tsvar)).name() << std::endl;
    return 0;
}