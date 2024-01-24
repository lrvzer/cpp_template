#include <iostream>

/**
 * (1) 源码分析和常规范例
 * 功能：能够检测到应用SFINAE（替换失败并不是一个错误）特性时出现的非法类型
 * (1.1) 判定类中是否存在某个类型别名
 * (1.2) 判断类中是否存在某个成员变量
 * (1.3) 判断类中是否存在某个成员函数
 */
namespace _nmsp0
{
    struct NoInnerType
    {
        int m_i;
    };

    struct HasInnerType
    {
        using type = int; // 类型别名

        void func() {}
    };
} // namespace _nmsp0

namespace _nmsp1
{
    // 泛化版本
    template <typename T, typename U = std::void_t<>>
    struct HasTypeMem : std::false_type // struc默认是public，class默认是private继承
    {
    };

    // 特化版本
    template <typename T>
    struct HasTypeMem<T, std::void_t<typename T::type>> : std::true_type
    {
    };

#define _HAS_TYPE_MEN_(parMTpNm)                                                 \
    template <typename T, typename U = std::void_t<>>                            \
    struct HTM_##parMTpNm : std::false_type                                      \
    {                                                                            \
    };                                                                           \
    template <typename T>                                                        \
    struct HTM_##parMTpNm<T, std::void_t<typename T::parMTpNm>> : std::true_type \
    {                                                                            \
    };

    _HAS_TYPE_MEN_(type);
    _HAS_TYPE_MEN_(sizetype);

} // namespace _nmsp1

namespace _nmsp2
{
    // 泛化版本
    template <typename T, typename U = std::void_t<>>
    struct HasMember : std::false_type // struc默认是public，class默认是private继承
    {
    };

    // 特化版本
    template <typename T>
    struct HasMember<T, std::void_t<decltype(T::m_i)>> : std::true_type
    {
    };
} // namespace _nmsp2

namespace _nmsp3
{
    // 泛化版本
    template <typename T, typename U = std::void_t<>>
    // template <typename T, typename U = int>
    struct HasMemFunc : std::false_type // struc默认是public，class默认是private继承
    {
    };

    // 特化版本
    template <typename T>
    struct HasMemFunc<T, std::void_t<decltype(std::declval<T>().func())>> : std::true_type
    {
    };
} // namespace _nmsp3

int main(int argc, char const* argv[])
{
    // std::cout << _nmsp1::HasTypeMem<_nmsp0::NoInnerType>::value << std::endl;
    // std::cout << _nmsp1::HasTypeMem<_nmsp0::HasInnerType>::value << std::endl;

    // 宏定义使用
    // std::cout << _nmsp1::HTM_type<_nmsp0::NoInnerType>::value << std::endl;
    // std::cout << _nmsp1::HTM_type<_nmsp0::HasInnerType>::value << std::endl;

    // std::cout << _nmsp2::HasMember<_nmsp0::NoInnerType>::value << std::endl;  // HasMember<NoInnerType, void>
    // std::cout << _nmsp2::HasMember<_nmsp0::HasInnerType>::value << std::endl; // HasMember<HasInnerType, void>

    std::cout << _nmsp3::HasMemFunc<_nmsp0::NoInnerType>::value << std::endl;
    std::cout << _nmsp3::HasMemFunc<_nmsp0::HasInnerType>::value << std::endl;
    return 0;
}