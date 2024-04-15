// duration constructor
#include <iostream>
#include <ratio>
#include <chrono>

void fun_constructor()
{
	typedef std::chrono::duration<int> seconds_type;
	typedef std::chrono::duration<int, std::milli> milliseconds_type;
	typedef std::chrono::duration<int, std::ratio<60 * 60>> hours_type;

	hours_type h_oneday(24);			   // 24h
	seconds_type s_oneday(60 * 60 * 24);   // 86400s
	milliseconds_type ms_oneday(s_oneday); // 86400000ms

	seconds_type s_onehour(60 * 60); // 3600s
									 // hours_type h_onehour (s_onehour);          // NOT VALID (type truncates), use:
	hours_type h_onehour(std::chrono::duration_cast<hours_type>(s_onehour));
	milliseconds_type ms_onehour(s_onehour); // 3600000ms (ok, no type truncation)

	std::cout << ms_onehour.count() << "ms in 1h" << std::endl;
	// Output:
	//  3600000ms in 1h
}

// duration operators
void fun_operators()
{
	std::chrono::duration<int> foo;
	std::chrono::duration<int> bar(10);

	// counts: foo bar
	//         --- ---
	foo = bar;			// 10  10
	foo = foo + bar;	// 20  10
	++foo;				// 21  10
	--bar;				// 21   9
	foo *= 2;			// 42   9
	foo /= 3;			// 14   9
	bar += (foo % bar); // 14  14

	std::cout << std::boolalpha;
	std::cout << "foo==bar: " << (foo == bar) << std::endl;
	std::cout << "foo: " << foo.count() << std::endl;
	std::cout << "bar: " << bar.count() << std::endl;
	// Output:
	// foo==bar: true
	// foo: 14
	// bar: 14
}

// duration::count
void fun_count()
{
	using namespace std::chrono;
	// std::chrono::milliseconds is an instatiation of std::chrono::duration:
	milliseconds foo(1000); // 1 second
	foo *= 60;

	std::cout << "duration (in periods): ";
	std::cout << foo.count() << " milliseconds.\n";

	std::cout << "duration (in seconds): ";
	std::cout << foo.count() * milliseconds::period::num / milliseconds::period::den;
	std::cout << " seconds.\n";
	// Output:
	// duration (in periods): 60000 milliseconds
	// duration (in seconds): 60 seconds
}

// duration::min/max
void fun_max_min()
{
	std::cout << "system_clock durations can represent:\n";
	std::cout << "min: " << std::chrono::system_clock::duration::min().count() << "\n";
	std::cout << "max: " << std::chrono::system_clock::duration::max().count() << "\n";
	// Possible output:
	// system_clock durations can represent:
	// min: -9223372036854775808
	// max: 9223372036854775807
}

// duration::zero
void fun_zero()
{
	using std::chrono::steady_clock;

	steady_clock::time_point t1 = steady_clock::now();

	std::cout << "Printing out something...\n";

	steady_clock::time_point t2 = steady_clock::now();

	steady_clock::duration d = t2 - t1;

	if (d == steady_clock::duration::zero())
		std::cout << "The internal clock did not tick.\n";

	else
		std::cout << "The internal clock advanced " << d.count() << " periods.\n";
	// Possible output :
	// Printing out something...
	// The internal clock did not tick.
}

int main()
{
	fun_constructor();
	fun_operators();
	fun_count();
	fun_max_min();
	fun_zero();

	return 0;
}