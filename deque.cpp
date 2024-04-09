//
//// deque::assign
//#include <iostream>
//#include <deque>
//
//void func1()
//{
//	std::deque<int> first;
//	std::deque<int> second;
//	std::deque<int> third;
//
//	first.assign(7, 100);             // 7 ints with a value of 100
//
//	std::deque<int>::iterator it;
//	it = first.begin() + 1;
//
//	second.assign(it, first.end() - 1); // the 5 central values of first
//
//	int myints[] = { 1776, 7, 4 };
//	third.assign(myints, myints + 3);   // assigning from array.
//
//	std::cout << "Size of first: " << int(first.size()) << '\n';
//	std::cout << "Size of second: " << int(second.size()) << '\n';
//	std::cout << "Size of third: " << int(third.size()) << '\n';
//}
//
//
//
//// deque::at
//
//void func2()
//{
//	std::deque<unsigned> mydeque(10);   // 10 zero-initialized unsigneds
//
//	// assign some values:
//	for (unsigned i = 0; i < mydeque.size(); i++)
//		mydeque.at(i) = i;
//
//	std::cout << "mydeque contains:";
//	for (unsigned i = 0; i < mydeque.size(); i++)
//		std::cout << ' ' << mydeque.at(i);
//
//	std::cout << '\n';
//}
//
//
//
//// deque::back
//
//void func3()
//{
//	std::deque<int> mydeque;
//
//	mydeque.push_back(10);
//
//	while (mydeque.back() != 0)
//	{
//		mydeque.push_back(mydeque.back() - 1);
//	}
//	std::cout << "mydeque contains: ";
//	for (std::deque<int>::iterator it = mydeque.begin(); it != mydeque.end(); it++)
//		std::cout << ' ' << *it;
//	std::cout << '\n';
//}
//
//
//
//// deque:::begin
//void func4()
//{
//	std::deque<int> mydeque;
//
//	for (int i = 1; i <= 5; i++) mydeque.push_back(i);
//
//	std::cout << "mydeque contains:";
//
//	std::deque<int>::iterator it = mydeque.begin();
//
//	while (it != mydeque.end())
//		std::cout << ' ' << *it++;
//
//	std::cout << '\n';
//}
//
//
//
//// deque::cbegin/cend
//
//void func5()
//{
//	std::deque<int> mydeque = { 10, 20, 30, 40, 50 };
//
//	std::cout << "mydeque contains:";
//
//	for (auto it = mydeque.cbegin(); it != mydeque.cend(); ++it)
//		std::cout << ' ' << *it;
//
//	std::cout << '\n';
//}
//
//
//
//// deque::cbegin/cend
//
//void func6()
//{
//	std::deque<int> mydeque = { 10, 20, 30, 40, 50 };
//
//	std::cout << "mydeque contains:";
//
//	for (auto it = mydeque.cbegin(); it != mydeque.cend(); ++it)
//		std::cout << ' ' << *it;
//
//	std::cout << '\n';
//}
//
//
//
//// clearing deques
//
//void func7()
//{
//	unsigned int i;
//	std::deque<int> mydeque;
//	mydeque.push_back(100);
//	mydeque.push_back(200);
//	mydeque.push_back(300);
//
//	std::cout << "mydeque contains:";
//	for (std::deque<int>::iterator it = mydeque.begin(); it != mydeque.end(); ++it)
//		std::cout << ' ' << *it;
//	std::cout << '\n';
//
//	mydeque.clear();
//	mydeque.push_back(1101);
//	mydeque.push_back(2202);
//
//	std::cout << "mydeque contains:";
//	for (std::deque<int>::iterator it = mydeque.begin(); it != mydeque.end(); ++it)
//		std::cout << ' ' << *it;
//	std::cout << '\n';
//}
//
//
//
//// deque::crbegin/crend    Directional reverse sequence
//
//void func8()
//{
//	std::deque<int> mydeque = { 1, 2, 3, 4, 5 };
//
//	std::cout << "mydeque backwards:";
//	for (auto rit = mydeque.crbegin(); rit != mydeque.crend(); ++rit)
//		std::cout << ' ' << *rit;
//	std::cout << '\n';
//}
//
//
//
//// deque::emplace   Point to the inserted element through an iterator
//
//void func9()
//{
//	std::deque<int> mydeque = { 10, 20, 30 };
//
//	auto it = mydeque.emplace(mydeque.begin() + 1, 100);
//	mydeque.emplace(it, 200);
//	mydeque.emplace(mydeque.end(), 300);
//
//	std::cout << "mydeque contains:";
//	for (auto& x : mydeque)
//		std::cout << ' ' << x;
//	std::cout << '\n';
//}
//
//
//
//// deque::emplace_from
//
//void func10()
//{
//	std::deque<int> mydeque = { 10, 20, 30 };
//
//	mydeque.emplace_back(100);
//	mydeque.emplace_front(200);
//
//	std::cout << "mydeque contains:";
//	for (auto& x : mydeque)
//		std::cout << ' ' << x;
//	std::cout << '\n';
//}
//
//
//
//// deque::empty
//
//void func11()
//{
//	std::deque<int> mydeque;
//	int sum(0);
//
//	for (int i = 1; i <= 10; i++) mydeque.push_back(i);
//
//	while (!mydeque.empty())
//	{
//		sum += mydeque.front();
//		mydeque.pop_front();
//	}
//
//	std::cout << "total: " << sum << '\n';
//}
//
//
//
//// erasing from deque
//
//void func12()
//{
//	std::deque<int> mydeque;
//
//	// set some values (from 1 to 10)
//	for (int i = 1; i <= 10; i++) mydeque.push_back(i);
//
//	// erase the 6th element
//	mydeque.erase(mydeque.begin() + 5);
//
//	// erase the first 3 elements:
//	mydeque.erase(mydeque.begin(), mydeque.begin() + 3);
//
//	std::cout << "mydeque contains:";
//	for (std::deque<int>::iterator it = mydeque.begin(); it != mydeque.end(); ++it)
//		std::cout << ' ' << *it;
//	std::cout << '\n';
//}
//
//
//
//// insert
//#include <vector>
//
//void func13()
//{
//	std::deque<int> mydeque;
//
//	// set some initial values:
//	for (int i = 1; i<6; i++) mydeque.push_back(i); // 1 2 3 4 5
//
//	std::deque<int>::iterator it = mydeque.begin();
//	++it;
//
//	it = mydeque.insert(it, 10);                  // 1 10 2 3 4 5
//	// "it" now points to the newly inserted 10
//
//	mydeque.insert(it, 2, 20);                     // 1 20 20 10 2 3 4 5
//	// "it" no longer valid!
//
//	it = mydeque.begin() + 2;
//
//	std::vector<int> myvector(2, 30);
//	mydeque.insert(it, myvector.begin(), myvector.end());
//	// 1 20 30 30 20 10 2 3 4 5
//
//	std::cout << "mydeque contains:";
//	for (it = mydeque.begin(); it != mydeque.end(); ++it)
//		std::cout << ' ' << *it;
//	std::cout << '\n';
//}
//
//
//
//// deque::get_allocator
//
//void func14()
//{
//	std::deque<int> mydeque;
//	int * p;
//	unsigned int i;
//
//	// allocate an array with space for 5 elements using deque's allocator:
//	p = mydeque.get_allocator().allocate(5);
//
//	// construct values in-place on the array:
//	for (i = 0; i<5; i++) mydeque.get_allocator().construct(&p[i], i);
//
//	std::cout << "The allocated array contains:";
//	for (i = 0; i<5; i++) std::cout << ' ' << p[i];
//	std::cout << '\n';
//
//	// destroy and deallocate:
//	for (i = 0; i<5; i++) mydeque.get_allocator().destroy(&p[i]);
//	mydeque.get_allocator().deallocate(p, 5);
//}
//
////int main()
////{
////	func3();
////	return 0;
////}