#ifdef __DISPLAY

#include <iostream> // std::cout
#include <future>	// std::async, std::future
#include <chrono>	// std::chrono::milliseconds
#include <exception>      // std::exception

/*
	shared_future对象的行为类似于future对象，除了它可以被复制，
	并且多个shared_future可以在共享状态结束时共享所有权。
	它们还允许在准备好后多次检索共享状态中的值。

	Shared_future对象可以隐式地从future对象转换，
	或者通过调用future::share显式地获得。
*/


// a non-optimized way of checking for prime numbers:
bool is_prime(int x)
{
	for (int i = 2; i < x; ++i)
	if (x % i == 0)
		return false;
	return true;
}

// future example
void future()
{
	// call function asynchronously:
	std::future<bool> fut = std::async(is_prime, 444444443);

	// do something while waiting for function to set future:
	std::cout << "checking, please wait";
	std::chrono::milliseconds span(100);
	while (fut.wait_for(span) == std::future_status::timeout)
		std::cout << '.' << std::flush;


	bool x = fut.get(); // retrieve return value

	std::cout << "\n444444443 " << (x ? "is" : "is not") << " prime.\n";
	//Possible output(may take more or less time) :

	//	checking, please wait........................
	//	444444443 is prime.
}

// future::future
int get_value() { return 10; }
void future_future()
{
	std::future<int> foo;						  // default-constructed
	std::future<int> bar = std::async(get_value); // move-constructed

	int x = bar.get();

	std::cout << "value: " << x << '\n';
	//Output:
	//
	//value : 10
}


int get_int() {
	std::cin.exceptions(std::ios::failbit);   // throw on failbit set
	int x;
	std::cin >> x;                             // sets failbit if invalid
	return x;
}

// future::get
void future_get()
{
	std::future<int> fut = std::async(get_int);

	std::cout << "Please, enter an integer value: ";

	try {
		int x = fut.get();
		std::cout << "You entered: " << x << '\n';
	}
	catch (std::exception&) {
		std::cout << "[exception caught]";
	}
	//Possible output :
	//
	//Please, enter an integer value : 101
	//	You entered : 101
}


// future::operator=
void future_operator()
{
	std::future<int> fut;           // default-constructed
	fut = std::async(get_value);   // move-assigned

	std::cout << "value: " << fut.get() << '\n';
	//Output:
	//
	//value : 10
}


// future::share
void future_share()
{
	std::future<int> fut = std::async(get_value);
	std::shared_future<int> shfut = fut.share();

	// shared futures can be accessed multiple times:
	std::cout << "value: " << shfut.get() << '\n';
	std::cout << "its double: " << shfut.get() * 2 << '\n';
	//Output:
	//
	//value : 10
	//	its double : 20
}

// future::valid
#include <utility>        // std::move
void future_valid()
{
	std::future<int> foo, bar;
	foo = std::async(get_value);
	bar = std::move(foo);

	if (foo.valid())
		std::cout << "foo's value: " << foo.get() << '\n';
	else
		std::cout << "foo is not valid\n";

	if (bar.valid())
		std::cout << "bar's value: " << bar.get() << '\n';
	else
		std::cout << "bar is not valid\n";

	//Output :
	//
	//foo is not valid
	//bar's value: 10
}



// future::wait
void future_wait()
{
	// call function asynchronously:
	std::future<bool> fut = std::async(is_prime, 194232491);

	std::cout << "checking...\n";
	fut.wait();

	std::cout << "\n194232491 ";
	if (fut.get())      // guaranteed to be ready (and not block) after wait returns
		std::cout << "is prime.\n";
	else
		std::cout << "is not prime.\n";
	//Output :
	//
	//checking...
	//194232491 is prime.
}


// future::wait_for
void future_wait_for()
{
	// call function asynchronously:
	std::future<bool> fut = std::async(is_prime, 700020007);

	// do something while waiting for function to set future:
	std::cout << "checking, please wait";
	std::chrono::milliseconds span(100);
	while (fut.wait_for(span) == std::future_status::timeout)
		std::cout << '.';

	bool x = fut.get();

	std::cout << "\n700020007 " << (x ? "is" : "is not") << " prime.\n";
	//Possible output(may take more or less time) :
	//
	//	checking, please wait..........................................
	//	700020007 is prime.
}

void future_wait_until()
{
	// call function asynchronously:
	std::future<bool> fut = std::async(is_prime, 700020007);

	// do something while waiting for function to set future:
	std::cout << "checking, please wait";
	std::chrono::milliseconds span(100);
	std::chrono::system_clock::time_point tt = std::chrono::system_clock::now() + span;
	while (fut.wait_until(tt) == std::future_status::timeout)// 如果超时，则输出"."，继续等待
		std::cout << '.';

	bool x = fut.get();

	std::cout << "\n700020007 " << (x ? "is" : "is not") << " prime.\n";
	//Possible output(may take more or less time) :
	//
	//	checking, please wait..........................................
	//	700020007 is prime.
}


int main()
{
	//future();					// future 
	//future_future();			// future::future
	//future_get();				// future::get
	//future_operator();		// future::operator=
	//future_share();			// future::share
	//future_valid();			// future::valid
	//future_wait();			// future::wait
	//future_wait_for();		// future::wait_for
	future_wait_until();		// future::wait_until

	
	system("pause");
	return 0;
}

#endif