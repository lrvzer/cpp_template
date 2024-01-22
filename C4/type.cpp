#include <iostream>

/**
 * @brief
 * a) std::true_type: true, std::false_type: false
 * b) 一般当作基类被继承，当作为基类被继承是，派生类也就具备了真或假的这种性质
 */
namespace _nmsp1
{
    // 模拟
    template <bool var>
    struct BoolConstant
    {
        using type = BoolConstant;
        static constexpr bool value = var;
    };

    using TrueType = BoolConstant<true>;
    using FlaseType = BoolConstant<false>;

    template <typename T, bool val>
    struct AClass
    {
        AClass()
        {
            std::cout << "AClass::AClass()" << std::endl;
            // if constexpr (val)
            // {
            //     T tmpa = 15;
            //     std::cout << "True" << std::endl;
            // }
            // else
            // {
            //     T tmpa = "abc"; // int tmpa = "abc"; 使用if constexpr解决
            //     std::cout << "False" << std::endl;
            // }

            AClassEx(BoolConstant<val>()); // 创建一个临时对象
        }

        void AClassEx(TrueType )
        {
            T tmpa = 15;
        }

        void AClassEx(FlaseType)
        {
            T tmpa = "abc";
        }
    };
} // namespace _nmsp1

int main()
{
    // _nmsp1::TrueType func1();
    // _nmsp1::FlaseType func2();

    _nmsp1::AClass<int, true> temObj1;
    _nmsp1::AClass<std::string, false> temObj2;
    return 0;
}