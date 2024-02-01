#include <iostream>

/***
 * 5.3 使用了SFINAE特性的信息萃取
 *     SFINAE 替换失败，不是一个错误
 * (1) 用成员函数重载实现 is_default_constructible
 *     std::is_default_constructible: 推断一个类的对象是否能够被默认构造
 * (2) 用成员函数重载实现 is_convertible
 *     std::is_convertible: 判断能够从某个类型隐式的转换到另一个类型
 * (3) 用成员函数重载实现 is_class
 *     std::is_class: 是否是一个类类型（不是联合类型）
 * (4) 用成员函数重载实现 is_base_of
 *     std::is_base_of: 判断某个类是否是另一个类父类的类模板
 * (5) 用成员函数重载实现 is_default_constructible
 *     std::void_t: 能够检测到应用SFINAE特性时出现的非法类型
 */

namespace _nmsp1
{
    class A
    {
    };

    class B
    {
    public:
        B(int tmpval) {}
    };

    template <typename T1, typename T2>
    struct IsSameType : std::false_type
    {
    };

    template <typename T1>
    struct IsSameType<T1, T1> : std::true_type
    {
    };

    template <typename T>
    class IsDefConstructible
    {
    private:
        // 静态成员函数模板
        template <typename = decltype(T())>
        static std::true_type test(void*);

        template <typename = int>
        static std::false_type test(...); // 带有省略号形参的test具有最低优先级

    public:
        static constexpr bool value = IsSameType<decltype(test(nullptr)), std::true_type>::value;
    };

    template <typename T>
    class IsDefConstructibleHelper
    {
    private:
        // 静态成员函数模板
        template <typename = decltype(T())>
        static std::true_type test(void*);

        template <typename = int>
        static std::false_type test(...);

    public:
        using type = decltype(test(nullptr));
    };

    template <typename T>
    class IsDefConstructible2 : public IsDefConstructibleHelper<T>::type
    {
    };
} // namespace _nmsp1

namespace _nmsp2
{
    class A
    {
    };

    class B : public A
    {
    };

    template <typename FROM, typename TO>
    struct IsConvertibleHelper
    {
    private:
        static void testfunc(TO);

        template <typename = decltype(testfunc(std::declval<FROM>()))>
        static std::true_type test(void*);

        static std::false_type test(...);

    public:
        using type = decltype(test(nullptr));
    };

    template <typename FROM, typename TO>
    struct IsConvertible : IsConvertibleHelper<FROM, TO>::type
    {
    };

    template <typename FROM, typename TO>
    constexpr bool IsConvertible_V = IsConvertible<FROM, TO>::value;
} // namespace _nmsp2

namespace _nmsp3
{
    template <typename T>
    class IsClass
    {
    private:
        template <typename U>
        static std::integral_constant<bool, !std::is_union<U>::value> test(int U::*);

        template <typename>
        static std::integral_constant<bool, false> test(...);

    public:
        static constexpr bool value = _nmsp1::IsSameType<decltype(test<T>(nullptr)), std::integral_constant<bool, true>>::value;
    };
} // namespace _nmsp3

namespace _nmsp4
{
    template <typename Base, typename Derived>
    class IsBaseOf
    {
    private:
        template <typename T>
        static std::true_type test(T*);

        template <typename>
        static std::false_type test(void*);

        template <typename B, typename D>
        static auto test_middle() -> decltype(test<B>(static_cast<D*>(nullptr)));

    public:
        static constexpr bool value = _nmsp1::IsSameType<
            std::integral_constant<
                bool,
                std::is_class_v<Base> &&
                    std::is_class_v<Derived>&& decltype(test_middle<Base, Derived>())::value>,
            std::integral_constant<bool, true>>::value;
    };
} // namespace _nmsp4

namespace _nmsp5
{
    template <typename T, typename U = std::void_t<>>
    class IsDefConstructible : public std::false_type
    {
    };

    template <typename T>
    class IsDefConstructible<T, std::void_t<decltype(T())>> : public std::true_type
    {
    };

} // namespace _nmsp5

int main(int argc, char const* argv[])
{
    // std::cout << std::is_default_constructible<int>::value << std::endl;
    // std::cout << std::is_default_constructible<double>::value << std::endl;
    // std::cout << std::is_default_constructible<_nmsp1::A>::value << std::endl;
    // std::cout << std::is_default_constructible<_nmsp1::B>::value << std::endl;

    // std::cout << _nmsp1::IsDefConstructible<int>::value << std::endl;
    // std::cout << _nmsp1::IsDefConstructible<double>::value << std::endl;
    // std::cout << _nmsp1::IsDefConstructible<_nmsp1::A>::value << std::endl;
    // std::cout << _nmsp1::IsDefConstructible<_nmsp1::B>::value << std::endl;

    // std::cout << _nmsp1::IsDefConstructible2<int>::value << std::endl;
    // std::cout << _nmsp1::IsDefConstructible2<double>::value << std::endl;
    // std::cout << _nmsp1::IsDefConstructible2<_nmsp1::A>::value << std::endl;
    // std::cout << _nmsp1::IsDefConstructible2<_nmsp1::B>::value << std::endl;

    // std::cout << std::is_convertible<float, int>::value << std::endl;
    // std::cout << std::is_convertible<int, float>::value << std::endl;
    // std::cout << std::is_convertible<_nmsp2::A, _nmsp2::B>::value << std::endl;
    // std::cout << std::is_convertible<_nmsp2::B, _nmsp2::A>::value << std::endl;

    // std::cout << _nmsp2::IsConvertible<float, int>::value << std::endl;
    // std::cout << _nmsp2::IsConvertible<int, float>::value << std::endl;
    // std::cout << _nmsp2::IsConvertible<_nmsp2::A, _nmsp2::B>::value << std::endl;
    // std::cout << _nmsp2::IsConvertible<_nmsp2::B, _nmsp2::A>::value << std::endl;

    // std::cout << _nmsp2::IsConvertible_V<float, int> << std::endl;
    // std::cout << _nmsp2::IsConvertible_V<int, float> << std::endl;
    // std::cout << _nmsp2::IsConvertible_V<_nmsp2::A, _nmsp2::B> << std::endl;
    // std::cout << _nmsp2::IsConvertible_V<_nmsp2::B, _nmsp2::A> << std::endl;

    // std::cout << _nmsp3::IsClass<int>::value << std::endl;
    // std::cout << _nmsp3::IsClass<double>::value << std::endl;
    // std::cout << _nmsp3::IsClass<_nmsp2::A>::value << std::endl;
    // std::cout << _nmsp3::IsClass<_nmsp2::B>::value << std::endl;

    // std::cout << std::is_base_of<_nmsp2::A, _nmsp2::A>::value << std::endl;
    // std::cout << std::is_base_of<_nmsp2::B, _nmsp2::A>::value << std::endl;
    // std::cout << std::is_base_of<_nmsp2::A, _nmsp2::B>::value << std::endl;

    // std::cout << std::is_base_of_v<_nmsp2::A, _nmsp2::A> << std::endl;
    // std::cout << std::is_base_of_v<_nmsp2::B, _nmsp2::A> << std::endl;
    // std::cout << std::is_base_of_v<_nmsp2::A, _nmsp2::B> << std::endl;

    // std::cout << _nmsp4::IsBaseOf<_nmsp2::A, _nmsp2::A>::value << std::endl;
    // std::cout << _nmsp4::IsBaseOf<_nmsp2::B, _nmsp2::A>::value << std::endl;
    // std::cout << _nmsp4::IsBaseOf<_nmsp2::A, _nmsp2::B>::value << std::endl;

    std::cout << _nmsp5::IsDefConstructible<_nmsp1::A>::value << std::endl;
    std::cout << _nmsp5::IsDefConstructible<_nmsp1::B>::value << std::endl;
    return 0;
}