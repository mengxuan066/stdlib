#ifdef __DISPLAY

#include <iostream>     // std::cout
#include <future>       // std::promise, std::future_error
#include <string>       // operator<<(ostream&,const string&)


// future_error::what example :
void future_error_what()
{
	std::promise<int> prom;

	try {
		prom.get_future();
		prom.get_future();   // throws std::future_error
	}
	catch (std::future_error& e) {
		std::cout << "future_error caught: " << e.what() << '\n';
	}
	//Possible output(the message is implementation - specific) :
	//
	//future_error caught : promise already satisfied
}



// future_error::code example: Get error code
void future_error_code()
{
	std::promise<int> prom;

	try {
		prom.get_future();
		prom.get_future();   // throws std::future_error
	}
	catch (std::future_error& e) {
		std::cout << "future_error caught: " << e.code().message() << '\n';
	}
	//Possible output(the message is implementation - specific) :
	//
	//future_error caught : promise already satisfied

}



int main()
{
	future_error_what();		// future_error::what

	system("pause");
	return 0;
}

#endif