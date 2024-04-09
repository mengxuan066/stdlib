#include <iostream>     // std::cin, std::cout
#include <iomanip>
#include <fstream>      // std::ifstream
using namespace std;

//istream::get example
void istream_get()
{
	char str[256];

	std::cout << "Enter the name of an existing text file: ";
	std::cin.get(str, 256);    // get c-string

	std::ifstream is(str);     // open file

	char c;
	while (is.get(c))          // loop getting single characters
		std::cout << c;

	is.close();                // close file

}



void hex_()
{
	ios state(nullptr);
	cout << "The answer in decimal is: " << 42 << endl;
	state.copyfmt(cout); // save current formatting
	cout << "In hex: 0x" // now load up a bunch of formatting modifiers
		<< hex			 // dec、oct、hex 进制
		//<< uppercase   // 大写显示
		<< setw(8)
		<< setfill('0')
		<< 42 // the actual value we wanted to print out
		<< endl;
	cout.copyfmt(state); // restore previous formatting

}

// output_width   define in iostream
void width_()
{
	double values[] = { 1.23, 35.36, 653.7, 4358.24 };
	for (int i = 0; i < 4; i++)
	{
		cout.width(10);
		cout.fill('*');
		cout << values[i] << endl;
	}
}


// setw   define in iomanip
void io_manip_setw()
{
	double values[] = { 1.23, 35.36, 653.7, 4358.24 };
	const char *names[] = { "Zoot", "Jimmy", "Al", "Stan" };
	cout << setiosflags(ios::fixed);    // 设置格式为固定格式，ios::scientific  为科学计数方式
	for (int i = 0; i <4; i++)
		cout << setiosflags(ios::left)  // 设置左对齐
		<< setw(6)						// 设置输出宽度为6
		<< names[i]
		<< resetiosflags(ios::left)
		<< setw(10)
		<< setprecision(1)				// 设置精度为1
		<< values[i]
		<< endl;

}
#include <vector>
#include <algorithm>
#include <string>
#include <list>
#include <iterator>
//ostream_iterator<int> oo(cout);
//istream_iterator<int> ii(cin);
//istream_iterator<int> eos;

void iterator_()
{
	//vector<int> v1;
	//v1.push_back(3);
	//*oo = 4;
	//int s1 = *ii;
	//++ii;
	//int s2 = *ii;
	//cout << s1 << ' ' << s2 << '\n';

	//copy(v1.begin(), v1.end(), *oo);
	//cout << "input num : ";
	//copy(istream_iterator<double, char>(cin), istream_iterator<double, char>(), v1.begin());
	//copy(v1.begin(), v1.end(), ostream_iterator<double, char>(cout, " "));

}


int iostream_iterator_()
{
	string from, to;
	cin >> from >> to;
	ifstream is(from.c_str());
	istream_iterator<string> ii(is);
	istream_iterator<string> eos;

	vector<string> b(ii, eos);
	for (auto &a : b)
	{
		cout << a << endl;
	}
	sort(b.begin(), b.end());

	ofstream os(to.c_str());
	ostream_iterator<string> oo(os, "\n");
	unique_copy(b.begin(), b.end(), oo);

	return !is.eof() || !os;
}


// 引用用法
struct Pair
{
	string name;
	double val;
};

vector<Pair> pairs;

double &value(const string&s)
{
	for (int i = 0; i < pairs.size(); i++)
	{
		if (s == pairs[i].name) 
			return pairs[i].val;
	}
	Pair p = { s, 0 };
	pairs.push_back(p);
	return pairs[pairs.size() - 1].val;
}
int reference_()
{
	string buf;
	while (cin >>buf)
	{
		value(buf)++;
	}
	for (vector<Pair>::const_iterator p = pairs.begin(); p != pairs.end(); ++p)
		cout << p->name << " : " << p->val << endl;
	return 0;
}

int main(int argc, char *argv[])
{
	reference_();
	return 0;
}