#ifndef __DISPLAY

#include <iostream>
#include <ratio>

/*
	Member constants
	member constexpr	description
	num					Numerator
	den					Denominator
*/

/*
	Template instantiations
	The following predefined standard instantiations of ratio exist:
	type		definition								description
	yocto		ratio<1,1000000000000000000000000>		1e-24 *
	zepto		ratio<1,1000000000000000000000>			1e-21 *
	atto		ratio<1,1000000000000000000>			1e-18
	femto		ratio<1,1000000000000000>				1e-15
	pico		ratio<1,1000000000000>					1e-12
	nano		ratio<1,1000000000>						1e-9
	micro		ratio<1,1000000>						1e-6
	milli		ratio<1,1000>							1e-3
	centi		ratio<1,100>							1e-2
	deci		ratio<1,10>								1e-1
	deca		ratio<10,1>								1e1
	hecto		ratio<100,1>							1e2
	kilo		ratio<1000,1>							1e3
	mega		ratio<1000000,1>						1e6
	giga		ratio<1000000000,1>						1e9
	tera		ratio<1000000000000,1>					1e12
	peta		ratio<1000000000000000,1>				1e15
	exa			ratio<1000000000000000000,1>			1e18
	zetta		ratio<1000000000000000000000,1>			1e21 *
	yotta		ratio<1000000000000000000000000,1>		1e24 *
	These names match the prefixes used by standard units of the International System of Units (S.I.).
	* Types marked with an asterisk are only available if both of the constants used in its specification are representable by intmax_t.
*/


// ratio example
void ratio_()
{
	typedef std::ratio<1, 3> one_third;
	typedef std::ratio<2, 4> two_fourths;

	std::cout << "one_third= " << one_third::num << "/" << one_third::den << std::endl;
	std::cout << "two_fourths= " << two_fourths::num << "/" << two_fourths::den << std::endl;

	typedef std::ratio_add<one_third, two_fourths> sum;

	std::cout << "sum= " << sum::num << "/" << sum::den;
	std::cout << " (which is: " << (double(sum::num) / sum::den) << ")" << std::endl;

	std::cout << "1 kilogram has " << (std::kilo::num / std::kilo::den) << " grams";
	std::cout << std::endl;
	//Output :
	//one_third = 1 / 3
	//two_fourths = 1 / 2
	//sum = 5 / 6 (which is 0.833333)
	//1 kilogram has 1000 grams
}


// ratio_add example
void ratio_add_()
{
	typedef std::ratio<1, 2> one_half;
	typedef std::ratio<2, 3> two_thirds;

	typedef std::ratio_add<one_half, two_thirds> sum;

	std::cout << "sum = " << sum::num << "/" << sum::den;
	std::cout << " (which is: " << (double(sum::num) / sum::den) << ")" << std::endl;

	//Output :
	//sum = 7 / 6 (which is : 1.166667)
}


// ratio_divide example
void ratio_divide_()
{
	typedef std::ratio<1, 2> one_half;
	typedef std::ratio<1, 3> one_third;

	typedef std::ratio_divide<one_half, one_third> result;

	std::cout << "result = " << result::num << "/" << result::den;
	std::cout << " (which is: " << (double(result::num) / result::den) << ")" << std::endl;

	//Output:
	//	result = 3 / 2 (which is : 1.5)
}


// ratio_equal example
void ratio_equal_()
{
	typedef std::ratio<1, 2> one_half;
	typedef std::ratio<2, 4> two_fourths;

	std::cout << "1/2 == 2/4 ? " << std::boolalpha;
	std::cout << std::ratio_equal<one_half, two_fourths>::value << std::endl;
	//Output :
	//1 / 2 == 2 / 4 ? true
}


// ratio_greater example
void ratio_greater_()
{
	typedef std::ratio<1, 3> one_third;
	typedef std::ratio<1, 2> one_half;

	std::cout << "1/3 > 1/2 ? " << std::boolalpha;
	std::cout << std::ratio_greater<one_third, one_half>::value << std::endl;
	//Output :
	//1 / 3 > 1 / 2 ? false
}


// ratio_greater_equal example
void ratio_greater_equal_()
{
	typedef std::ratio<1, 3> one_third;
	typedef std::ratio<1, 2> one_half;

	std::cout << "1/3 >= 1/2 ? " << std::boolalpha;
	std::cout << std::ratio_greater_equal<one_third, one_half>::value << std::endl;
	//Output :
	//1 / 3 >= 1 / 2 ? false
}


// ratio_less example
void ratio_less_()
{
	typedef std::ratio<1, 3> one_third;
	typedef std::ratio<1, 2> one_half;

	std::cout << "1/3 < 1/2 ? " << std::boolalpha;
	std::cout << std::ratio_less<one_third, one_half>::value << std::endl;
	//Output :
	//1 / 3 < 1 / 2 ? true
}


// ratio_less_equal example
void ratio_less_equal_()
{
	typedef std::ratio<1, 3> one_third;
	typedef std::ratio<1, 2> one_half;

	std::cout << "1/3 < 1/2 ? " << std::boolalpha;
	std::cout << std::ratio_less_equal<one_third, one_half>::value << std::endl;
	//Output :
	//1 / 3 < 1 / 2 ? true
}


// ratio_multiply example
void ratio_multiply_()
{
	typedef std::ratio<1, 2> one_half;
	typedef std::ratio<1, 3> one_third;

	typedef std::ratio_multiply<one_half, one_third> result;

	std::cout << "result = " << result::num << "/" << result::den;
	std::cout << " (which is: " << (double(result::num) / result::den) << ")" << std::endl;
	//Output :
	//result = 1 / 6 (which is : 0.166667)
}


// ratio_not_equal example
void ratio_not_equal_()
{
	typedef std::ratio<1, 2> one_half;
	typedef std::ratio<2, 4> two_fourths;

	std::cout << "1/2 != 2/4 ? " << std::boolalpha;
	std::cout << std::ratio_not_equal<one_half, two_fourths>::value << std::endl;

	//Output :
	//1 / 2 != 2 / 4 ? false
}


// ratio_subtract example
void ratio_subtract_()
{
	typedef std::ratio<2, 3> two_thirds;
	typedef std::ratio<1, 2> one_half;

	typedef std::ratio_subtract<two_thirds, one_half> diff;

	std::cout << "diff = " << diff::num << "/" << diff::den;
	std::cout << " (which is: " << (double(diff::num) / diff::den) << ")" << std::endl;

	//Output :
	//diff = 1 / 6 (which is : 0.166667)
}


int main()
{
	ratio_();					// ratio example
	ratio_add_();				// ratio_add example
	ratio_divide_();			// ratio_divide example
	ratio_equal_();				// ratio_equal example
	ratio_greater_();			// ratio_greater example
	ratio_greater_equal_();		// ratio_greater_equal example
	ratio_less_();				// ratio_less example
	ratio_less_equal_();		// ratio_less_equal example
	ratio_multiply_();			// ratio_multiply example
	ratio_not_equal_();			// ratio_not_equal example
	ratio_subtract_();			// ratio_subtract example

	system("pause");
	return 0;
}

#endif