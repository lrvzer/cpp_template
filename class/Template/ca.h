#ifndef __CA_H__
#define __CA_H__

template<typename T>
void myfunc(T v1, T v2) {
	std::cout << v1 + v2 << std::endl;
}

// 类模板A声明
template<typename T>
class A {
public:
	template<typename V>
	A(V v1, V v2);

	template<typename V>
	void myft(V tmpt) {
		std::cout << tmpt << std::endl;
	}

	T m_it;
};

// 类模板A实现
template<typename T>
template<typename V>
A<T>::A(V v1, V v2) {
	std::cout << v1 << v2 << std::endl;
}

#endif