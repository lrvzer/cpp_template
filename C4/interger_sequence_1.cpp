#include <iostream>
#include <typeinfo>
#include <utility>

namespace _nmsp1
{
    template <typename T, T... Ints>
    struct interger_sequence
    {
        using value_type = T;

        static constexpr size_t size() noexcept
        {
            return sizeof...(Ints);
        }
    };
} // namespace _nmsp1

namespace _nmsp2
{
    template <typename INTSEQ, unsigned int NewElem>
    struct IntSeq_PushBack;

    template <typename T, unsigned int... Elems, unsigned int NewElem>
    struct IntSeq_PushBack<std::integer_sequence<T, Elems...>, NewElem>
    {
        using type = std::integer_sequence<T, Elems..., NewElem>;
    };

    // 泛化版本
    template <typename T, unsigned int N>
    struct Integer_Sequence
    {
        // 依次遍历出4,3,2,1，往末尾插入元素，引入IntSeq_PushBack
        using type = typename IntSeq_PushBack<typename Integer_Sequence<T, N - 1>::type, N - 1>::type;
    };

    // 特化版本
    template <typename T> // 意味着递归到1,停止
    struct Integer_Sequence<T, 1>
    {
        using type = std::integer_sequence<T, 0>;
    };

    // 定义别名模板
    template <typename T, unsigned int N>
    using Integer_Sequence_T = typename Integer_Sequence<T, N>::type;
} // namespace _nmsp2

int main(int argc, char const* argv[])
{
    std::make_integer_sequence<int, 5> tmpObj;
    std::cout << typeid(decltype(tmpObj)).name() << std::endl; // struct std::integer_sequence<int,0,1,2,3,4>

    std::make_index_sequence<4> tmpObj2;
    std::cout << typeid(decltype(tmpObj2)).name() << std::endl; // struct std::integer_sequence<unsigned __int64,0,1,2,3>

    _nmsp2::Integer_Sequence_T<int, 4> tmpObj3;
    std::cout << typeid(decltype(tmpObj3)).name() << std::endl; // struct std::integer_sequence<int,0,1,2,3>
    return 0;
}