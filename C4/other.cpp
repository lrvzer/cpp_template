#include <iostream>

/**
 * (1) std::is_union / std::is_union_V: 用于判断某个类型是否是一个联合类型
 * (2) std::is_class / std::is_class_V: 用于判断某个类型是否是一个类类型（联合不是类类型）
 * (3) std::integral_constant
 */
namespace _nmsp1
{
    struct A
    {
    };

    union B
    {
        int num;
        char type;
    };

    class C;

} // namespace _nmsp1

int main(int argc, char const* argv[])
{
    // std::cout << std::is_union<_nmsp1::A>::value << std::endl; // 0
    // std::cout << std::is_union<_nmsp1::B>::value << std::endl; // 1

    // std::cout << std::is_union_v<_nmsp1::A> << std::endl; // 0
    // std::cout << std::is_union_v<_nmsp1::B> << std::endl; // 1

    // std::cout << std::is_class<_nmsp1::A>::value << std::endl; // 1
    // std::cout << std::is_class<_nmsp1::B>::value << std::endl; // 0
    // std::cout << std::is_class<_nmsp1::C>::value << std::endl; // 1

    // std::cout << std::integral_constant<int, 15>::value << std::endl; // 15
    // std::cout << std::integral_constant<bool, true>::value << std::endl; // 1

    std::integral_constant<bool, !std::is_union<_nmsp1::A>::value> myob1;
    std::cout << myob1.value << std::endl;
    return 0;
}