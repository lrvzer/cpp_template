#include <deque>
#include <iostream>
#include <list>
#include <vector>

/**
 * 4.5 可变参类模板：允许模板定义中包含零到多个（任意个）模板参数
 * 4.5.1 通过递归继承方式展开类型、非类型、模板模板参数包
 * 类型模板参数包    _variadic_template_1
 * 非类型模板参数包  _variadic_template_2
 * 模板模板参数包    _variadic_template_3
 */
namespace _variadic_template_1 {
	// 主模板定义（泛化版本的类模板）
	template <typename... Args> class VC {
	public:
		VC() { std::cout << "VC::VC(), this: " << this << std::endl; }
	};

	// 有时候只写类模板声名而不写类模板定义的手法非常重要，通过这种手段能够帮助程序员排错
	// template<typename... Args> class VC; // 主模板声名

	// 偏特化
	template <typename First, typename... Others>
	class VC<First, Others...> : public VC<Others...> {
	public:
		VC() : m_i(0) {
			std::cout << "VC<First, Others...>::VC(), this: " << this
				<< ", sizeof...(Others): " << sizeof...(Others) << std::endl;
		}

		VC(First first, Others... others) : m_i(first), VC<Others...>(others...) {
			std::cout << "-----start-----\n";
			std::cout << "VC<First, Others...>::VC(), this: " << this
				<< ", m_i: " << m_i << std::endl;
			std::cout << "------end------\n";
		}

		First m_i;
	};

	// 一个特殊的特化版本，看起来像全特化，但并不是全特化，可变参数不存在全特化
	template <> class VC<> {
	public:
		VC() { std::cout << "VC<>::VC(), this: " << this << std::endl; }
	};
} // namespace _variadic_template_1

namespace _variadic_template_2 {
	template <int... FTArgs> class MyClass {
	public:
		MyClass() {
			std::cout << "MyClass::MyClass(), this: " << this << std::endl;
		}
	};

	template <int First, int... Ohters>
	class MyClass<First, Ohters...> : private MyClass<Ohters...> {
	public:
		MyClass() {
			std::cout << "MyClass<First, Ohters...>::MyClass(), this: " << this
				<< ", sizeof...(Ohters): " << sizeof...(Ohters)
				<< ", First: " << First << std::endl;
		}
	};
} // namespace _variadic_template_2

namespace _variadic_template_3 {
	template <typename T, template <typename> typename... Containter>
	class ParentMM {
	public:
		ParentMM() {
			std::cout << "ParentMM::ParentMM(), this: " << this << std::endl;
		}
	};

	template <typename T, template <typename> typename FirstContainter,
		template <typename> typename... OtherContainters>
	class ParentMM<T, FirstContainter, OtherContainters...>
		: public ParentMM<T, OtherContainters...> {
	public:
		ParentMM() {
			std::cout << "ParentMM<T, FirstContainter, "
				"OtherContainters...>::ParentMM(), this: "
				<< this << ", sizeof...(OtherContainters): "
				<< sizeof...(OtherContainters) << std::endl;
			m_container.push_back(12);
		}

		FirstContainter<T> m_container;
	};

	template <typename T, template <typename> typename... Containter>
	class MyClass : private ParentMM<T, Containter...> {
	public:
		MyClass() {
			std::cout << "MyClass::MyClass(), this: " << this
				<< ", T: " << typeid(T).name() << ", sizeof...(Containter)"
				<< sizeof...(Containter) << std::endl;
		}
	};
} // namespace _variadic_template_3

/**
 * 4.5.2 通过递归组合方式展开参数包
 *		组合关系也称为复合关系，实际上就是一种包含关系
 */
namespace _variadic_template_4 {
	// 主模板定义（泛化版本的类模板）
	template <typename... Args> class VC {
	public:
		VC() { std::cout << "VC::VC(), this: " << this << std::endl; }
	};

	// 偏特化
	template <typename First, typename... Others> class VC<First, Others...> {
	public:
		VC() : m_i(0) {
			std::cout << "VC<First, Others...>::VC(), this: " << this
				<< ", sizeof...(Others): " << sizeof...(Others) << std::endl;
		}

		VC(First first, Others... others) : m_i(first), m_o(others...) {
			std::cout << "-----start-----\n";
			std::cout << "VC<First, Others...>::VC(), this: " << this
				<< ", m_i: " << m_i << std::endl;
			std::cout << "------end------\n";
		}

		First m_i;
		VC<Others...> m_o;
	};

	// 一个特殊的特化版本，看起来像全特化，但并不是全特化，可变参数不存在全特化
	template <>
	class VC<> {
	public:
		VC() { std::cout << "VC<>::VC(), this: " << this << std::endl; }
	};
} // namespace _variadic_template_4

/**
 * 4.5.3 通过tuple和递归调用展开参数包
 * 4.5.3.1 tuple的概念和简单演示
 *		   tuple元组，可变参类模板
 * 4.5.3.2 如何用tuple和递归调用展开参数包
 */
namespace _variadic_template_5 {
	template <int mycount, int mymaxcount, typename... T>
	class myclass {
	public:
		static void mysfunc(const std::tuple<T...> t) {
			std::cout << "value = " << std::get<mycount>(t) << std::endl;
			myclass<mycount + 1, mymaxcount, T...>::mysfunc(t);
		}
	};

	template <int mymaxcount, typename... T>
	class myclass<mymaxcount, mymaxcount, T...> {
	public:
		static void mysfunc(const std::tuple<T...> t) {}
	};

	template <typename... T>
	void myFuncTuple(const std::tuple<T...>& t) {
		myclass<0, sizeof...(T), T...>::mysfunc(t);
	}
} // namespace _variadic_template_5

/**
 * 4.5.4 基类参数包的展开
 */
namespace _variadic_template_6 {
	template <typename... T>
	class myclass : public T... {
	public:
		myclass() : T()... {
			std::cout << "myclass::myclass, this = " << this << std::endl;
		}
	};

	class PC1 {
	public:
		PC1() { std::cout << "PC1::PC1, this = " << this << std::endl; }

	private:
		char m_s[100];
	};

	class PC2 {
	public:
		PC2() { std::cout << "PC2::PC2, this = " << this << std::endl; }

	private:
		char m_s[200];
	};

	class PC3 {
	public:
		PC3() { std::cout << "PC3::PC3, this = " << this << std::endl; }

	private:
		char m_s[300];
	};
} // namespace _variadic_template_6

/**
 * 4.5.5 特化
 */
namespace _variadic_template_7 {
	// 泛化版本
	template <typename... Args> class myclass {
	public:
		myclass() {
			std::cout << "template<typename... Args> myclass::myclass(), this = "
				<< this << ", sizeof...(Args) = " << sizeof...(Args)
				<< std::endl;
		}
	};

	// 特化
	template <typename First, typename... Others> class myclass<First, Others...> {
	public:
		myclass() {
			std::cout << "template<typename First, typename...Others> "
				"myclass<First, Others...>::myclass(), this = "
				<< this << ", sizeof...(Others) = " << sizeof...(Others)
				<< std::endl;
		}
	};

	template <> class myclass<> {
	public:
		myclass() {
			std::cout << "template<> myclass<>::myclass(), this = " << this
				<< std::endl;
		}
	};

	template <typename Arg> class myclass<Arg> {
	public:
		myclass() {
			std::cout << "template<typename Arg> myclass<Arg>::myclass(), this = "
				<< this << std::endl;
		}
	};

	template <typename Arg1, typename Arg2> class myclass<Arg1, Arg2> {
	public:
		myclass() {
			std::cout << "template<typename Arg1, typename Arg2> myclass<Arg1, "
				"Arg2>::myclass(), this = "
				<< this << std::endl;
		}
	};
} // namespace _variadic_template_7

int mainq() {
	// VC<> --> VC<double> --> VC<float, double> --> VC<int, float, double>
	//_variadic_template_1::VC<int, float, double> myc1;
	//_variadic_template_1::VC<int, float, double> myc2(10, 1.2f, 22.56);
	//_variadic_template_2::MyClass<10, 1, 22> myc3;

	// ParentMM<int>
	// ParentMM<int, std::deque>
	// ParentMM<int, std::list, std::deque>
	// ParentMM<int, std::vector, std::list, std::deque>
	// MyClass<int, std::vector, std::list, std::deque>
	//_variadic_template_3::MyClass<int, std::vector, std::list, std::deque>
	// myc4;

	// _variadic_template_4::VC<int, float, double> mvc(12, 13.5f, 23.99);

	// demo
	// std::tuple<float, int, int> myTuple(12.65f, 10, 11);
	// std::cout << std::get<0>(myTuple) << std::endl;
	// std::cout << std::get<1>(myTuple) << std::endl;
	// std::cout << std::get<2>(myTuple) << std::endl;

	// _variadic_template_5::myFuncTuple(myTuple);

	//_variadic_template_6::myclass<_variadic_template_6::PC1,
	//_variadic_template_6::PC2, _variadic_template_6::PC3> obj; std::cout <<
	// "sizeof(obj): " << sizeof(obj) << std::endl;

	_variadic_template_7::myclass<> m1;
	_variadic_template_7::myclass<int> m2;
	_variadic_template_7::myclass<int, float> m3;
	_variadic_template_7::myclass<int, float, double> m4;
	_variadic_template_7::myclass<int, float, double, char> m5;
	return 0;
}