#include <iostream>
#include <vector>

/**
 * (1) 借助void_t和declval实现is_copy_assignable
 * C++标准库中的类模板is_copy_assignable，用来判断一个类对象是否能够进行拷贝赋值
 * (2) 综合案例
 * 
 * 注意：如果要实例化某个模板，则实例化是不应该失败（编译错误）
 */
namespace _nmsp1
{
    class ACPABL
    {
    };

    class BCPABL
    {
    public:
        BCPABL& operator=(const BCPABL& another)
        {
            // ...
            return *this;
        }
    };

    class CCPABL
    {
    public:
        CCPABL& operator=(const CCPABL& another) = delete;
    };
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename T, typename U = std::void_t<>>
    struct IsCopyAssignable : std::false_type
    {
    };

    template <typename T>
    struct IsCopyAssignable<T, std::void_t<decltype(std::declval<T&>() = std::declval<const T&>())>> //  (T&).operator=(const T&)
        : std::true_type
    {
    };

} // namespace _nmsp2

namespace _nmsp3
{
    // 希望通过SFIMAE特性检一下两个类型的对象之间到底能不能相加
    template <typename T, typename U, typename V = std::void_t<>>
    struct if_can_add : std::false_type
    {
    };

    template <typename T, typename U>
    struct if_can_add<T, U, std::void_t<decltype(std::declval<T>() + std::declval<U>())>> : std::true_type
    {
    };

    // template <typename T, typename U>
    // struct VecAddResult
    // {
    //     // using type = decltype(T() + U()); // 把类型推导交给了编译器来做 v1
    //     using type = decltype(std::declval<T>() + std::declval<U>()); // 把类型推导交给了编译器来做 v2
    // };

    template <typename T, typename U, bool if_can_do = if_can_add<T, U>::value>
    struct VecAddResult
    {
        using type = decltype(std::declval<T>() + std::declval<U>()); // 把类型推导交给了编译器来做 v3
    };

    template <typename T, typename U>
    struct VecAddResult<T, U, false>
    {
    };

    // 简化
    template <typename T, typename U>
    using VecAddResult_tu = typename VecAddResult<T, U>::type;

    template <typename T, typename U>
    // std::vector<T> operator+(const std::vector<T> vec1, const std::vector<U> vec2)
    // std::vector<typename VecAddResult<T, U>::type> operator+(const std::vector<T> vec1, const std::vector<U> vec2)
    std::vector<VecAddResult_tu<T, U>> operator+(const std::vector<T> vec1, const std::vector<U> vec2)
    {
        std::vector<typename VecAddResult<T, U>::type> tmpvec;
        return tmpvec;
    }

    struct elemC
    {
        elemC& operator+(const elemC& e) {}
    };

} // namespace _nmsp3

int main(int argc, char const* argv[])
{
    // _nmsp1::ACPABL aobj1;
    // _nmsp1::ACPABL aobj2;
    // aobj1 = aobj2;

    // _nmsp1::BCPABL bobj1;
    // _nmsp1::BCPABL bobj2;
    // bobj1 = bobj2;

    // _nmsp1::CCPABL cobj1;
    // _nmsp1::CCPABL cobj2;
    // cobj1 = cobj2; // error

    // std::cout << "int: " << std::is_copy_assignable<int>::value << std::endl;
    // std::cout << "ACPABL: " << std::is_copy_assignable<_nmsp1::ACPABL>::value << std::endl;
    // std::cout << "BCPABL: " << std::is_copy_assignable<_nmsp1::BCPABL>::value << std::endl;
    // std::cout << "CCPABL: " << std::is_copy_assignable<_nmsp1::CCPABL>::value << std::endl;

    // std::cout << "int: " << _nmsp2::IsCopyAssignable<int>::value << std::endl;
    // std::cout << "ACPABL: " << _nmsp2::IsCopyAssignable<_nmsp1::ACPABL>::value << std::endl;
    // std::cout << "BCPABL: " << _nmsp2::IsCopyAssignable<_nmsp1::BCPABL>::value << std::endl;
    // std::cout << "CCPABL: " << _nmsp2::IsCopyAssignable<_nmsp1::CCPABL>::value << std::endl;

    // int i = int(); // 定义一个int类型的变量，而且这种定义方式会把i的初值设置为0；
    // i = 5;
    // double d = double(); // 定义一个double类型的变量，而且这种定义方式会把d的初值设置为0.0；
    // d = 13.6;

    // std::vector<int> veca;
    // std::vector<double> vecd;
    // _nmsp3::operator+(veca, vecd);

    std::vector<_nmsp3::elemC> veca;
    std::vector<_nmsp3::elemC> vecd;
    _nmsp3::operator+(veca, vecd);
    return 0;
}