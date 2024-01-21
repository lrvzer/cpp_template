#include <iostream>
//#include "myclass.h"
#include "ca.h"

/**
 * 七、第七节 模板代码的组织结构与模板的显式实例化和声明
 * 7.1 模板代码的组织结构
 *     普通类: 类定义和类实现要分别放在.h头文件和.cpp源文件中。
 * 
 * 编译项目时编译器会针对每个.cpp源文件作为一个编译单元来编译，
 * 如果多个.cpp源文件都实例化出来了MYClass<int>类，那么链接时编译器会选择其中一个MYClass<int>，其他的丢弃掉，这叫贪婪实例化。
 * 类模板的实现和声明通常都放在.h头文件中，而不能把定义和实现代码分开。
 * 
 * 7.2 模板的显式实例化，模板声明，代码组织结构
 *	   通过显式实例化，来避免生成多个相同类模板实例的开销
 */

extern template class A<float>; // 实例化声明，其他.cpp源文件都这样写，本行一般写在.cpp源文件的上面位置
extern template void myfunc(int& v1, int& v2);

int main() {
	//MYClass<int> cls;
	//cls.func();

	A<float> a(1, 2);
	A<float> a2(1.0, 2.2);
	a.myft(3);
	return 0;
}