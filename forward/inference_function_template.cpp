#include <boost/type_index.hpp>
#include <initializer_list>
#include <iostream>

/**
 * 第二节 理解函数模板类型推断、查看类型推断结果、atuo类型推断
 * (1) 如何查看类型推断结果 - 编译器推断 - boost库
 * (2) 理解函数模板类型推断
 * (2.1) 引用或者指针类型
 *   1) 若实参是引用类型，那么引用部分会被忽略，T不会被推导为引用类型
 *   2) 当向引用类型的形参tmprv（T& tmprv）传入const类型的实参时，那么形参tmprv会成为const引用。
 *      实参的const属性会成为类型模板参数T类型推导的组成部分，所以不用担心在func中能够修改原来const属性的实参
 *
 *  小结：1.形参中的引用有两个作用：1.可以通过对形参的修改来修改实参；2.传递引用比传值效率高
 *       所以，一般来讲，函数模板的形参金阿姨优先考虑"T& tmprv"这种形态，这种形态就不怕实参中引用被忽略掉而导致开发者想通过对形参的修改达到修改实参的本意无法达成。
 *       2.如果既想享受形参为引用带来的效率上的提高，又不希望通过形参修改实参，则函数模板中的形参建议考虑 "const T& tmprv" 这种形态
 *   3) T* tmprv / T& tmprv
 *      tmprv中入如果没有const，则实参中的const会被带到类型T，如果有const，T类型不会带const。
 * (2.2) 万能引用类型
 * (2.3) 传值方式
 *   若实参为引用类型，则引用部分会被忽略，T不会被推导为引用类型。除非手动指定为引用类型（func<int&>(m)，不建议这样写）
 *   若实参是const类型，则const部分会被忽略，T不会推导为const类型（新产生副本）
 *   若实参是const int*或者const char[]，T中会保留cosnt
 * (2.4) 传值方式的引申 -- std::ref与std::cref
 *   当函数模板定义中使用传值方式时，可以通过std::ref与std::cref来以引用方式传递参数
 * (2.5) 数组做实参
 * (2.6) 函数名做实参
 * (2.7) 初始化列表做实参
 *
 * 总结
 * 1.推断中，引用类型实参T的引用类型等于不存在
 * 2.万能引用，实参为左值或者右值，推断的结果不同
 * 3.按值传递的实参，传递给形参时const属性不起作用，但传递进去的是指针则另当别论
 * 4.数组或者函数类型在类型推断中会被看做是指针，除非函数模板的形参是个引用
 * 5.初始化列表不能直接推断出成std::initializer_list类型，必须在函数模板的形参中明确指出使用std::initializer_list类型
 */
 // template <typename T, unsigned L>
template <typename T>
// void func(T& tmprv) {
// void func(const T& tmprv) {
// void func(T* tmprv) {
// void func(const T* tmprv) {
// void func(T&& tmprv) {
// void func(T(& tmprv)[L]) {
void func(T& tmprv) {
    // void func(std::initializer_list<T> tmprv) {
    std::cout << "-------strat-------" << std::endl;
    using boost::typeindex::type_id_with_cvr;
    std::cout << "T=" << type_id_with_cvr<T>().pretty_name() << std::endl;                   // 显示T类型
    std::cout << "tmprv=" << type_id_with_cvr<decltype(tmprv)>().pretty_name() << std::endl; // 显示tmprv类型
    std::cout << "--------end--------" << std::endl;
    //  std::cout << L << std::endl;
}

void foo() {}

int main1() {
    // func(100);

    // ----- T& tmprv -----
    // int i = 10;
    // const int j = i;
    // const int& k = i;
    // func(i); // T=int       tmprv=int&
    // func(j); // T=int const tmprv=int const&
    // func(k); // T=int const tmprv=int const&

    // ----- const T& tmprv -----
    // int i = 10;
    // const int j = i;
    // const int& k = i;
    // func(i); // T=int  tmprv=int const&
    // func(j); // T=int  tmprv=int const&
    // func(k); // T=int  tmprv=int const&

    // ----- T&& tmprv -----
    // int i = 18;
    // const int j = i;
    // const int& k = i;
    // func(i);   // T=int&        tmprv=int &
    // func(j);   // T=int const&  tmprv=int const&
    // func(k);   // T=int const&  tmprv=int const&
    // func(100); // T=int         tmprv=int&&

    // ----- T tmprv -----
    // int i = 18;
    // const int j = i;
    // const int& k = i;
    // func(i);   // T=int   tmprv=int
    // func(j);   // T=int   tmprv=int
    // func(k);   // T=int   tmprv=int
    // func(100); // T=int   tmprv=int
    // int& m = i;
    // func<int&>(m); // T=int& tmprv=int&
    // char str[] = "I Love China.";
    // const char* const p = str; // 第一个const表示p指向的目标中的内容不可通过p改变
    //                           // 第二个const表示p指向一个内容后，p不可以再指向其他内容（p不可以指向不同目标）
    // func(p);                   // T=char const *, tmprv=char const *

    // func(std::ref(i)); // T=class std::reference_wrapper<int>, tmprv=class std::reference_wrapper<int>
    // func(std::cref(i)); // T=class std::reference_wrapper<int const>, tmprv=class std::reference_wrapper<int const>
    // std::cout << "i=" << i << std::endl;

    // ----- T tmprv -----
    // int i = 10;
    // int* pi = &i;
    // func(pi); // T =int*, tmprc=int*
    // const char str[] = "I Love China.";
    // func(str); // T=char const *, tmprv=char const *
    // func(foo); // T=void (__cdecl*)(void), tmprv=void (__cdecl*)(void)

    // ----- T& tmprv -----
    // const char str[] = "I Love China.";
    // func(pi); // T =int*, tmprc=int* &
    // func(str); // T=char const [14], tmprv=char const (&)[14] -- (&)代表数据的一个引用
    // func(foo); // T=void __cdecl(void), tmprv=void(__cdecl&)(void) -- tmprv是一个函数引用类型

    // func({ 1, 2, 3 }); // T=int, tmprv=class std::initializer_list<int>
    return 0;
}