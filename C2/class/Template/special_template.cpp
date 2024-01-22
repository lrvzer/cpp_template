#include<iostream>

/**
 * 六、模板的一些特殊继承关系说
 * 6.1 奇特的递归模板模式（CRTP）：Curiously Recurring Template Pattern.
 *    是一种模板编程手法，把派生类作为基类的模板参数
 * 6.1.1 在基类中使用派生对象
 * 6.1.2 基于减少派生类中代码量的考虑：出发点是尽可能把一些代码挪到基类中，从而有效的减少派生类中的代码量
 * 6.1.3 基类调用派生类的接口与多态的体现
 */
namespace _crtp_1 {
	template<typename T> // T代表的就是派生类
	class Base { // Base是类模板
	public:
		// 在基类中使用派生对象
		void asDerived() {
			T& derived = static_cast<T&>(*this);
			derived.myFunc();
		}

	private:
		Base() {
			std::cout << "Base()" << std::endl;
		};
		friend T;
	};

	class Derived1 : public Base<Derived1> {
	public:
		void myFunc() {
			std::cout << "Derived1::myFunc" << std::endl;
		}
	};

	template<typename T>
	class Derived2 : public Base<Derived2<T>> {
	public:
		void myFunc() {
			std::cout << "Derived2::myFunc" << std::endl;
		}
	};

	class Derived3 : public Base<Derived3> {
	public:
		void myFunc() {
			std::cout << "Derived3::myFunc" << std::endl;
		}
	};
}

namespace _crtp_2 {
	template<typename T>
	struct shape {
		/*
		 * 把派生类对象是否相等的判断挪到基类中，即使用了类模板中定义友元函数的手段把全局的operator==放到基类中
		 */
		friend bool operator==(const shape<T>& obj1, const shape<T> obj2) { // 在类模板中定义友元
			const T& objTmp1 = static_cast<const T&>(obj1);
			const T& objTmp2 = static_cast<const T&>(obj2);
			if (!(objTmp1 < objTmp2) && !(objTmp2 < objTmp1)) return true;
			return false;
		}
	};

	struct square : public shape<square> {
		int m_side_length; // 边长
	};

	// 类外运算符重载
	bool operator<(square const& obj1, square const& obj2) {
		if (obj1.m_side_length < obj2.m_side_length) {
			return true;
		}
		return false;
	}
}

namespace _crtp_3 {
	template<typename T>
	class Human {
	public:
		T& toChild() {
			return static_cast<T&>(*this);
		}

		void parentEat() {
			toChild().eat();
		}

	private:
		Human() {}
		friend T;
	};

	class Men :public Human<Men> {
	public:
		void eat() {
			std::cout << "Men::eat()" << std::endl;
		}
	};

	class Women :public Human<Women> {
	public:
		void eat() {
			std::cout << "Women::eat()" << std::endl;
		}
	};

	template<typename T>
	void myHumanTest(Human<T>& tmp) {
		tmp.parentEat();
	}
}

int main3() {
	_crtp_1::Derived1 myd1;
	myd1.asDerived();

	_crtp_1::Derived3 myd3;
	myd3.asDerived();

	_crtp_2::square square1;
	square1.m_side_length = 15;

	_crtp_2::square square2;
	square2.m_side_length = 21;

	if (square1 == square2) {
		std::cout << "equal" << std::endl;
	}
	else {
		std::cout << "not equal" << std::endl;
	}

	_crtp_3::Men myMen;
	_crtp_3::Women myWomen;

	myMen.parentEat();
	myWomen.parentEat();
	std::cout << "----------" << std::endl;

	_crtp_3::myHumanTest(myMen);
	_crtp_3::myHumanTest(myWomen);
	return 0;
}