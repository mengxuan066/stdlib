#ifdef __DISPLAY

#include <utility>      // std::declval, std::forward, std::pair, std::move, std::piecewise_construct, std::rel_ops
#include <iostream>     // std::cout, std::boolalpha

struct AA {              // abstract class
	virtual int value() = 0;
};

class BB : public AA {    // class with specific constructor
	int val_;
public:
	BB(int i, int j) :val_(i*j){}
	int value() { return val_; }
};

// declval example
/*
eturns an rvalue reference to type T without referring to any object.
This function shall only be used in unevaluated operands(such as the operands of sizeof and decltype).
*/
void utility_declval() {
	decltype(std::declval<AA>().value()) a;  // int a			//decltype为类型推导
	decltype(std::declval<BB>().value()) b;  // int b
	decltype(BB(0, 0).value()) c;   // same as above (known constructor)
	a = b = BB(10, 2).value();
	std::cout << a << '\n';		
	//Output:
	//	20
}



// function with lvalue and rvalue reference overloads:
void overload(const int& x) { std::cout << "[lvalue]"; }
void overload(int&& x) { std::cout << "[rvalue]"; }

// function template taking rvalue reference to deduced type:
template <class T> void fn(T&& x) {
	overload(x);                   // always an lvalue
	overload(std::forward<T>(x));  // rvalue if argument is rvalue
}

// forward example
void utility_forward() {
	int a;

	std::cout << "calling fn with lvalue: ";
	fn(a);
	std::cout << '\n';

	std::cout << "calling fn with rvalue: ";
	fn(0);
	std::cout << '\n';

	//Output:
	//calling fn with lvalue : [lvalue][lvalue]
	//calling fn with rvalue : [lvalue][rvalue]
}



// make_pair example
void utility_make_pair() {
	std::pair <int, int> foo;
	std::pair <int, int> bar;

	foo = std::make_pair(10, 20);
	bar = std::make_pair(10.5, 'A'); // ok: implicit conversion from pair<double,char>

	std::cout << "foo: " << foo.first << ", " << foo.second << '\n';
	std::cout << "bar: " << bar.first << ", " << bar.second << '\n';
	//Output:
	//
	//foo : 10, 20
	//bar : 10, 65
}


// move example
#include <vector>       // std::vector
#include <string>       // std::string
void utility_move() {
	std::string foo = "foo-string";
	std::string bar = "bar-string";
	std::vector<std::string> myvector;

	myvector.push_back(foo);                    // copies
	myvector.push_back(std::move(bar));         // moves

	std::cout << "myvector contains:";
	for (std::string& x : myvector) std::cout << ' ' << x;
	std::cout << '\n';

	// Output:
	// myvector contains : foo - string bar - string
	/*
		The first call to myvector.push_back copies the value of foo into the vector(foo keeps the value it had before the call).
		The second call moves the value of bar into the vector.This transfers its content into the vector(while bar loses its value, and now is in a valid but unspecified state).
	*/
}


// swap algorithm example (C++11)
void utility_swap() {

	int x = 10, y = 20;                  // x:10 y:20
	std::swap(x, y);                  // x:20 y:10

	int foo[4];                      // foo: ?  ?  ?  ?
	int bar[] = { 10, 20, 30, 40 };       // foo: ?  ?  ?  ?    bar: 10 20 30 40
	std::swap(foo, bar);              // foo: 10 20 30 40   bar: ?  ?  ?  ?

	std::cout << "foo contains:";
	for (int i : foo) std::cout << ' ' << i;
	std::cout << '\n';
	//Output :
	//foo contains : 10 20 30 40
}

// piecewise_construct example
#include <tuple>        // std::forward_as_tuple
void piecewise_construct_() {
	std::pair < std::string, std::vector<int> >
		foo(
		std::piecewise_construct,
		std::forward_as_tuple("test"),
		std::forward_as_tuple(3, 10)
		);
	std::cout << "foo.first: " << foo.first << '\n';
	std::cout << "foo.second:";
	for (int& x : foo.second) std::cout << ' ' << x;
	std::cout << '\n';

	//Output:
	//	foo.first : test
	//	foo.second : 10 10 10
}


// rel_ops example:
#include <cmath>        // std::sqrt

class vector2d {
public:
	double x, y;
	vector2d(double px, double py) : x(px), y(py) {}
	double length() const { return std::sqrt(x*x + y*y); }
	bool operator==(const vector2d& rhs) const { return length() == rhs.length(); }
	bool operator< (const vector2d& rhs) const { return length()< rhs.length(); }
};

void rel_ops_() {
	using namespace std::rel_ops;
	vector2d a(10, 10);	// length=14.14
	vector2d b(15, 5);	// length=15.81
	std::cout << std::boolalpha;
	std::cout << "(a<b) is " << (a<b) << '\n';
	std::cout << "(a>b) is " << (a>b) << '\n';
	//Output :
	//
	//(a<b) is true
	//(a>b) is false
}


int main()
{
	//utility_declval();				// declval example
	//utility_forward();				// forward example
	//utility_make_pair();			// make_pair example
	//utility_move();					// move example
	//utility_swap();					// swap algorithm example (C++11)
	//piecewise_construct_();			// piecewise_construct example
	rel_ops_();						// rel_ops example

	system("pause");
	return 0;
}

#endif