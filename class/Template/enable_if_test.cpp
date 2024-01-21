#include <iostream>

namespace _nmsp1 {
	template <typename T>
	struct MEB {
		using type = T;
	};
}

namespace _nmsp2 {
	template <typename T>
	//typename std::enable_if < (sizeof(T) > 2) > ::type funceb()
	//std::enable_if_t < (sizeof(T) > 2) > funceb()
	std::enable_if_t < (sizeof(T) > 2), T > funceb()
	{
		T myt = {};
		return myt;
	}

	//template <bool _Test, class _Ty = void>
	//using enable_if_t = typename enable_if<_Test, _Ty>::type; // 别名模板
}

namespace _nmsp3 {
	template <typename T>
	using StrProcType = std::enable_if_t<std::is_convertible<T, std::string>::value>;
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
		template <
			typename T,
			typename = StrProcType<T>
		>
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
}

int main() {
	_nmsp1::MEB<int>::type abc = 15;
	// std::enable_if<(3 > 2)>::type* mypoint1 = nullptr; // void* mypoint1 = nullptr
	// std::enable_if<(3 < 2)>::type* mypoint1 = nullptr;

	//template <bool _Test, class _Ty = void>
	//struct enable_if {}; // no member "type" when !_Test

	//template <class _Ty> // 偏特化版本，只有该版本存在，才存在一个type的类型别名
	//struct enable_if<true, _Ty> { // type is _Ty for _Test
	//	using type = _Ty;
	//};


	// _nmsp2::funceb<int>(); // void funceb() {}
	// _nmsp2::funceb<char>(); // error

	// std::cout << "string->float" << std::is_convertible<std::string, float>::value << std::endl;
	// std::cout << "float->int" << std::is_convertible<float, int>::value << std::endl;

	 std::string sname = "ZhangSan";
	_nmsp3::Human myhuman1(sname);
	_nmsp3::Human myhuman3(myhuman1); // 解决方案：针对构造函数模板，如果给进来的参数是一个string类型的参数，那么构造函数模板就应该生效
										//		  否则就让这个构造函数模板被忽略即可

	return 0;
}