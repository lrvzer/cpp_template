#include <iostream>

/**
 * 第三节 完美转发
 * （1）完美转发的概念和步骤演绎
 *      const、右值、左值。实参的属性完全不丢失，原原本本的转发给另一个函数。
 *
 * （2）std::forward：保持实参的左值性和右值性
 */
namespace _nmsp1
{
    // void funcLast(int v1, int& v2) // funcLast是函数类型 void(int, int)
    void funcLast(int v1, int& v2) // funcLast是函数类型 void(int, int&)
    {
        ++v2;
        std::cout << v1 + v2 << std::endl;
    }

    void funcLast2(int&& v1, int& v2)
    {
        std::cout << v1 << '\n'
                  << v2 << '\n';
    }

    // 函数模板（跳板函数）：把收到的参数以及这些参数相对应的类型不变的转发给其他函数（完美转发）
    template <typename F, typename T1, typename T2>
    // void funcMiddle_Temp(F f, T1 t1, T2 t2) // f：函数指针类型 void (*)(int, int) void (*)(int, int&)
    void funcMiddle_Temp(F f, T1&& t1, T2&& t2) // f：函数指针类型 void (*)(int, int&)
    {
        // f(t1, t2);
        f(std::forward<T1>(t1), std::forward<T2>(t2));
    }
} // namespace _nmsp1

namespace _nmsp2
{
    void printInfo(int& t)
    {
        std::cout << "左值引用\n";
    }

    void printInfo(int&& t)
    {
        std::cout << "右值引用\n";
    }

    void printInfo(const int& t)
    {
        std::cout << "const左值引用\n";
    }

    template <typename T>
    void testF(T&& t)
    {
        printInfo(std::forward<T>(t));
    }
} // namespace _nmsp2

/**
 * （3）普通参数的完美转发
 *
 */
namespace _nmsp3
{
    int getData()
    {
        return 3;
    }

    void funcLast3(int v1)
    {
        std::cout << "v1=" << v1 << '\n';
    }

    void funcMiddle_Temp2()
    {
        auto&& result = getData(); // getData返回右值，auto=int，result=int&&（右值引用）
        funcLast3(std::forward<decltype(result)>(result));
    } 
} // namespace _nmsp3

int main()
{
    // int i = 50;
    // _nmsp1::funcLast(41, i); // 92

    // int j = 70;
    // _nmsp1::funcMiddle_Temp(_nmsp1::funcLast, 20, j); // 91

    // int j = 70;
    // _nmsp1::funcLast2(41, j);
    // _nmsp1::funcMiddle_Temp(_nmsp1::funcLast2, 20, j);

    // int k = 10;
    // const int& ck = k;
    // int&& yy = 11;
    // _nmsp2::testF(1);            // 右值引用
    // _nmsp2::testF(yy);           // 左值引用
    // _nmsp2::testF(int(12));      // 右值引用
    // _nmsp2::testF(k);            // 左值引用
    // _nmsp2::testF(std::move(k)); // 右值引用
    // _nmsp2::testF(ck);           // const左值引用

    _nmsp3::funcMiddle_Temp2();
    return 0;
}