#ifdef __DISPLAY

#include <future>       // std::promise, std::future_error, std::future_errc
						// std::async, std::future, std::launch
#include <iostream>     // std::cout
#include <chrono>       // std::chrono::milliseconds
#include <thread>       // std::this_thread::sleep_for

/*
	future_errc label			int value	description
	broken_promise				0			The promise object with which the future shares its shared state was destroyed before being set a value or an exception.
	future_already_retrieved	1			A future object was already retrieved from this provider.
	promise_already_satisfied	2			The promise object was already set a value or exception.
	no_state					3			An operation attempted to access the shared state of an object with no shared state.
	All library implementations define at least the values above, but may provide additional values.
*/

/*
	Return value for timed future operations
	This enum class type defines the possible return values of the wait_for and wait_until member functions of future and shared_future.

	future_status label		int value	description
	future_status::ready		0		The function returned because the shared state was ready.
	future_status::timeout		1		The function returned because the specified time was exhausted.
	future_status::deferred		2		The function returned because the shared state contains a deferred function(see std::async).
*/

// std::future_errc example:
void future_errc()
{
	std::promise<int> prom;

	try {
		prom.get_future();
		prom.get_future();   // throws std::future_error with future_already_retrieved
	}
	catch (std::future_error& e) {
		if (e.code() == std::make_error_condition(std::future_errc::future_already_retrieved))
			std::cerr << "[future already retrieved]\n";
		else std::cerr << "[unknown exception]\n";
	}
	//Output(on stderr) :
	//
	//[future already retrieved]
}


/*
	Launching policy for async
	This enum class type is a bitmask type that defines the launching policy in calls to async.

	It can be any combination of the following values:

	launch label		int value		description
	launch::async		unspecified		Asynchronous: The function is called asynchronously by a new thread and synchronizes its return with the point of access to the shared state.
	launch::deferred	unspecified		Deferred: The function is called at the point of access to the shared state.
	
	The unspecified equivalent int values shall denote individual bits, 
	allowing several labels to be combined in a single bitmask. When multiple values of this type are combined, 
	the function automatically selects one (depending on their particular library implementation).
*/


// launch::async vs launch::deferred
void print_ten(char c, int ms) {
	for (int i = 0; i<10; ++i) {
		std::this_thread::sleep_for(std::chrono::milliseconds(ms));
		std::cout << c;
	}
}

void lunch_policy()
{
	std::cout << "with launch::async:\n";
	std::future<void> foo = std::async(std::launch::async, print_ten, '*', 100);
	std::future<void> bar = std::async(std::launch::async, print_ten, '@', 200);
	// async "get" (wait for foo and bar to be ready):
	foo.get();
	bar.get();
	std::cout << "\n\n";

	std::cout << "with launch::deferred:\n";
	foo = std::async(std::launch::deferred, print_ten, '*', 100);
	bar = std::async(std::launch::deferred, print_ten, '@', 200);
	// deferred "get" (perform the actual calls):
	foo.get();
	bar.get();
	std::cout << '\n';
	//Possible output :

	//with launch::async :
	//	**@**@**@*@**@*@@@@@

	//	with launch::deferred:
	//**********@@@@@@@@@@
}




int main()
{
	future_errc();		// std::future_errc example:
	lunch_policy();		// launch::async vs launch::deferred

	system("pause");
	return 0;
}

#endif