#include <iostream> // std::cout
#include <deque>    // std::deque
#include <list>     // std::list
#include <queue>    // std::queue

// constructing queues
int construct()
{
    std::deque<int> mydeck(3, 100); // deque with 3 elements
    std::list<int> mylist(2, 200);  // list with 2 elements

    std::queue<int> first;          // empty queue
    std::queue<int> second(mydeck); // queue initialized to copy of deque

    std::queue<int, std::list<int>> third; // empty queue with list as underlying container
    std::queue<int, std::list<int>> fourth(mylist);

    std::cout << "size of first: " << first.size() << '\n';
    std::cout << "size of second: " << second.size() << '\n';
    std::cout << "size of third: " << third.size() << '\n';
    std::cout << "size of fourth: " << fourth.size() << '\n';

    return 0;
}

// queue::back
int queue__back()
{
    std::queue<int> myqueue;

    myqueue.push(12);
    myqueue.push(75); // this is now the back

    myqueue.back() -= myqueue.front();

    std::cout << "myqueue.back() is now " << myqueue.back() << '\n';

    return 0;
}

// queue::emplace
int queue__emplace()
{
    std::queue<std::string> myqueue;

    myqueue.emplace("First sentence");
    myqueue.emplace("Second sentence");

    std::cout << "myqueue contains:\n";
    while (!myqueue.empty())
    {
        std::cout << myqueue.front() << '\n';
        myqueue.pop();
    }

    return 0;
}

// queue::empty
int queue__empty()
{
    std::queue<int> myqueue;
    int sum(0);

    for (int i = 1; i <= 10; i++)
        myqueue.push(i);

    while (!myqueue.empty())
    {
        sum += myqueue.front();
        myqueue.pop();
    }

    std::cout << "total: " << sum << '\n';

    return 0;
}

// queue::front
int queue__front()
{
    std::queue<int> myqueue;

    myqueue.push(77);
    myqueue.push(16);

    myqueue.front() -= myqueue.back(); // 77-16=61

    std::cout << "myqueue.front() is now " << myqueue.front() << '\n';

    return 0;
}

// queue::push/pop
int queue__push_pop()
{
    std::queue<int> myqueue;
    int myint;

    std::cout << "Please enter some integers (enter 0 to end):\n";

    do
    {
        std::cin >> myint;
        myqueue.push(myint);
    } while (myint);

    std::cout << "myqueue contains: ";
    while (!myqueue.empty())
    {
        std::cout << ' ' << myqueue.front();
        myqueue.pop();
    }
    std::cout << '\n';

    return 0;
}

// queue::size
int queue__size ()
{
  std::queue<int> myints;
  std::cout << "0. size: " << myints.size() << '\n';

  for (int i=0; i<5; i++) myints.push(i);
  std::cout << "1. size: " << myints.size() << '\n';

  myints.pop();
  std::cout << "2. size: " << myints.size() << '\n';

  return 0;
}


// queue::swap
int queue__swap ()
{
  std::queue<int> foo,bar;
  foo.push (10); foo.push(20); foo.push(30);
  bar.push (111); bar.push(222);

  foo.swap(bar);

  std::cout << "size of foo: " << foo.size() << '\n';
  std::cout << "size of bar: " << bar.size() << '\n';

  return 0;
}


// swap queues
int swap__ ()
{
  std::queue<int> foo,bar;
  foo.push (10); foo.push(20); foo.push(30);
  bar.push (111); bar.push(222);

  swap(foo,bar);

  std::cout << "size of foo: " << foo.size() << '\n';
  std::cout << "size of bar: " << bar.size() << '\n';

  return 0;
}

int main()
{
    // construct();
    // queue__back();
    // queue__emplace();
    // queue__empty();
    // queue__front();
    // queue__push_pop();
    queue__size();
    queue__swap();
    // swap__();
}