#include <iostream>
#include <typeinfo>
#include <utility>

namespace _nmsp3
{
    template <typename INTSEQ, unsigned int NewElem>
    struct IntSeq_PushFront;

    template <typename T, unsigned int... Elems, unsigned int NewElem>
    struct IntSeq_PushFront<std::integer_sequence<T, Elems...>, NewElem>
    {
        using type = std::integer_sequence<T, NewElem, Elems...>;
    };

    // 泛化版本
    template <typename T, unsigned int N, unsigned Count = 1>
    struct Integer_Sequence_Reverse
    {
        // 依次遍历出4,3,2,1，往末尾插入元素，引入IntSeq_PushFront
        using type = typename IntSeq_PushFront<typename Integer_Sequence_Reverse<T, N - 1>::type, N - Count>::type;
    };

    // 特化版本
    template <typename T, unsigned int N> // 意味着递归到1,停止
    struct Integer_Sequence_Reverse<T, N, N>
    {
        using type = std::integer_sequence<T, N - 1>;
    };

    // 定义别名模板
    template <typename T, unsigned int N>
    using Integer_Sequence_Reverse_T = typename Integer_Sequence_Reverse<T, N>::type;
} // namespace _nmsp3

/**
 * 将一个数字重复多次生成一个类型Repeat_Integer
 * 使用递归继承
 */
namespace _nmsp4
{
    // 泛化版本
    template <std::size_t Num, std::size_t RepeatTime, typename INTSEQ = std::integer_sequence<std::size_t>>
    class Repeat_Integer;

    // 特化版本1
    template <std::size_t Num, std::size_t RepeatTime, std::size_t... index>
    class Repeat_Integer<Num, RepeatTime, std::integer_sequence<std::size_t, index...>>
        : public Repeat_Integer<Num, RepeatTime - 1, std::integer_sequence<std::size_t, index..., Num>>
    {
    };

    // 特化版本2，用于结束递归
    template <std::size_t Num, std::size_t... index>
    class Repeat_Integer<Num, 0, std::integer_sequence<std::size_t, index...>>
    {
    public:
        using type = std::integer_sequence<std::size_t, index...>;
    };

    // 定义别名模板
    template <std::size_t Num, std::size_t RepeatTime>
    using Repeat_Integer_T = typename Repeat_Integer<Num, RepeatTime>::type;
} // namespace _nmsp4

int main(int argc, char const* argv[])
{
    // _nmsp3::Integer_Sequence_Reverse_T<int, 4> tmpObj4;
    // std::cout << typeid(decltype(tmpObj4)).name() << std::endl;

    _nmsp4::Repeat_Integer<1, 4> tmpObj5;
    std::cout << typeid(decltype(tmpObj5)).name() << std::endl;

    _nmsp4::Repeat_Integer<1, 4, std::integer_sequence<std::size_t, 12, 18, 19>> tmpObj6;
    std::cout << typeid(decltype(tmpObj6)).name() << std::endl;
    return 0;
}