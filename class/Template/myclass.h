#ifndef __MYCLASS_H__
#define __MYCLASS_H__

template<typename T>
class MYClass
{
public:
	void func();
};

template<typename T>
void MYClass<T>::func() {
	std::cout << "MYClass<T>::func" << std::endl;
}

template<>
class MYClass<int>
{
public:
	void func();
};

void MYClass<int>::func() {
	std::cout << "MYClass<int>::func" << std::endl;
}
#endif
