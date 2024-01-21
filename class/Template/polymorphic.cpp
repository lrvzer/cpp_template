#include <iostream>

/**
 * 五、多态在模板中应用
 *	Review
 *		(1) 有父类有子类（继承关系），父类中必须含有虚函数，子类重写父类中的虚函数
 *		(2) 父类指针指向子类对象或者父类引用绑定（指向）子类对象
 *		(3) 当以父类指针或者引用调用子类中重写的虚函数时，就能看出多态的表现
 *
 *	模板中的多态，并不需要用到父类以及继承的概念，子类也不需要虚函数
 *
 * Conclusion
 *		传统多态，也叫动态多态（运行时多态），因为要访问虚函数表指针，所以对性能多少会有一些影响。
 *		模板多态，也叫静态多态，编译期间就确定了具体调用，就不存在执行期间的性能问题
 */
namespace _polymorphic_class {
	class Human {
	public:
		virtual void eat() {
			std::cout << "Human::eat()" << std::endl;
		}

		virtual ~Human() {}
	};

	class Man :public Human {
	public:
		virtual void eat() {
			std::cout << "Man::eat()" << std::endl;
		}
	};

	class Woman :public Human {
	public:
		virtual void eat() {
			std::cout << "Woman::eat()" << std::endl;
		}
	};
}

namespace _polymorphic_template {
	class Man {
	public:
		void eat() {
			std::cout << "Man::eat()" << std::endl;
		}
	};

	class Woman {
	public:
		void eat() {
			std::cout << "Woman::eat()" << std::endl;
		}
	};

	// 函数模板
	// 在编译期间，编译器会实例化出eatTmpl<Men>和eatTmpl<Women>这两个函数
	template<typename T>
	void eatTmpl(T& obj) {
		obj.eat();
	}
}

int main() {
	//_polymorphic_class::Man objMan;
	//_polymorphic_class::Woman objWoman;

	// 父类引用绑定（指向）子类对象，以表现多态
	//_polymorphic_class::Human& base1 = objMan;
	//_polymorphic_class::Human& base2 = objWoman;
	//base1.eat();
	//base2.eat();

	_polymorphic_template::Man objManT;
	_polymorphic_template::Woman objWomanT;
	_polymorphic_template::eatTmpl(objManT);
	_polymorphic_template::eatTmpl(objWomanT);
	return 0;
}