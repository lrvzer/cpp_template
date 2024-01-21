#include <iostream>

/**
 * 一、类模板的基本范例和模板参数的推断
 *    产生类的模具，通过给定的模板参数，生成具体的类，也就是实例化一个特定的类。
 *    引入类模板的目的，减少代码冗余
 * (1.1) 基本范例
 *      类模板中，只有被调用的成员函数，编译器才会产生这些函数的实例化代码
 * (1.2) 模板参数的推断
 *      C++17中，类模板的类型模板参数也能推断
 * (1.3) 推断指南
 *      (1.3.1) 隐式的推断指南
 *              针对类模板A的每个构造函数，都一个隐式的模板参数推断机制存在，这个机制，被称为隐式的推断指南
 *              template <typename T> A(T,T)->A(T)
 *      (1.3.2) 自定义推断指南
 *              聚合类可以通过{}初始化
 *
 */

#define CLASS_T 0
namespace _classT
{
    // 类模板定义
    template <typename T>
    class _vector
    {
    public:
        typedef T *_iterator; // 迭代器
    public:
        _vector(); // 构造函数
        _vector(T tmp)
        {
        }

        _vector &operator=(const _vector &); // 赋值运算符重载

    public:
        void _func()
        {
            std::cout << "void _func()" << std::endl;
        }

        static void _static_func()
        {
            std::cout << "static void _static_func()" << std::endl;
        }

    public:
        _iterator _begin();

        _iterator _end();
    };

    // 类模板实现
    template <typename T>
    _vector<T>::_vector() // 类外构造函数的实现
    {
    }
}

#define DETECTION_GUIDE 1
namespace _classT
{
    template <typename T>
    struct A
    {
        A(T val1, T val2)
        {
            std::cout << "A::A(T val1, T val2)" << std::endl;
        }

        A(T val)
        {
            std::cout << "A::A(T val)" << std::endl;
        }
    };

    template <typename T>
    A(T) -> A<T>;

    template <typename T>
    struct B
    {
        T val;
    };

    template <typename T>
    B(T) -> B<T>;
}

int main()
{

#if DETECTION_GUIDE
    _classT::B<int> bobj1;     // 需要明确指定具体模板参数类型
    _classT::B<int> bobj2{10}; // 可以使用初始化列表的方式定义对象bobj2，成员变量val=10
    _classT::B bobj3{10};      // 可以使用初始化列表的方式定义对象bobj2，成员变量val=10
    _classT::A aobj1(15, 11);
#endif

#if CLASS_T
    _classT::_vector<int> tmpvec;
    tmpvec._func();
    _classT::_vector<int>::_static_func();

    // _classT::_vector tmpvec2(12); // 无需指定模板参数
    // tmpvec2._func();
#endif
    return 0;
}