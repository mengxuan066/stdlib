#include <iostream>	  // std::cout
#include <queue>	  // std::priority_queue
#include <vector>	  // std::vector
#include <functional> // std::greater

class mycomparison
{
	bool reverse;

public:
	mycomparison(const bool &revparam = false)
	{
		reverse = revparam;
	}
	bool operator()(const int &lhs, const int &rhs) const
	{
		if (reverse)
			return (lhs > rhs);
		else
			return (lhs < rhs);
	}
};

// constructing priority queues
int construct()
{
	int myints[] = {10, 60, 50, 20};

	std::priority_queue<int> first;
	std::priority_queue<int> second(myints, myints + 4);
	std::priority_queue<int, std::vector<int>, std::greater<int>>
		third(myints, myints + 4);
	// using mycomparison:
	typedef std::priority_queue<int, std::vector<int>, mycomparison> mypq_type;

	mypq_type fourth;					 // less-than comparison
	mypq_type fifth(mycomparison(true)); // greater-than comparison

	std::cout << third.top();
	return 0;
}

// priority_queue::emplace
int priority_queue__emplace()
{
	std::priority_queue<std::string> mypq;

	mypq.emplace("orange");
	mypq.emplace("strawberry");
	mypq.emplace("apple");
	mypq.emplace("pear");

	std::cout << "mypq contains:";
	while (!mypq.empty())
	{
		std::cout << ' ' << mypq.top();
		mypq.pop();
	}
	std::cout << '\n';

	return 0;
}

// priority_queue::empty
int priority_queue__empty()
{
	std::priority_queue<int> mypq;
	int sum(0);

	for (int i = 1; i <= 10; i++)
		mypq.push(i);

	while (!mypq.empty())
	{
		sum += mypq.top();
		mypq.pop();
	}

	std::cout << "total: " << sum << '\n';

	return 0;
}

// priority_queue::push/pop
int priority_queue__push_pop()
{
	std::priority_queue<int> mypq;

	mypq.push(30);
	mypq.push(100);
	mypq.push(25);
	mypq.push(40);

	std::cout << "Popping out elements...";
	while (!mypq.empty())
	{
		std::cout << ' ' << mypq.top();
		mypq.pop();
	}
	std::cout << '\n';

	return 0;
}

// priority_queue::size
int priority_queue__size()
{
	std::priority_queue<int> myints;
	std::cout << "0. size: " << myints.size() << '\n';

	for (int i = 0; i < 5; i++)
		myints.push(i);
	std::cout << "1. size: " << myints.size() << '\n';

	myints.pop();
	std::cout << "2. size: " << myints.size() << '\n';

	return 0;
}

// priority_queue::swap
int priority_queue__swap()
{
	std::priority_queue<int> foo, bar;
	foo.push(15);
	foo.push(30);
	foo.push(10);
	bar.push(101);
	bar.push(202);

	foo.swap(bar);

	std::cout << "size of foo: " << foo.size() << '\n';
	std::cout << "size of bar: " << bar.size() << '\n';

	return 0;
}

// priority_queue::top
int priority_queue__top()
{
	std::priority_queue<int> mypq;

	mypq.push(10);
	mypq.push(20);
	mypq.push(15);

	std::cout << "mypq.top() is now " << mypq.top() << '\n';

	return 0;
}

// swap priority_queues
int swap__()
{
	std::priority_queue<int> foo, bar;
	foo.push(15);
	foo.push(30);
	foo.push(10);
	bar.push(101);
	bar.push(202);

	swap(foo, bar);

	std::cout << "size of foo: " << foo.size() << '\n';
	std::cout << "size of bar: " << bar.size() << '\n';

	return 0;
}

int main()
{
	construct();
	// priority_queue__emplace();
	// priority_queue__empty();
	// priority_queue__push_pop();
	// priority_queue__size();
	// priority_queue__swap();
	// priority_queue__top();
	// swap__();
}