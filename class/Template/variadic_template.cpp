#include <iostream>

/**
 * 四、可变参模板
 * Variadic Template，C++11
 * 运行模板定义中包含0-n个模板参数
 * sizeof...固定语法（C++11引入），用于表示收到的模板参数个数或者类型数量，
 * 针对的只能是...的可变参，后面圆括号中可以是函数模板的形参args，也可以是类型模板参数T
 *
 *
 * C++17
 */

 /**
  * 4.1 可变参函数模板
  * 可变参函数模板中，传递进来的一包实参展开：一般都采用递归函数的方式展开参数名。
  * 要求，在可变参函数模板代码中，有一个参数包展开函数，以及一个同名的递归终止函数
  *
  * C++17中新增了一个语句，叫做“编译期间if语句（constexpr if）”
  * if constexpr()...... // constexpr代表常量的意思，或者代表编译时求值的意思
  * 深入认识 if constexpr()
  *		a. 不满足条件的分支，也同样会被编译器编译（被编译器进行编译检查）
  *		b. if constexpr所指定的条件必须是常量：理解成普通if语句，只是判断条件从执行期间挪到了编译期间
  *		总结：if constexpr的存在，完善了模板与泛型编程中的程序执行路径选择问题
  */
namespace variadic_template_1 {
	void foo() {

	}

	// 可变参数模板
	template<typename... T> // ...参数包
	void foo(T... args) { // T: 一包类型，T称为可变参类型，
		// args：一包形参，每个参数的类型可以各不相同
		std::cout << "-----begin------" << std::endl;
		std::cout << sizeof...(args) << std::endl; // 收到的参数数量 
		std::cout << sizeof...(T) << std::endl; // 收到的类型数量
		std::cout << "------end-------" << std::endl;
	}

	// 同名的递归终止函数
	void func() {
		std::cout << "参数包展开时执行了递归终止函数func()" << std::endl;
	}

	template<typename T, typename... U>
	void func(T firstArgs, U... otherArgs) {
		std::cout << "receive args: " << firstArgs << std::endl;
		func(otherArgs...);
	}
}


namespace variadic_template_2 {
	template<typename T, typename... U>
	void func(T firstArgs, U... otherArgs) {
		std::cout << "receive args: " << firstArgs << std::endl;
		if constexpr (sizeof...(otherArgs) > 0) {
			func(otherArgs...);
		}
	}
}

/**
 * 4.2 重载
 *	   一般来说，调用普通函数和调用函数模板都合适的时候，编译期会优先选择普通函数
 */
namespace variadic_template_overload {
	template<typename... T>
	void func(T... args) {
		std::cout << "func(T... args)" << std::endl;
	}

	template<typename... T>
	void func(T*... args) {
		std::cout << "func(T*... args)" << std::endl;
	}

	void func(int args) {
		std::cout << "func(int args)" << std::endl;
	}
}

/**
 * 4.3 折叠表达式
 *     Fold Expressions C++17
 *     目的：计算某个值（表达式的结果当然是一个值）
 *	   该值的特殊性在于：它与所有可变参数有关，而不是与单独某个可变参有关，需要所有可变参都参与计算，才能求出该值
 *     四种格式：一元左折、一元右折、二元左折、二元右折
 *     左折：参数从左侧开始计算
 *     右折：参数从右侧开始计算
 *
 *	   4.3.1 一元左折（unary left fold）
 *			 格式：(... op args)  // op：运算符，args：一包参数[args[1], args[2], args[3], ... , args[n]]
 *			 计算：(((args[1] op args[2]) op args[3]) ... op args[n])
 *     4.3.2 一元右折（unary right fold）
 * 			 格式：(args op ...)  // op：运算符，args：一包参数[args[1], args[2], args[3], ... , args[n]]
 * 			 计算：(args[1] op (... (args[n-1] op args[n])))
 *
 *	   4.3.3 二元左折（binary left fold）
 *			 格式：(init op ... op args)
 *			 计算：(((init op args[1]) op args[2]) ... op args[n])
 *				  init表示，一个初始的东西，它可能是一个值，也可能是个其他东西
 *     4.3.4 二元右折（binary right fold）
 *			 格式：(args op ... op init)
 *			 计算：(args[1] op ( ... (args[n] op init)))
 */
namespace variadic_template_fold_expression {
	template<typename... T>
	auto add_val(T... args) {
		// return (... + args); // ()不可省略，否则出现编译错误
		return (args + ...); // ()不可省略，否则出现编译错误
	}

	template<typename... T>
	auto sub_val_left(T... args) {
		return (... - args);
	}

	template<typename... T>
	auto sub_val_right(T... args) {
		return (args - ...);
	}

	template<typename... T>
	auto sub_val_left_binary(T... args) {
		return (220 - ... - args);
	}

	template<typename... T>
	void print_val_left_binary(T... args) {
		(std::cout << ... << args);
	}

	template<typename... T>
	auto sub_val_right_binary(T... args) {
		return (args - ... - 220);
	}
}

/**
 * 4.4 可变参表达式
 */
namespace variadic_template_variadic_expression {
	template<typename... T>
	auto print_result(T const&... args) {
		(std::cout << ... << args) << "end" << std::endl;
		return (... + args);
	}

	template<typename... T>
	auto print_calc(T const&... args) {
		std::cout << print_result(2 * args...) << std::endl; // "2 * args..." 就是可变参表达式
		//print_result(args * 2 ...); // 可以
		//print_result((args * 2) ...); // 可以
		//print_result(args * args ...); // 可以
	}
}

int main2() {
	//variadic_template_1::foo();
	//variadic_template_1::foo(10, 20);
	//variadic_template_1::foo(10, 25.8, "abc", 'f');
	//variadic_template_1::foo<double, double>(10, 25.8, "abc", 'f', 11.0f); // 指定部分类型，让编译器去推断另一部分类型，是允许的

	//variadic_template_1::func(10, 25.8, "abc", 'f');
	//variadic_template_2::func(10, 25.8, "abc", 'f');

	//variadic_template_overload::func(NULL);
	//variadic_template_overload::func(nullptr);
	//variadic_template_overload::func((int*)nullptr);

	//std::cout << variadic_template_fold_expression::add_val(10, 20, 30, 40) << std::endl;
	//std::cout << variadic_template_fold_expression::sub_val_left(10, 20, 30, 40) << std::endl; // -80: (((10-20)-30)-40)
	//std::cout << variadic_template_fold_expression::sub_val_right(10, 20, 30, 40) << std::endl; // -20: (10-(20-(30-40)))
	//std::cout << variadic_template_fold_expression::sub_val_left_binary(10, 20, 30, 40) << std::endl; // 120: ((((220-10)-20)-30)-40)
	//variadic_template_fold_expression::print_val_left_binary(10, 20, 30, 40);
	//std::cout << std::endl;
	//std::cout << variadic_template_fold_expression::sub_val_right_binary(10, 20, 30, 40) << std::endl; // 200: (10-(20-(30-(40-220))))
	
	//std::cout << variadic_template_variadic_expression::print_result(10, 20, 30, 40) << std::endl; // 10203040end 100
	variadic_template_variadic_expression::print_calc(10, 20, 30, 40); // 20406080end 200
	return 0;
}