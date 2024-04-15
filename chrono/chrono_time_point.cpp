#include <iostream>
#include <chrono>
#include <ctime>

// time_point operators
void fun_operator()
{

	using namespace std::chrono;

	system_clock::time_point tp, tp2;			  // epoch value
	system_clock::duration dtn(duration<int>(1)); // 1 second

	//  tp     tp2    dtn
	//  ---    ---    ---
	tp += dtn;		 //  e+1s   e      1s
	tp2 -= dtn;		 //  e+1s   e-1s   1s
	tp2 = tp + dtn;	 //  e+1s   e+2s   1s
	tp = dtn + tp2;	 //  e+3s   e+2s   1s
	tp2 = tp2 - dtn; //  e+3s   e+1s   1s
	dtn = tp - tp2;	 //  e+3s   e+1s   2s

	std::cout << std::boolalpha;
	std::cout << "tp == tp2: " << (tp == tp2) << std::endl;
	std::cout << "tp > tp2: " << (tp > tp2) << std::endl;
	std::cout << "dtn: " << dtn.count() << std::endl;
	// 	tp == tp2: false
	// tp > tp2: true
	// dtn: 2000000000
}

// time_point constructors
void fun_time_point()
{
	using namespace std::chrono;

	system_clock::time_point tp_epoch; // epoch value

	time_point<system_clock, duration<int>> tp_seconds(duration<int>(1));

	system_clock::time_point tp(tp_seconds);

	std::cout << "1 second since system_clock epoch = ";
	std::cout << tp.time_since_epoch().count();
	std::cout << " system_clock periods." << std::endl;

	// display time_point:
	std::time_t tt = system_clock::to_time_t(tp);
	std::cout << "time_point tp is: " << ctime(&tt);
	// 	Possible output:
	// 1 second since system_clock epoch = 1000000 system_clock periods.
	// time_point tp is: Thu Jan 01 01:00:01 1970
}

// time_point::time_since_epoch
void fun_time_since_epoch()
{
	using namespace std::chrono;

	system_clock::time_point tp = system_clock::now();
	system_clock::duration dtn = tp.time_since_epoch();		// 从纪元到现在的纳秒数

	std::cout << "current time since epoch, expressed in:" << std::endl;
	std::cout << "periods: " << dtn.count() << std::endl;
	std::cout << "seconds: " << dtn.count() * system_clock::period::num / system_clock::period::den;
	std::cout << std::endl;
	// Possible output:
	// current time since epoch, expressed in:
	// periods: 1338280396212871
	// seconds: 1338280396
}

int main()
{
	// fun_operator();
	// fun_time_point();
	fun_time_since_epoch();
	return 0;
}