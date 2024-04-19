#ifdef __DISPLAY

#include <utility>      // std::pair, std::make_pair, std::get
#include <string>       // std::string
#include <iostream>     // std::cout


// pair::pair example
void pair() {
	std::pair <std::string, double> product1;                     // default constructor
	std::pair <std::string, double> product2("tomatoes", 2.30);   // value init
	std::pair <std::string, double> product3(product2);          // copy constructor

	product1 = std::make_pair(std::string("lightbulbs"), 0.99);   // using make_pair (move)

	product2.first = "shoes";                  // the type of first is string
	product2.second = 39.90;                   // the type of second is double

	std::cout << "The price of " << product1.first << " is $" << product1.second << '\n';
	std::cout << "The price of " << product2.first << " is $" << product2.second << '\n';
	std::cout << "The price of " << product3.first << " is $" << product3.second << '\n';
	//Output :
	//The price of lightbulbs is $0.99
	//The price of shoes is $39.9
	//The price of tomatoes is $2.3
}


// pair::operator= example
void pair_operator() {
	std::pair <std::string, int> planet, homeplanet;

	planet = std::make_pair("Earth", 6371);

	homeplanet = planet;

	std::cout << "Home planet: " << homeplanet.first << '\n';
	std::cout << "Planet size: " << homeplanet.second << '\n';
	//Output :
	//Home planet : Earth
	//Planet size : 6371
}


// pair::swap example
void pair_swap() {
	std::pair<int, char> foo(10, 'a');
	std::pair<int, char> bar(90, 'z');

	foo.swap(bar);

	std::cout << "foo contains: " << foo.first;
	std::cout << " and " << foo.second << '\n';
	//Output:
	//foo contains : 90 and z
}


// accessing pairs with get
void get_() {
	std::pair <int, char> foo(10, 'x');

	std::get<0>(foo) = 50;

	std::cout << "foo contains: ";
	std::cout << std::get<0>(foo) << " and " << std::get<1>(foo) << '\n';
	//Output:
	//	foo contains : 50 and x
}


// pair relational operators
void operators_()
{
	std::pair<int, char> foo(10, 'z');
	std::pair<int, char> bar(90, 'a');

	if (foo == bar) std::cout << "foo and bar are equal\n";
	if (foo != bar) std::cout << "foo and bar are not equal\n";
	if (foo< bar) std::cout << "foo is less than bar\n";
	if (foo> bar) std::cout << "foo is greater than bar\n";
	if (foo <= bar) std::cout << "foo is less than or equal to bar\n";
	if (foo >= bar) std::cout << "foo is greater than or equal to bar\n";
	//Output :
	//foo and bar are not equal
	//foo is less than bar
	//foo is less than or equal to bar
}

// swap (pair overload)
void swap_() {
	std::pair<int, char> foo(10, 'a');
	std::pair<int, char> bar(90, 'z');

	swap(foo, bar);

	std::cout << "foo contains: " << foo.first;
	std::cout << " and " << foo.second << '\n';
	//Output:
	//	foo contains : 90 and z
}






int main()
{
	pair();				// pair::pair example
	pair_operator();	// pair::operator= example
	pair_swap();		// pair::swap example
	get_();				// accessing pairs with get
	operators_();		// pair relational operators
	swap_();			// swap (pair overload)

	system("pause");
	return 0;
}

#endif