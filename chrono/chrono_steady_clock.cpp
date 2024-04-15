// steady_clock example
#include <iostream>
#include <ctime>
#include <ratio>
#include <chrono>
using namespace std;
int main()
{
	using namespace std::chrono;

	steady_clock::time_point clock_begin = steady_clock::now();

	std::cout << "printing out 1000 stars...\n";
	for (int i = 0; i < 1000; ++i)
		std::cout << "*";
	std::cout << std::endl;

	steady_clock::time_point clock_end = steady_clock::now();

	steady_clock::duration time_span = clock_end - clock_begin;  // 为纳秒

	double nseconds = double(time_span.count()) * 	// 换算完后单位为秒
	steady_clock::period::num / 		// steady_clock::period 是个有理数，单位为秒 这里num为1
	steady_clock::period::den;			// den为1e+9 

	std::cout << "It took me " << nseconds << " seconds.";
	std::cout << std::endl;
 cout << time_span.count() << endl;

 cout << steady_clock::period::num << endl;
 cout << steady_clock::period::den << endl;
	return 0;
}