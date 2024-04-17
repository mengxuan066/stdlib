#ifdef __DISPLAY

#include <iostream>       // std::cout
#include <functional>     // std::ref
#include <thread>         // std::thread
#include <future>         // std::promise, std::future

void print_int(std::future<int>& fut) {
	try {
		int x = fut.get();
		std::cout << "value: " << x << '\n';
	}
	catch (std::exception& e) {
		std::cout << "[exception caught: " << e.what() << "]\n";
	}
}

// promise::get_future
// promise::set_value
void  promise_get_future()
{
	std::promise<int> prom;                      // create promise

	std::future<int> fut = prom.get_future();    // engagement with future

	std::thread th1(print_int, std::ref(fut));  // send future to new thread

	prom.set_value(10);                         // fulfill promise
	// (synchronizes with getting the future)
	th1.join();
	//Output :
	//
	//value : 10
}


// promise constructors
#include <memory>         // std::allocator, std::allocator_arg
void promise_promise()
{
	std::promise<int> foo;
	std::promise<int> bar = std::promise<int>(std::allocator_arg, std::allocator<int>());

	std::future<int> fut = bar.get_future();

	std::thread th(print_int, std::ref(fut));

	bar.set_value(20);

	th.join();
	//Output
	//
	//value : 20
}


// promise::operator=
std::promise<int> prom;

void print_global_promise() {
	std::future<int> fut = prom.get_future();
	int x = fut.get();
	std::cout << "value: " << x << '\n';
}

void promise_operator()
{
	std::thread th1(print_global_promise);
	prom.set_value(10);
	th1.join();

	prom = std::promise<int>();    // reset, by move-assigning a new promise

	std::thread th2(print_global_promise);
	prom.set_value(20);
	th2.join();
	//Output
	//
	//value : 10
	//value : 20
}



// promise::set_exception
#include <exception>      // std::exception, std::current_exception
void get_int(std::promise<int>& prom) {
	int x;
	std::cout << "Please, enter an integer value: ";
	std::cin.exceptions(std::ios::failbit);   // throw on failbit
	try {
		std::cin >> x;                           // sets failbit if input is not int
		prom.set_value(x);
	}
	catch (std::exception&) {
		prom.set_exception(std::current_exception());
	}
}

void promise_set_exception()
{
	std::promise<int> prom;
	std::future<int> fut = prom.get_future();

	std::thread th1(print_int, std::ref(fut));
	std::thread th2(get_int, std::ref(prom));

	th1.join();
	th2.join();
	//Possible output :
	//
	//Please enter an integer value : boogey!
	//[exception caught : ios_base::failbit caught]
}



int main()
{
	//promise_get_future();				//promise::get_future  promise::set_value
	//promise_promise();				// promise::promise
	//promise_operator();				// promise::operator=
	//promise_set_exception();			//promise::set_exception

	system("pause");
	return 0;
}

#endif