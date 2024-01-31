#include <iostream>

/**
 * (5) const 移除
 *
 */
namespace _nmsp1
{
    template <typename T>
    struct RemoveConst
    {
        using type = T;
    };

    template <typename T>
    struct RemoveConst<const T>
    {
        using type = T;
    };

    template <typename T>
    using RemoveConst_T = typename RemoveConst<T>::type;

} // namespace _nmsp1

int main(int argc, char const* argv[])
{
    _nmsp1::RemoveConst_T<const int> nca = 15; // int
    nca = 20;                                  // 可以重新赋值
    return 0;
}
