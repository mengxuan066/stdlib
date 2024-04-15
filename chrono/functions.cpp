#include <iostream> // std::cout
#include <chrono>	// std::chrono::seconds, std::chrono::milliseconds
					// std::chrono::duration_cast
#include <ratio>

// duration_cast
void fun_duration_cast()
{
	std::chrono::seconds s(1); // 1 second
	std::chrono::milliseconds ms = std::chrono::duration_cast<std::chrono::milliseconds>(s);

	ms += std::chrono::milliseconds(2500); // 2500 millisecond

	s = std::chrono::duration_cast<std::chrono::seconds>(ms); // truncated

	std::cout << "ms: " << ms.count() << std::endl;
	std::cout << "s: " << s.count() << std::endl;
	// 	Output:
	// ms: 3500
	// s: 3
}

// time_point_cast
void fun_time_point_cast()
{
	using namespace std::chrono;

	typedef duration<int, std::ratio<60 * 60 * 24>> days_type;

	time_point<system_clock, days_type> today = time_point_cast<days_type>(system_clock::now());

	std::cout << today.time_since_epoch().count() << " days since epoch" << std::endl;
	// Possible output:
	// 19828 days since epoch
}

int main()
{
	// fun_duration_cast();
	fun_time_point_cast();
	return 0;
}