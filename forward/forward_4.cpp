#include <iostream>

/**
 * (4) 在构造函数模板中使用完美转发案例
 * (5) 在可变参数模板中使用完美转发案例
 * (5.1) 常规的在可变参数模板中使用完美转发案例
 * (5.2) 将目标函数中的返回值通过转发函数返回给调用者函数
 *			auto结合decltype构成返回类型后置语法
 * (6) 完美转发失败的情形
 *     使用NULL或者0作为空指针进行参数传递时导致完美转发失败的情况
 *     C++11引入nullptr（空指针）
 */
namespace _nmsp4
{
	class Human
	{
	public:
		/*
		Human(const std::string& tmpname) : m_sname(tmpname)
		{
			std::cout << "Human(const std::string& tmpname)" << std::endl;
		}

		// Human(std::string&& tmpname) : m_sname(tmpname)
		Human(std::string&& tmpname) : m_sname(std::move(tmpname)) // std::move并不具备移动能力，而是把一个左值转换成一个右值
		{
			std::cout << "Human(std::string&& tmpname)" << std::endl;
		}
		*/

		// 构造函数模板
		template <typename T>
		Human(T&& tmpname) : m_sname(std::forward<T>(tmpname))
		{
			std::cout << "template <typename T> Human(T&& tmpname)" << std::endl;
		}

		// 拷贝构造函数
		Human(const Human& th) : m_sname(th.m_sname)
		{
			std::cout << "Human(const Human& th)" << std::endl;
		}

		// 移动拷贝构造函数
		Human(Human&& th) : m_sname(std::move(th.m_sname))
		{
			std::cout << "Human(Human&& th)" << std::endl;
		}

	private:
		std::string m_sname;
	};
} // namespace _nmsp4

namespace _nmsp5
{
	int funcLast(int v1, int& v2) // funcLast是函数类型 void(int, int&)
	{
		++v2;
		std::cout << v1 + v2 << std::endl;
		return v1 + v2;
	}

	// 支持任意数量、类型参数的完美转发
	template <typename F, typename... T>
	void funcMiddle_Temp(F f, T&&... t)
	{
		f(std::forward<T>(t)...);
	}

	template <typename F, typename... T>
	// auto funcMiddle_Temp_RV(F f, T&&... t) -> decltype(f(std::forward<T>(t)...))
	decltype(auto) funcMiddle_Temp_RV(F f, T&&... t)
	{
		return f(std::forward<T>(t)...);
	}
} // namespace _nmsp5

namespace _nmsp6
{
	void func(char* p)
	{
		if (p != NULL) {
			strncpy(p, "abc", 3);
		}
	}

	template <typename F, typename... T>
	void funcMiddle_Temp(F f, T&&... t)
	{
		f(std::forward<T>(t)...);
	}
} // namespace _nmsp6

int main1()
{
	// std::string sname = "ZhangSan";
	//_nmsp4::Human myhuman1(sname);               // Human(const std::string& tmpname)
	//_nmsp4::Human myhuman2(std::string("LiSi")); // "LiSi"是const char[5]类型，而std::string("LiSi")是std::string类型
	//											 // Human(std::string&& tmpname)
	//// _nmsp4::Human myhuman3(myhuman1); // 实际编译器去调用了构造函数模板，而不是调用了拷贝构造函数

	//_nmsp4::Human myhuman4(std::move(myhuman1));

	// const _nmsp4::Human myhuman5(std::string("WangWu"));
	//_nmsp4::Human myhuman6(myhuman5);

	/*
	int j = 70;
	_nmsp5::funcMiddle_Temp(_nmsp5::funcLast, 20, j);
	std::cout << "j=" << j << std::endl;
	*/
	// int j = 70;
	// int k = _nmsp5::funcMiddle_Temp_RV(_nmsp5::funcLast, 20, j);
	// std::cout << "j=" << j << ",k=" << k << std::endl;

	char* p = new char[100];

	memset(p, 0, 100);
	//_nmsp6::funcMiddle_Temp(_nmsp6::func, NULL);
	_nmsp6::funcMiddle_Temp(_nmsp6::func, nullptr);
	//_nmsp6::func(NULL);

	delete[] p;
	return 0;
}