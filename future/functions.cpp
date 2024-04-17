#ifndef __DISPLAY

#include <iostream>     // std::cerr
#include <future>       // std::promise, std::future_error, std::future_category
						// std::async, std::future
/*
	A bitmask value of type launch indicating the launching policy:

	policy							description
	launch::async					Asynchronous: Launches a new thread to call fn (as if a thread object is constructed with fn and args as arguments, and accessing the shared state of the returned future joins it).
	launch::deferred				Deferred: The call to fn is deferred until the shared state of the returned future is accessed (with wait or get). At that point, fn is called and the function is no longer considered deferred. When this call returns, the shared state of the returned future is made ready.
	launch::async|launch::deferred	Automatic: The function chooses the policy automatically (at some point). This depends on the system and library implementation, which generally optimizes for the current availability of concurrency in the system.
*/


// a non-optimized way of checking for prime numbers:
bool is_prime(int x) {
	std::cout << "Calculating. Please, wait...\n";
	for (int i = 2; i<x; ++i) if (x%i == 0) return false;
	return true;
}

// async example
void async()
{
	// call is_prime(313222313) asynchronously:
	std::future<bool> fut = std::async(is_prime, 313222313);

	std::cout << "Checking whether 313222313 is prime.\n";

	bool ret = fut.get();      // waits for is_prime to return

	if (ret) std::cout << "It is prime!\n";
	else std::cout << "It is not prime.\n";
	//Possible output(the first two lines may be in a different order, or scrambled) :
	//
	//Checking whether 313222313 is prime.
	//Calculating.Please, wait...
	//It is prime!
}




/*
	std::future_error.code().message()		// future_errc label 可打印
	std::future_error.what()				// future_errc label 可打印
	std::future_error.code()				// error value 可打印
	std::future_error.code().category()		// Return future category 不能打印
*/


// std::future_category example:
void future_category()
{
	std::promise<int> prom;

	try {
		prom.get_future();
		prom.get_future();   // throws a std::future_error of the future category
	}
	catch (std::future_error& e) {
		if (e.code().category() == std::future_category())
			std::cerr << "future_error of the future category thrown\n";
	}

	//Output(on stderr) :
	//
	//	future_error of the future category thrown
}



int main()
{
	//async();			// async example
	future_category();	// std::future_category example:

	system("pause");
	return 0;
}

#endif