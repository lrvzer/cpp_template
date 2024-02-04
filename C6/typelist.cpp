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
 *
 * (2) 拓展操作接口（算法）
 * (2.1) 根据索引号查找typelist的某个元素(find)
 * (2.2) 遍历typelist找到sizeof值最大的元素(get_maxsize_type)
 * (2.3) 颠倒（反转）一个typelist中的元素的顺序(reverse)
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

    // find
    template <typename TPLT, unsigned int index_v>
    class find : public find<typename pop_front<TPLT>::type, index_v - 1>
    {
    };

    template <typename TPLT>
    class find<TPLT, 0> : public front<TPLT>
    {
    };

    // get_maxsize_type
    template <typename TPLT>
    class get_maxsize_type
    {
    private:
        using tl_first_elem = typename front<TPLT>::type;
        using tl_remain = typename pop_front<TPLT>::type;
        using tl_first_elem_rec = typename get_maxsize_type<tl_remain>::type;

    public:
        using type = typename std::conditional<
            sizeof(tl_first_elem) >= sizeof(tl_first_elem_rec), tl_first_elem, tl_first_elem_rec>::type;
    };

    template <>
    class get_maxsize_type<typelist<>>
    {
    public:
        using type = char;
    };

    // reverse
    template <typename TPLT, bool = is_empty<TPLT>::value>
    class reverse;

    template <typename TPLT>
    class reverse<TPLT, false>
    {
    private:
        using tl_first_elem = typename front<TPLT>::type;
        using tl_result_rec = typename reverse<typename pop_front<TPLT>::type>::type;

    public:
        using type = typename push_back<tl_result_rec, tl_first_elem>::type;
    };

    template <typename TPLT>
    class reverse<TPLT, true>
    {
    public:
        using type = typename TPLT;
    };
} // namespace tplt

namespace tplt2
{
    // 空typelist
    class NullTypelist
    {
    };

    template <typename T, typename U = NullTypelist>
    class Typelist
    {
    public:
        using Head = T; // Typelist中的第一个元素（列表头）
        using Tail = U; // Typelist中的其余元素（用到嵌套列表）
    };

    // 取得Typelist中的第一个元素(front)
    template <typename TPLT>
    class front
    {
    public:
        using type = typename TPLT::Head;
    };

    // size
    template <typename TPLT>
    class size;

    template <>
    class size<NullTypelist>
    {
    public:
        static inline size_t value = 0;
    };

    template <typename T, typename U>
    class size<Typelist<T, U>>
    {
    public:
        static inline size_t value = size<U>::value + 1;
    };

    // pop_front
    template <typename TPLT>
    class pop_front
    {
    public:
        using type = typename TPLT::Tail;
    };

    // push_front
    template <typename TPLT, typename NewElem>
    class push_front
    {
    public:
        using type = Typelist<NewElem, TPLT>;
    };

    // is_empty
    template <typename TPLT>
    class is_empty
    {
    public:
        static inline const bool value = false;
    };

    template <>
    class is_empty<NullTypelist>
    {
    public:
        static inline const bool value = true;
    };

    // find
    // template <typename TPLT, unsigned int index_v>
    // class find : public find<typename pop_front<TPLT>::type, index_v - 1>
    // {
    // };

    // template <typename TPLT>
    // class find<TPLT, 0> : public front<TPLT>
    // {
    // };

    template <typename TPLT, unsigned int index_v>
    class find;

    template <class Head, class Tail>
    class find<Typelist<Head, Tail>, 0>
    {
    public:
        using type = Head;
    };

    template <class Head, class Tail, unsigned int index_v>
    class find<Typelist<Head, Tail>, index_v>
    {
    public:
        using type = typename find<Tail, index_v - 1>::type;
    };

    // find_nostrict
    template <typename TPLT, unsigned int index_v, typename DefaultType = NullTypelist>
    class find_nostrict
    {
    public:
        using type = DefaultType;
    };

    template <typename Head, typename Tail, typename DefaultType>
    class find_nostrict<Typelist<Head, Tail>, 0, DefaultType>
    {
    public:
        using type = Head;
    };

    template <typename Head, typename Tail, unsigned int index_v, typename DefaultType>
    class find_nostrict<Typelist<Head, Tail>, index_v, DefaultType>
    {
    public:
        using type = typename find_nostrict<Tail, index_v - 1, DefaultType>::type;
    };

    template <typename Args>
    class TestTPClass
    {
    public:
        using Arg1 = typename find_nostrict<Args, 0>::type;
        using Arg2 = typename find_nostrict<Args, 1>::type;
        using Arg3 = typename find_nostrict<Args, 3>::type;

        void func(Arg1 val1, Arg2 val2)
        {
            std::cout << "func, val1 + val2 = " << val1 + val2 << std::endl;
        }
    };
} // namespace tplt2

using TPL_NM1 = tplt::typelist<int, double, float, char, bool>;
using TPL_NM2 = tplt::typelist<>;

#define MAC_TYPELIST1(T1)             tplt2::Typelist<T1, tplt2::NullTypelist>
#define MAC_TYPELIST2(T1, T2)         tplt2::Typelist<T1, MAC_TYPELIST1(T2)>
#define MAC_TYPELIST3(T1, T2, T3)     tplt2::Typelist<T1, MAC_TYPELIST2(T2, T3)>
#define MAC_TYPELIST4(T1, T2, T3, T4) tplt2::Typelist<T1, MAC_TYPELIST3(T2, T3, T4)>
// 根据此法可以定义出许多个参数的Typelist
using TPL_NM3 = MAC_TYPELIST3(int, double, char);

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

    // std::cout << tplt::is_empty<TPL_NM1>::value << std::endl; // 0
    // std::cout << tplt::is_empty<TPL_NM2>::value << std::endl; // 1

    // std::cout << typeid(tplt::find<TPL_NM1, 2>::type).name() << std::endl;
    // std::cout << typeid(tplt::find<TPL_NM2, 2>::type).name() << std::endl; // error 超出边界，编译就会报错

    // std::cout << typeid(tplt::get_maxsize_type<TPL_NM1>::type).name() << std::endl;
    // std::cout << typeid(tplt::reverse<TPL_NM1>::type).name() << std::endl;

    // std::cout << typeid(tplt2::front<TPL_NM3>::type).name() << std::endl;

    // std::cout << tplt2::size<TPL_NM3>::value << std::endl;
    // std::cout << tplt2::size<tplt2::NullTypelist>::value << std::endl;

    // std::cout << typeid(tplt2::pop_front<TPL_NM3>::type).name() << std::endl;

    // std::cout << typeid(tplt2::push_front<TPL_NM3, bool>::type).name() << std::endl;

    // std::cout << tplt2::is_empty<tplt2::NullTypelist>::value << std::endl;
    // std::cout << tplt2::is_empty<TPL_NM3>::value << std::endl;

    // std::cout << typeid(tplt2::find<TPL_NM3, 1>::type).name() << std::endl;

    // std::cout << typeid(tplt2::find_nostrict<TPL_NM3, 1>::type).name() << std::endl;
    // std::cout << typeid(tplt2::find_nostrict<TPL_NM3, 4>::type).name() << std::endl;

    tplt2::TestTPClass<MAC_TYPELIST2(int, int)> myodtpobj;
    myodtpobj.func(18, 19);
    return 0;
}
