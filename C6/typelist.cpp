#include <iostream>

/**
 * @brief typelist
 * (1) 设计和基本操作接口（算法）
 * (1.1) 取得typelist中的第一个元素(front)
 * (1.2) 取得typelist中的元素数量(size)
 * (1.3) 从typelist中移出第一个元素(pop_front)
 * (1.4) 向typelist的开头和结尾插入一个元素(push_front, push_back)
 * (1.5) 替换typelist的开头元素(replace_front)
 * (1.5) 判断typelist是否为空(is_empty)
 */
namespace tplt
{
    template <typename... T> // T代表typelist中装的一包类型
    class typelist
    {
    };

    // 泛化版本
    template <typename TPLT>
    class front;

    // 特化版本，先书写front后面尖括号中的内容（这个内容必须遵从泛化版本中template中的内容来书写），
    //         再根据尖括号中用到的内容来填补template中的内容
    template <typename FirstElem, typename... OtherElem>
    class front<typelist<FirstElem, OtherElem...>>
    {
    public:
        using type = FirstElem;
    };

    // size
    template <typename TPLT>
    class size;

    template <typename... Args>
    class size<typelist<Args...>>
    {
    public:
        static inline size_t value = sizeof...(Args);
    };

    // pop_front
    template <typename TPLT>
    class pop_front;

    template <typename FirstElem, typename... OtherElem>
    class pop_front<typelist<FirstElem, OtherElem...>>
    {
    public:
        using type = typelist<OtherElem...>;
    };

    // push_front
    template <typename TPLT, typename NewElem>
    class push_front;

    template <typename... Elems, typename NewElem>
    class push_front<typelist<Elems...>, NewElem>
    {
    public:
        using type = typelist<NewElem, Elems...>;
    };

    // push_back
    template <typename TPLT, typename NewElem>
    class push_back;

    template <typename... Elems, typename NewElem>
    class push_back<typelist<Elems...>, NewElem>
    {
    public:
        using type = typelist<Elems..., NewElem>;
    };

    // replace_front
    template <typename TPLT, typename NewElem>
    class replace_front;

    template <typename FirstElem, typename... OtherElem, typename NewElem>
    class replace_front<typelist<FirstElem, OtherElem...>, NewElem>
    {
    public:
        using type = typelist<NewElem, OtherElem...>;
    };

    // is_empty
    template <typename TPLT>
    class is_empty
    {
    public:
        static inline const bool value = false;
    };

    template <>
    class is_empty<typelist<>>
    {
    public:
        static inline const bool value = true;
    };
} // namespace tplt

using TPL_NM1 = tplt::typelist<int, double, float, char, bool>;
using TPL_NM2 = tplt::typelist<>;

int main(int argc, char const* argv[])
{
    // std::cout << typeid(tplt::front<TPL_NM1>::type).name() << std::endl;
    // std::cout << typeid(tplt::front<TPL_NM2>::type).name() << std::endl;  // error

    // std::cout << tplt::size<TPL_NM1>::value << std::endl; // 5
    // std::cout << tplt::size<TPL_NM2>::value << std::endl; // 0

    // std::cout << typeid(tplt::pop_front<TPL_NM1>::type).name() << std::endl;
    // std::cout << typeid(tplt::pop_front<TPL_NM2>::type).name() << std::endl; // error

    // std::cout << typeid(tplt::push_front<TPL_NM1, bool>::type).name() << std::endl;
    // std::cout << typeid(tplt::push_front<TPL_NM2, bool>::type).name() << std::endl;

    // std::cout << typeid(tplt::push_back<TPL_NM1, bool>::type).name() << std::endl;
    // std::cout << typeid(tplt::push_back<TPL_NM2, bool>::type).name() << std::endl;

    // using TmpType = tplt::push_front<tplt::pop_front<TPL_NM1>::type, long long>::type;
    // std::cout << typeid(TmpType).name() << std::endl;

    // std::cout << typeid(tplt::replace_front<TPL_NM1, long long>::type).name() << std::endl;

    std::cout << tplt::is_empty<TPL_NM1>::value << std::endl; // 0
    std::cout << tplt::is_empty<TPL_NM2>::value << std::endl; // 1
    return 0;
}
