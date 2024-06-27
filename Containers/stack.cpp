#include <iostream> // std::cout
#include <string>   // std::string, std::getline(string)
#include <stack>    // std::stack
#include <vector>   // std::vector
#include <deque>    // std::deque

// constructing stacks
int stack__constructing__()
{
    std::deque<int> mydeque(3, 100);   // deque with 3 elements
    std::vector<int> myvector(2, 200); // vector with 2 elements

    std::stack<int> first;           // empty stack
    std::stack<int> second(mydeque); // stack initialized to copy of deque

    std::stack<int, std::vector<int>> third; // empty stack using vector
    std::stack<int, std::vector<int>> fourth(myvector);

    std::cout << "size of first: " << first.size() << '\n';
    std::cout << "size of second: " << second.size() << '\n';
    std::cout << "size of third: " << third.size() << '\n';
    std::cout << "size of fourth: " << fourth.size() << '\n';

    return 0;
}

// stack::emplace
int stack__emplace()
{
    std::stack<std::string> mystack;

    mystack.emplace("First sentence");
    mystack.emplace("Second sentence");

    std::cout << "mystack contains:\n";
    while (!mystack.empty())
    {
        std::cout << mystack.top() << '\n';
        mystack.pop();
    }

    return 0;
}

// stack::empty
int stack__empty()
{
    std::stack<int> mystack;
    int sum(0);

    for (int i = 1; i <= 10; i++)
        mystack.push(i);

    while (!mystack.empty())
    {
        sum += mystack.top();
        mystack.pop();
    }

    std::cout << "total: " << sum << '\n';

    return 0;
}

// stack::push/pop
int stack__push_pop()
{
    std::stack<int> mystack;

    for (int i = 0; i < 5; ++i)
        mystack.push(i);

    std::cout << "Popping out elements...";
    while (!mystack.empty())
    {
        std::cout << ' ' << mystack.top();
        mystack.pop();
    }
    std::cout << '\n';

    return 0;
}

// stack::size
int stack__size()
{
    std::stack<int> myints;
    std::cout << "0. size: " << myints.size() << '\n';

    for (int i = 0; i < 5; i++)
        myints.push(i);
    std::cout << "1. size: " << myints.size() << '\n';

    myints.pop();
    std::cout << "2. size: " << myints.size() << '\n';

    return 0;
}

// stack::top
int stack__top()
{
    std::stack<int> mystack;

    mystack.push(10);
    mystack.push(20);

    mystack.top() -= 5;

    std::cout << "mystack.top() is now " << mystack.top() << '\n';

    return 0;
}

// stack::swap
int stack__swap()
{
    std::stack<int> foo, bar;
    foo.push(10);
    foo.push(20);
    foo.push(30);
    bar.push(111);
    bar.push(222);

    foo.swap(bar);

    std::cout << "size of foo: " << foo.size() << '\n';
    std::cout << "size of bar: " << bar.size() << '\n';

    return 0;
}

// swap stacks
int swap__()
{
    std::stack<int> foo, bar;
    foo.push(10);
    foo.push(20);
    foo.push(30);
    bar.push(111);
    bar.push(222);

    swap(foo, bar);

    std::cout << "size of foo: " << foo.size() << '\n';
    std::cout << "size of bar: " << bar.size() << '\n';

    return 0;
}

int main()
{
    stack__constructing__();
    stack__emplace();
    stack__empty();
    stack__push_pop();
    stack__size();
    stack__top();
    stack__swap();
    swap__();
}