#include <iostream>
#include <boost/coroutine/all.hpp>


#ifndef __M_PULL__

		/* 协程pull类型的例子 */
void foo(boost::coroutines::coroutine<int>::push_type & sink)
{
	std::cout << "start\n";
	sink(1);  //  开局自动运行一次，运行到这停止
	std::cout << "finish coroutine\n";
	sink(2);
	std::cout << "1111\n";
}

//int main()
//{
//	boost::coroutines::coroutine<int>::pull_type * source = new boost::coroutines::coroutine<int>::pull_type(foo);  
//	std::cout << source->get() << std::endl;
//	(*source)();
//	std::cout << source->get() << std::endl;
//	(*source)();
//	std::cout << "finish\n";
//	return 0;
//}


#else

/* 协程push类型的例子 */
void foo(boost::coroutines::coroutine<int>::pull_type& sink)
{
	std::cout << "start coroutine\n"; //运行完该句停止
	//sink();
	int a = sink().get();
	std::cout << a << std::endl;
	std::cout << "finish coroutine\n";
}

int main()
{
	boost::coroutines::coroutine<int>::push_type source(foo);

	std::cout << "finish\n";
	source(0);   // 协程第一次不会收到任何值，所以要传一个无效值
	source(5);
	return 0;
}


#endif