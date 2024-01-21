#include <iostream>

/**
 * 一、类模板中的友元
 * 1 友元类
 * 1.1 让类模板的某个实例成为友元
 * 1.2 让类模板成为友元模板
 * 1.3 让类型模板参数成为友元类（C++11）
 *	   如果传递进来的类型模板参数是一个类类型，则这个类类型可以成为当前类模板的友元类。
 *
 * 2 友元函数：函数模板可以声明为友元函数
 * 2.1 让函数模板的某个实例成为友元函数
 * 2.2 友元模板
 *     将func函数模板(泛化版本)声明为Men类模板的友元模板之后，那么func函数模板的特化版本也会被看成是Men类模板的友元。
 *	   编译期会把全特化的func函数模板看待成一个实例化过的函数模板
 * 2.3 在类模板中定义友元函数
 *	   这种友元函数是能够被调用的，而且也只有在代码中调用了函数的时候，编译期才会实例化这个函数。
 *     之所以这样定义友元函数，一般都是因为该友元函数中，会用到这个类模板。
 *	   这种友元函数的调用与调用普通函数相同，把它看做普通函数即可，如果代码简单，会被当成内联函数来处理
 */

namespace class_template_friend_1 {
	template<typename U>
	class B;

	template<typename T>
	class A {
		friend class B<long>;

	private:
		int data;
	};

	template<typename U>
	class B {
	public:
		void callBAF() {
			A<int> aTmp;
			aTmp.data = 5;
			std::cout << aTmp.data << std::endl;
		}
	};
}

namespace class_template_friend_2 {
	// B的前置声明可以省略
	//template<typename U>
	//class B;

	template<typename T>
	class A {
		template<typename U>
		friend class B;

	private:
		int data;
	};

	template<typename U>
	class B {
	public:
		void callBAF() {
			A<int> aTmp;
			aTmp.data = 5;
			std::cout << aTmp.data << std::endl;
		}
	};
}

namespace class_template_friend_3 {
	template<typename T>
	class A {
		friend T; // 如果传递给类模版A的类型模板参数不是一个类类型，那么代码friend T就会被忽略掉
		//friend class CF;
	private:
		int data;
	};

	class CF {
	public:
		void callCDAF() {
			A<CF> aObj; // 让CF类成为A<CF>类的友元类，所以CF类中可以访问A的私有成员变量
			aObj.data = 12;
			std::cout << aObj.data << std::endl;

			A<int> bObj; // 因为CF类并不是A<int>的友元类，自然不能在这里访问bObj这个A<int>类对象的data私有成员变量
//            bObj.data = 100; // error，如果类模板A中，增加代码`friend class CF`;即可访问
		}
	};
}

namespace class_template_friend_function_1 {
	// 函数模板func的声明
	template<typename U, typename V> void func(U u, V v);

	template<typename T>
	class Men {
		friend void func<int, int>(int, int); // <int, int>是两个模板实参
		//friend void func<int>(int, int);
		//friend void func<>(int, int);
	private:
		void funcMen() {
			std::cout << "Men::funcMen" << std::endl;
		}
	};

	template<typename U, typename V>
	void func(U u, V v) {
		std::cout << "u: " << u << std::endl;
		std::cout << "v: " << v << std::endl;
		Men<int> men;
		men.funcMen();
	}
}

namespace class_template_friend_function_2 {
	// 函数模板func的声明
	//template<typename U, typename V> void func(U u, V v);

	template<typename T>
	class Men {
		// 让函数模板成为类模板Men的友元函数模板
		template<typename U, typename V> friend void func(U u, V v);
	private:
		void funcMen() {
			std::cout << "Men::funcMen" << std::endl;
		}
	};

	template<typename U, typename V>
	void func(U u, V v) {
		std::cout << "u: " << u << std::endl;
		std::cout << "v: " << v << std::endl;
		Men<int> men;
		men.funcMen();
	}

	template<>
	void func<int, double>(int u, double v) {
		std::cout << "func<int, double>(int, double)" << std::endl;
		Men<int> men;
		men.funcMen();
	}
}

namespace class_template_define_friend_function {
	template<typename T>
	class Men {
		friend void func(Men<T>& tmpMen) {
			tmpMen.funcMen();
		}
	private:
		void funcMen() {
			std::cout << "Men::funcMen" << std::endl;
		}
	};
}

int main1() {
	class_template_friend_1::B<long> bo;
	//class_template_friend_1::B<int> bo; // B<int>不是A<T>的友元，B<long>是

	class_template_friend_2::B<int> bo2;

	class_template_friend_3::CF cObj;
	cObj.callCDAF();

	class_template_friend_function_1::func(3, 2);
	// class_template_friend_function_1::func<float>(3.1f, 2); // error
	
	class_template_friend_function_2::func<float>(3.1f, 2);
	
	std::cout << "class_template_define_friend_function" << std::endl;

	class_template_define_friend_function::Men<double> men;
	func(men);  // 全局调用，加上命名空间修饰会报错
				// 可以被实例化为void func(class Men<double> &)
	return 0;
}