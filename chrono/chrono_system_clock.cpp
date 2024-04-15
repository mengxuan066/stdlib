// system_clock example
#include <iostream>
#include <ctime>
#include <ratio>
#include <chrono>
#include <Windows.h>

void fun1()
{
	using std::chrono::system_clock;

	std::chrono::duration<int, std::ratio<60 * 60 * 24>> one_day(1);

	system_clock::time_point today = system_clock::now();
	system_clock::time_point tomorrow = today + one_day;

	std::time_t tt;

	tt = system_clock::to_time_t(today);
	std::cout << "today is: " << ctime(&tt);

	tt = system_clock::to_time_t(tomorrow);
	std::cout << "tomorrow will be: " << ctime(&tt);
}

int main()
{
	using namespace std::chrono;

	// 获取当前时间点
	system_clock::time_point start = system_clock::now();

	// 进行一些耗时操作
	Sleep(500);

	// 获取后续的时间点
	system_clock::time_point end = system_clock::now();

	// 计算时间间隔
	duration<double, std::milli> duration = duration_cast<std::chrono::milliseconds>(end - start);

	// 输出时间间隔
	std::cout << "Elapsed time: " << duration.count() << " seconds\n";

	return 0;
}