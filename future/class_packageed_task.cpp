#ifdef __DISPLAY

#include <iostream>     // std::cout
#include <future>       // std::packaged_task, std::future
#include <chrono>       // std::chrono::seconds
#include <thread>       // std::thread, std::this_thread::sleep_for
#include <utility>      // std::move

// count down taking a second for each value:
int countdown(int from, int to) {
	for (int i = from; i != to; --i) {
		std::cout << i << '\n';
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	std::cout << "Lift off!\n";
	return from - to;
}

// packaged_task example
void packaged_task()
{
	std::packaged_task<int(int, int)> tsk(countdown);   // set up packaged_task
	std::future<int> ret = tsk.get_future();            // get future

	std::thread th(std::move(tsk), 10, 0);   // spawn thread to count down from 10 to 0

	// ...

	int value = ret.get();                  // wait for the task to finish and get result

	std::cout << "The countdown lasted for " << value << " seconds.\n";

	th.join();
	//Possible output :
	//
	//10
	//9
	//8
	//7
	//6
	//5
	//4
	//3
	//2
	//1
	//Lift off!
	//The countdown lasted for 10 seconds.
}



// packaged_task construction / assignment
void packaged_task_packaged_task()
{
	std::packaged_task<int(int)> foo;                          // default-constructed
	std::packaged_task<int(int)> bar([](int x){return x * 2; }); // initialized

	foo = std::move(bar);                                      // move-assignment

	std::future<int> ret = foo.get_future();  // get future

	std::thread(std::move(foo), 10).detach();  // spawn thread and call task

	// ...

	int value = ret.get();                    // wait for the task to finish and get result

	std::cout << "The double of 10 is " << value << ".\n";

	//Output:
	//
	//	The double of 10 is 20.
}


// packaged_task::get_future
// packaged_task::reset
// a simple task:
int triple(int x) { return x * 3; }

void packaged_task_get_future()
{
	std::packaged_task<int(int)> tsk(triple); // package task

	std::future<int> fut = tsk.get_future();   // get future
	tsk(33);
	std::cout << "The triple of 33 is " << fut.get() << ".\n";

	// re-use same task object
	tsk.reset();
	fut = tsk.get_future();
	std::thread(std::move(tsk), 99).detach();   // spawn thread and call task
	int value = fut.get();                     // wait for the task to complete and get result
	std::cout << "The triple of 99 is " << value << ".\n";
	//Output :
	//
	//The triple of 33 is 99.
	//The triple of 99 is 297.
}


// function that launches an int(int) packaged_task in a new thread:
std::future<int> launcher(std::packaged_task<int(int)>& tsk, int arg) {
	if (tsk.valid()) {
		std::future<int> ret = tsk.get_future();
		std::thread(std::move(tsk), arg).detach();
		return ret;
	}
	else return std::future<int>();
}

// packaged_task::valid
void packaged_task_valid()
{
	std::packaged_task<int(int)> tsk([](int x){return x * 2; });

	std::future<int> fut = launcher(tsk, 25);

	std::cout << "The double of 25 is " << fut.get() << ".\n";

	//Output :
	//
	//The double of 25 is 50.
}






int main()
{
	//packaged_task();				// packaged_task example
	//packaged_task_packaged_task();	// packaged_task construction / assignment  operator=
	//packaged_task_get_future();		// packaged_task::get_future / packaged_task::reset
	packaged_task_valid();			// packaged_task::valid  / operator()

	system("pause");
	return 0;
}

#endif