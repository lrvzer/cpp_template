#include <iostream>
#include <typeinfo>

/***
 * (1) 元组基本概念、基础代码的设计与实现
 * (1.1) 泛化、特化、构造函数的实现
 * (1.2) 拷贝构造函数和拷贝构造函数模板的实现
 *       拷贝构造函数模板永远不可能成为拷贝构造函数
 *       当两个元素了类型不同时，构造元素（对象）时，使用的是拷贝构造函数模板，而不是拷贝构造函数。
 * (1.3) 实现获取tuple中元素的get接口
 * (1.4) std::make_tuple的实现
 * (1.5) 小结
 */
namespace tpl
{
    // HasMemFunc
    template <typename T, typename U = std::void_t<>>
    struct HasMemFunc : std::false_type
    {
    };

    template <typename T>
    struct HasMemFunc<T, std::void_t<decltype(std::declval<T>().myfunc_MTL())>> : std::true_type
    {
    };

    // ---------
    template <typename... Types>
    class TuplE;

    template <typename First, typename... Others>
    class TuplE<First, Others...>
    {
    public:
        First first;
        TuplE<Others...> others;

    public:
        TuplE()
        {
        }

        // 构造函数模板
        template <typename C_First, typename... C_Others, typename = std::enable_if_t<!HasMemFunc<C_First>::value>>
        TuplE(C_First&& parf, C_Others&&... paro) : first(std::forward<C_First>(parf)), others(std::forward<C_Others>(paro)...)
        {
            std::cout << "TuplE(C_First&& parf, C_Others&&... paro)" << std::endl;
        }

        // 拷贝构造函数
        // TuplE(TuplE<First, Others...>& tmptpl) : first(tmptpl.first), others(tmptpl.others)
        TuplE(const TuplE<First, Others...>& tmptpl) : first(tmptpl.first), others(tmptpl.others)
        {
            std::cout << "TuplE(const Tuple<First, Others...>& tmptpl)" << std::endl;
        }

        // 拷贝构造函数模板
        template <typename C_First, typename... C_Others>
        TuplE(const TuplE<C_First, C_Others...>& tmptpl) : first(tmptpl.first), others(tmptpl.others)
        {
            std::cout << "TuplE(const TuplE<C_First, C_Others...>& tmptpl)" << std::endl;
        }

    public:
        void myfunc_MTL()
        {
        }
    };

    // 特化版本2：支持tuplE<> t; 不需要存储任何数据
    template <>
    class TuplE<>
    {
    public:
        TuplE()
        {
            m_sign = 0;
            std::cout << "TuplE<>" << std::endl;
        }

        TuplE(const TuplE<>&)
        {
            m_sign = 100;
            std::cout << "TuplE(const TuplE<>&)" << std::endl;
        }

        int m_sign; // 方便代码调试
    };
} // namespace tpl

namespace tpl
{
    template <int index>
    class TPLGetIdx
    {
    public:
        template <typename First, typename... Others>
        static auto myget(const TuplE<First, Others...>& tmptpl)
        {
            return TPLGetIdx<index - 1>::myget(tmptpl.others);
        }
    };

    template <>
    class TPLGetIdx<0>
    {
    public:
        template <typename First, typename... Others>
        static auto myget(const TuplE<First, Others...>& tmptpl)
        {
            return tmptpl.first;
        }
    };

    // 函数模板
    template <int index, typename... Types>
    auto TupleGet(const TuplE<Types...>& tmptpl)
    {
        return TPLGetIdx<index>::myget(tmptpl);
    }
} // namespace tpl

namespace tpl
{
    template <typename... Types>
    auto Make_Tuple(Types&&... _Args) // 演示了类型推导技术：函数模板可以通过实参中赋予的元素值，推导出元素类型
    {
        return TuplE<std::decay_t<Types>...>(std::forward<Types>(_Args)...);
    }
} // namespace tpl

int main(int argc, char const* argv[])
{

    // int i = 100;
    // tpl::TuplE<float, int, std::string> myTuple1(12.5f, i, std::string("abc"));
    // std::cout << "------------------------------------" << std::endl;
    // // tpl::TuplE<float, int, std::string> myTuple2(myTuple1);
    // tpl::TuplE<double, int, std::string> myTuple2(myTuple1);

    // std::cout << tpl::TupleGet<2>(myTuple1) << std::endl;

    // auto myTuple3 = tpl::Make_Tuple(12.5f, i, std::string("abc"));
    // std::cout << typeid(decltype(myTuple3)).name() << std::endl;

    // tpl::TuplE<int, double> wtTpl1(100, 12.f);
    // tpl::TuplE<tpl::TuplE<int, double>> stTpl2(wtTpl1); // error
    return 0;
}
