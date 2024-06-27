//#include <array>
//#include <iostream>
//using namespace std;
//typedef array<int, 4> MyArray;
//typedef array<int, 4> Myarray;
//
//// get
//void func1()
//{
//	MyArray c0 = { 0, 1, 2, 3 };
//	// display contents " 0 1 2 3"
//	for (const auto& e : c0)
//	{
//		cout << " " << e;
//	}
//	cout << endl;
//	// display odd elements " 1 3"
//	cout << " " << get<1>(c0);
//	cout << " " << get<3>(c0) << endl;
//}
//
//// swap
//void func2()
//{
//	MyArray c0 = { 0, 1, 2, 3 };
//	// display contents " 0 1 2 3"
//	for (MyArray::const_iterator it = c0.begin(); it != c0.end(); ++it)
//		std::cout << " " << *it;
//	std::cout << std::endl;
//
//	MyArray c1 = { 4, 5, 6, 7 };
//	c0.swap(c1);              // 1
//	// display swapped contents " 4 5 6 7"
//	for (MyArray::const_iterator it = c0.begin(); it != c0.end(); ++it)
//		std::cout << " " << *it;
//	std::cout << std::endl;
//
//	swap(c0, c1);              // 2
//	// display swapped contents " 0 1 2 3"
//	for (MyArray::const_iterator it = c0.begin(); it != c0.end(); ++it)
//		std::cout << " " << *it;
//	std::cout << std::endl;
//}
//
//// array operator
//void func3()
//{
//	MyArray c0 = { 0, 1, 2, 3 };
//	// display contents " 0 1 2 3"
//	for (MyArray::const_iterator it = c0.begin();
//		it != c0.end(); ++it)
//		std::cout << " " << *it;
//	std::cout << std::endl;
//	MyArray c1 = { 4, 5, 6, 7 };
//	// display contents " 4 5 6 7"
//	for (MyArray::const_iterator it = c1.begin();
//		it != c1.end(); ++it)
//		std::cout << " " << *it;
//	std::cout << std::endl;
//
//	std::cout << std::boolalpha << " " << (c0 != c0);    // boolalpha : Parse the output stream of bool false or true.
//	std::cout << std::endl;
//	std::cout << std::boolalpha << " " << (c0 != c1);
//	std::cout << std::endl;
//
//	std::cout << std::boolalpha << " " << (c0 < c0);
//	std::cout << std::endl;
//	std::cout << std::boolalpha << " " << (c0 < c1);
//	std::cout << std::endl;
//
//	std::cout << std::boolalpha << " " << (c0 <= c0);
//	std::cout << std::endl;
//	std::cout << std::boolalpha << " " << (c1 <= c0);
//	std::cout << std::endl;
//}
//
//// array::at   array::back   array::begin
//void func4()
//{
//	MyArray c0 = { 0, 1, 2, 3 };
//	// display contents " 0 1 2 3"
//	for (const auto& it : c0)
//	{
//		std::cout << " " << it;
//	}
//	std::cout << std::endl;
//
//	std::cout << " " << c0.at(1);					// array::at
//	std::cout << " " << c0.at(3);
//	std::cout << std::endl;
//
//	std::cout << " " << c0.back();					// array::back
//	std::cout << std::endl;
//
//	MyArray::iterator it2 = c0.begin();				// array::begin
//	std::cout << " " << *it2;
//	std::cout << std::endl;
//
//}
//
//// array::const_iterator
//void func5()
//{
//	MyArray c0 = { 0, 1, 2, 3 };
//	// display contents " 0 1 2 3"
//	std::cout << "it1:";
//	for (MyArray::const_iterator it1 = c0.begin();
//		it1 != c0.end();
//		++it1) {
//		std::cout << " " << *it1;
//	}
//	std::cout << std::endl;
//	// display first element " 0"
//	MyArray::const_iterator it2 = c0.begin();
//	std::cout << "it2:";
//	std::cout << " " << *it2;
//	std::cout << std::endl;
//}
//
//// array::const_pointer
//// array::pointer
//void func6()
//{
//	MyArray c0 = {0, 1, 2, 3};
//	// display contents " 0 1 2 3"
//	for (const auto &it : c0)
//	{
//		std::cout << " " << it;
//	}
//	std::cout << std::endl;
//	// display first element " 0"
//	MyArray::const_pointer ptr = &*c0.begin();
//	MyArray::pointer ptr2 = &*c0.begin();
//	std::cout << " " << *ptr;
//	int a = 6;
//	ptr = &a; // Pointer constant, the value cannot be changed, but the pointer can be changed
//	std::cout << " " << *ptr + 1;
//	std::cout << std::endl;
//}
//
//// array::const_reference
//// array::reference
//void func7()
//{
//	MyArray c0 = {0, 1, 2, 3};
//	// display contents " 0 1 2 3"
//	for (const auto &it : c0)
//	{
//		std::cout << " " << it;
//	}
//	std::cout << std::endl;
//	// display first element " 0"
//	MyArray::const_reference ref = *c0.begin();
//	MyArray::reference ref2 = *c0.begin();
//	std::cout << " " << ref;
//	std::cout << std::endl;
//}
//
//// array::const_reverse_iterator
//// array::reverse_iterator
//void func8()
//{
//	Myarray c0 = {0, 1, 2, 3};
//	// display last element " 3"
//	Myarray::const_reverse_iterator it2 = c0.rbegin();
//	Myarray::reverse_iterator it3 = c0.rbegin();
//	std::cout << " " << *it2;
//	std::cout << std::endl;
//}
//
//// array::crbegin  array::crend
//void func9()
//{
//	using namespace std;
//	array<int, 2> v1 = {1, 2};
//	array<int, 2>::iterator v1_Iter;
//	array<int, 2>::const_reverse_iterator v1_rIter;
//	v1_Iter = v1.begin();
//	cout << "The first element of array is "
//		 << *v1_Iter << "." << endl;
//	v1_rIter = v1.crbegin();
//	cout << "The first element of the reversed array is "
//		 << *v1_rIter << "." << endl;
//	for (v1_rIter = v1.rbegin(); v1_rIter != v1.rend(); v1_rIter++)
//		cout << *v1_rIter << endl;
//}
//
//// array::data    			brief:  Gets the address of the first element.
//// array::difference_type	brief: The type of signed distance between two elements.
//// array::size_type			brief: The type of unsigned distance between two elements.
//void func10()
//{
//	Myarray c0 = {0, 1, 2, 3};
//	// display first element " 0"
//	Myarray::pointer ptr = c0.data();
//	std::cout << " " << *ptr;
//	std::cout << std::endl;
//
//	// display distance first-last " -4"
//	Myarray::difference_type diff = c0.begin() - c0.end();
//	std::cout << " " << diff;
//	std::cout << std::endl;
//
//	// display distance last-first " 4"    &&& only last - first &&&
//	Myarray::size_type size = c0.end() - c0.begin();
//	std::cout << " " << size;
//	std::cout << std::endl;
//}
//
//// array::empty
//// array::end	brief: Point just beyond the end of the sequence.
//// array::front
//void func11()
//{
//	// display whether c0 is empty " false"
//	Myarray c0 = {0, 1, 2, 3};
//	std::cout << std::boolalpha << " " << c0.empty();
//	std::cout << std::endl;
//
//	std::array<int, 0> c1;
//	// display whether c1 is empty " true"
//	std::cout << std::boolalpha << " " << c1.empty();
//	std::cout << std::endl;
//
//	// display last element " 3"
//	Myarray::iterator it2 = c0.end();
//	std::cout << " " << *--it2;
//	std::cout << std::endl;
//
//	std::cout << " " << c0.front();
//	std::cout << std::endl;
//}
//
//// array::fill	 brief: Clears the array and copies the specified element to the empty array
//void func12()
//{
//	using namespace std;
//	array<int, 2> v1 = {1, 2};
//	cout << "v1 = ";
//	for (const auto &it : v1)
//	{
//		std::cout << " " << it;
//	}
//	cout << endl;
//	v1.fill(3);
//	cout << "v1 = ";
//	for (const auto &it : v1)
//	{
//		std::cout << " " << it;
//	}
//	cout << endl;
//}
//
//// array_maxsize  array::size  array::operator[]  array::operator=
//void func13()
//{
//	Myarray c0 = {0, 1, 2, 3};
//	// display (maximum) size " 4"
//	std::cout << " " << c0.max_size();
//	std::cout << " " << c0.size();
//	std::cout << std::endl;
//
//	// display odd elements " 1 3"
//	std::cout << " " << c0[1];
//	std::cout << " " << c0[3];
//	std::cout << std::endl;
//
//	Myarray c1;
//	c1 = c0;
//	// display copied contents " 0 1 2 3"
//	// display contents " 0 1 2 3"
//	for (auto it : c1)
//	{
//		std::cout << " " << it;
//	}
//	std::cout << std::endl;
//}
//
//// array::value_type
//void func14()
//{
//	Myarray c0 = {0, 1, 2, 3};
//	// display contents " 0 1 2 3"
//	for (const auto &it : c0)
//	{
//		std::cout << " " << it;
//	}
//	std::cout << std::endl;
//
//	// display contents " 0 1 2 3"
//	for (const auto &it : c0)
//	{
//		Myarray::value_type val = it;
//		std::cout << " " << val;
//	}
//	std::cout << std::endl;
//}
//
////int main()
////{
////	func14();
////	return 0;
////}
