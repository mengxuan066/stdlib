// thread::get_id / this_thread::get_id
#include <iostream>       // std::cout
#include <thread>         // std::thread, std::thread::id, std::this_thread::get_id, std::this_thread::sleep_until
#include <chrono>         // std::chrono::seconds, std::chrono::system_clock
#include <iomanip>        // std::put_time
#include <ctime>          // std::time_t, std::tm, std::localtime, std::mktime
#include <atomic>         // std::atomic
#include <mutex>
#include <vector>





std::thread::id main_id = std::this_thread::get_id();
void is_main_thread(){
	if (main_id == std::this_thread::get_id())
		std::cout << "This is the main thread.\n";
	else
		std::cout << "This is not the main thread.\n";
}

// this_thread::get_id example
void fun_get_id(){
	is_main_thread();
	std::thread th(is_main_thread);
	th.join();
}



// this_thread::sleep_for example
void fun_sleep_for()
{
	std::cout << "countdown:\n";
	for (int i = 10; i > 0; i--)
	{
		std::cout << i << std::endl;
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	std::cout << "Lift off !\n";
}






// this_thread::sleep_until example
void fun_sleep_until()
{
	using std::chrono::system_clock;
	std::time_t tt = system_clock::to_time_t(system_clock::now());   // time_t  即Unix纪元(1970/1/1 00:00:00)到现在的秒数

	struct std::tm * ptm = std::localtime(&tt);
	std::cout << "Current time: " << std::put_time(ptm, "%X") << '\n';

	std::cout << "Waiting for the next minute to begin...\n";
	++ptm->tm_min; ptm->tm_sec = 0;
	std::this_thread::sleep_until(system_clock::from_time_t(mktime(ptm)));  // mktime 把std::tm 型结构体对象转换成time_t类型

	std::cout << std::put_time(ptm, "%X") << " reached!\n";
}




 // yield()只是建议操作系统切换到其他线程，而sleep_for()则确保当前线程在指定的时间段内处于休眠状态。

std::atomic<bool> ready(false);
void count1m(int id) {
	while (!ready) {             // wait until main() sets ready...
		std::this_thread::yield();
	}
	for (volatile int i = 0; i<1000000; ++i) {}
	std::cout << id << std::endl;
}

// this_thread::yield example
void fun_yield()
{
	std::thread threads[10];
	std::cout << "race of 10 threads that count to 1 million:\n";
	for (int i = 0; i<10; ++i) threads[i] = std::thread(count1m, i);
	ready = true;               // go!
	for (auto& th : threads) th.join();
	std::cout << '\n';
}








long long Count1 = 0;
void ThreadFunction1()
{
	for (int i = 0; i<100000; ++i)
	{
		Count1 += 1;
	}
}

// 没有使用线程互斥的数据操作
void fun_no_thread()
{
	std::vector<std::thread> threads;

	std::chrono::system_clock::time_point startTime = std::chrono::system_clock::now();

	for (int i = 0; i < 10; ++i)
	{
		threads.push_back(std::thread(ThreadFunction1));
	}

	for (int i = 0; i<10; ++i)
	{
		threads[i].join();
	}
	std::chrono::system_clock::time_point endTime = std::chrono::system_clock::now();

	std::cout << "当前总数为:" << Count1 << std::endl;
	std::cout << "消耗时间为：" << std::chrono::duration_cast<std::chrono::microseconds> (endTime - startTime).count() << "微秒" << std::endl;
}






long long Count2 = 0;
std::mutex globalMutex;

void ThreadFunction2()
{
	std::lock_guard<std::mutex> lock(globalMutex);
	for (int i = 0; i<100000; ++i)
	{
		Count2 += 1;
	}
}

// 使用互斥量保证线程互斥
void fun_use_mutex()
{
	std::vector<std::thread> threads;
	std::chrono::system_clock::time_point startTime = std::chrono::system_clock::now();

	for (int i = 0; i < 10; ++i)
	{
		threads.push_back(std::thread(ThreadFunction2));
	}

	for (int i = 0; i<10; ++i)
	{
		threads[i].join();
	}
	std::chrono::system_clock::time_point endTime = std::chrono::system_clock::now();
	std::cout << "当前总数为:" << Count2 << std::endl;
	std::cout << "消耗时间为：" << std::chrono::duration_cast<std::chrono::microseconds> (endTime - startTime).count() << "微秒" << std::endl;
}






std::atomic<long> Count3 = 0;
void ThreadFunction3()
{
	for (int i = 0; i<100000; ++i)
	{
		Count3 += 1;
	}
}

// 使用原子量保证互斥
void fun_use_atomic()
{
	std::vector<std::thread> threads;

	std::chrono::system_clock::time_point startTime = std::chrono::system_clock::now();
	for (int i = 0; i < 10; ++i)
	{
		threads.push_back(std::thread(ThreadFunction3));
	}

	for (int i = 0; i<10; ++i)
	{
		threads[i].join();
	}
	std::chrono::system_clock::time_point endTime = std::chrono::system_clock::now();

	std::cout << "当前总数为:" << Count3 << std::endl;
	std::cout << "消耗时间为：" << std::chrono::duration_cast<std::chrono::microseconds> (endTime - startTime).count() << "微秒" << std::endl;
}


//int main()
//{
//
//	return 0;
//}



#ifndef DEBUG
#define debugcout std::cout
#else
#define debugcout 0 && std::cout
#endif // DEBUG