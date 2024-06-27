#include <iostream>
#include <string>
#include <set>

bool fncomp(int lhs, int rhs) { return lhs < rhs; }

struct classcomp
{
    bool operator()(const int &lhs, const int &rhs) const
    {
        return lhs < rhs;
    }
};

// constructing multisets
int constructing__()
{
    std::multiset<int> first; // empty multiset of ints
    int myints[] = {10, 20, 30, 20, 20};
    std::multiset<int> second(myints, myints + 5);           // pointers used as iterators
    std::multiset<int> third(second);                        // a copy of second
    std::multiset<int> fourth(second.begin(), second.end()); // iterator ctor.

    std::multiset<int, classcomp> fifth; // class as Compare

    bool (*fn_pt)(int, int) = fncomp;
    std::multiset<int, bool (*)(int, int)> sixth(fn_pt); // function pointer as Compare

    return 0;
}

// multiset::begin/end
#include <iostream>
#include <set>

int multiset__begin_end()
{
    int myints[] = {42, 71, 71, 71, 12};
    std::multiset<int> mymultiset(myints, myints + 5);

    std::multiset<int>::iterator it;

    std::cout << "mymultiset contains:";
    for (std::multiset<int>::iterator it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;

    std::cout << '\n';

    return 0;
}

// multiset::cbegin/cend
int multiset__cbegin_cend()
{
    std::multiset<int> mymultiset = {10, 20, 30, 20, 10};

    std::cout << "mymultiset contains:";
    for (auto it = mymultiset.cbegin(); it != mymultiset.cend(); ++it)
        std::cout << ' ' << *it;

    std::cout << '\n';

    return 0;
}

// multiset::clear
int multiset__clear()
{
    std::multiset<int> mymultiset;

    mymultiset.insert(11);
    mymultiset.insert(42);
    mymultiset.insert(11);

    std::cout << "mymultiset contains:";
    for (std::multiset<int>::iterator it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    mymultiset.clear();
    mymultiset.insert(200);
    mymultiset.insert(100);

    std::cout << "mymultiset contains:";
    for (std::multiset<int>::iterator it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;

    std::cout << '\n';

    return 0;
}

// multiset::count
int multiset__count()
{
    int myints[] = {10, 73, 12, 22, 73, 73, 12};
    std::multiset<int> mymultiset(myints, myints + 7);

    std::cout << "73 appears " << mymultiset.count(73) << " times in mymultiset.\n";

    return 0;
}

// multiset::crbegin/crend
int multiset__crbegin_crend()
{
    std::multiset<int> mymultiset = {10, 20, 30, 20, 10};

    std::cout << "mymultiset backwards:";
    for (auto rit = mymultiset.crbegin(); rit != mymultiset.crend(); ++rit)
        std::cout << ' ' << *rit;

    std::cout << '\n';

    return 0;
}

// multiset::emplace
int multiset__emplace()
{
    std::multiset<std::string> mymultiset;

    mymultiset.emplace("foo");
    mymultiset.emplace("bar");
    mymultiset.emplace("foo");

    std::cout << "mymultiset contains:";
    for (const std::string &x : mymultiset)
        std::cout << ' ' << x;
    std::cout << '\n';

    return 0;
}

// multiset::emplace_hint
int multiset__emplace_hint()
{
    std::multiset<std::string> mymultiset;
    auto it = mymultiset.cbegin();

    mymultiset.emplace_hint(it, "apple");
    it = mymultiset.emplace_hint(mymultiset.cend(), "orange");
    it = mymultiset.emplace_hint(it, "melon");
    mymultiset.emplace_hint(it, "melon");

    std::cout << "mymultiset contains:";
    for (const std::string &x : mymultiset)
        std::cout << ' ' << x;
    std::cout << '\n';

    return 0;
}

// multiset::empty
int multiset__empty()
{
    std::multiset<int> mymultiset;

    mymultiset.insert(10);
    mymultiset.insert(20);
    mymultiset.insert(10);

    std::cout << "mymultiset contains:";
    while (!mymultiset.empty())
    {
        std::cout << ' ' << *mymultiset.begin();
        mymultiset.erase(mymultiset.begin());
    }
    std::cout << '\n';

    return 0;
}

// multiset::equal_elements
typedef std::multiset<int>::iterator It; // aliasing the iterator type used
int multiset__equal_elements()
{
    int myints[] = {77, 30, 16, 2, 30, 30};
    std::multiset<int> mymultiset(myints, myints + 6); // 2 16 30 30 30 77

    std::pair<It, It> ret = mymultiset.equal_range(30); //      ^        ^

    mymultiset.erase(ret.first, ret.second);

    std::cout << "mymultiset contains:";
    for (It it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    return 0;
}

// erasing from multiset
int multiset__erase()
{
    std::multiset<int> mymultiset;
    std::multiset<int>::iterator it;

    // insert some values:
    mymultiset.insert(40); // 40
    for (int i = 1; i < 7; i++)
        mymultiset.insert(i * 10); // 10 20 30 40 40 50 60

    it = mymultiset.begin();
    it++; //    ^

    mymultiset.erase(it); // 10 30 40 40 50 60

    mymultiset.erase(40); // 10 30 50 60

    it = mymultiset.find(50);
    mymultiset.erase(it, mymultiset.end()); // 10 30

    std::cout << "mymultiset contains:";
    for (it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    return 0;
}

// multiset::find
int multiset__find()
{
    std::multiset<int> mymultiset;
    std::multiset<int>::iterator it;

    // set some initial values:
    for (int i = 1; i <= 5; i++)
        mymultiset.insert(i * 10); // 10 20 30 40 50
    it = mymultiset.find(20);
    mymultiset.erase(it);
    mymultiset.erase(mymultiset.find(40));

    std::cout << "mymultiset contains:";
    for (it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    return 0;
}

// multiset::get_allocator
int multiset__get_allocator()
{
    std::multiset<int> mymultiset;
    int *p;
    unsigned int i;

    // allocate an array of 5 elements using myset's allocator:
    p = mymultiset.get_allocator().allocate(5);

    // assign some values to array
    for (i = 0; i < 5; i++)
        p[i] = (i + 1) * 10;

    std::cout << "The allocated array contains:";
    for (i = 0; i < 5; i++)
        std::cout << ' ' << p[i];
    std::cout << '\n';

    mymultiset.get_allocator().deallocate(p, 5);

    return 0;
}

// multiset::insert (C++98)
int multiset__insert()
{
    std::multiset<int> mymultiset;
    std::multiset<int>::iterator it;

    // set some initial values:
    for (int i = 1; i <= 5; i++)
        mymultiset.insert(i * 10); // 10 20 30 40 50

    it = mymultiset.insert(25);
    it = mymultiset.insert(it, 27); // max efficiency inserting
    it = mymultiset.insert(it, 29); // max efficiency inserting
    it = mymultiset.insert(it, 24); // no max efficiency inserting (24<29)

    int myints[] = {5, 10, 15};
    mymultiset.insert(myints, myints + 3);

    std::cout << "mymultiset contains:";
    for (it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    return 0;
}

// multiset::max_size
int multiset__max_size()
{
    std::multiset<int> mymultiset;
    if (mymultiset.max_size() > 1000)
    {
        for (int i = 0; i < 1000; i++)
            mymultiset.insert(i);
        std::cout << "The multiset contains 1000 elements.\n";
    }
    else
        std::cout << "The multiset could not hold 1000 elements.\n";

    return 0;
}

// multiset::size
int multiset__size()
{
    std::multiset<int> myints;
    std::cout << "0. size: " << myints.size() << '\n';

    for (int i = 0; i < 10; i++)
        myints.insert(i);
    std::cout << "1. size: " << myints.size() << '\n';

    myints.insert(5);
    std::cout << "2. size: " << myints.size() << '\n';

    myints.erase(5);
    std::cout << "3. size: " << myints.size() << '\n';

    return 0;
}

// multiset::rbegin/rend
int multiset__rbegin_rend()
{
    int myints[] = {77, 16, 2, 30, 30};
    std::multiset<int> mymultiset(myints, myints + 5);

    std::cout << "mymultiset contains:";
    for (std::multiset<int>::reverse_iterator rit = mymultiset.rbegin(); rit != mymultiset.rend(); ++rit)
        std::cout << ' ' << *rit;

    std::cout << '\n';

    return 0;
}

// assignment operator with multisets
int multiset__operator__()
{
    int myints[] = {19, 81, 36, 36, 19};
    std::multiset<int> first(myints, myints + 5); // multiset with 5 ints
    std::multiset<int> second;                    // empty multiset

    second = first;               // now second contains the 5 ints
    first = std::multiset<int>(); // and first is empty

    std::cout << "Size of first: " << first.size() << '\n';
    std::cout << "Size of second: " << second.size() << '\n';
    return 0;
}

// multiset::key_comp
int multiset__key_comp()
{
    std::multiset<int> mymultiset;
    for (int i = 0; i < 5; i++)
        mymultiset.insert(i);

    std::multiset<int>::key_compare mycomp = mymultiset.key_comp();
    std::cout << "mymultiset contains:";
    int highest = *mymultiset.rbegin();
    std::multiset<int>::iterator it = mymultiset.begin();
    do
    {
        std::cout << ' ' << *it;
    } while (mycomp(*it++, highest));
    std::cout << '\n';
    return 0;
}
/* 
    In set containers, the keys to sort the elements are the values themselves,
     therefore value_comp and its sibling member function key_comp are equivalent.
*/

// multiset::value_comp
int multiset__value_comp()
{
    std::multiset<int> mymultiset;

    std::multiset<int>::value_compare mycomp = mymultiset.value_comp();

    for (int i = 0; i < 7; i++)
        mymultiset.insert(i);

    std::cout << "mymultiset contains:";

    int highest = *mymultiset.rbegin();
    std::multiset<int>::iterator it = mymultiset.begin();
    do
    {
        std::cout << ' ' << *it;
    } while (mycomp(*it++, highest));

    std::cout << '\n';

    return 0;
}

// multiset::lower_bound/upper_bound
int multiset__lower_bound_upper_bound()
{
    std::multiset<int> mymultiset;
    std::multiset<int>::iterator itlow, itup;

    for (int i = 1; i < 8; i++)
        mymultiset.insert(i * 10);      // 10 20 30 40 50 60 70

    itlow = mymultiset.lower_bound(25); // 不小于，要么当前元素，不存在则下一个
    itup = mymultiset.upper_bound(45);  // 不大于，要么当前元素，不存在则上一个

    mymultiset.erase(itlow, itup); // 10 20 50 60 70

    std::cout << "mymultiset contains:";
    for (std::multiset<int>::iterator it = mymultiset.begin(); it != mymultiset.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    return 0;
}

// multiset comparisons
int multiset__comparipngs()
{
    std::multiset<int> foo, bar;
    foo.insert(10);
    bar.insert(20);
    bar.insert(20);
    foo.insert(30);

    // foo ({10,30}) vs bar ({20,20}):
    if (foo == bar)
        std::cout << "foo and bar are equal\n";
    if (foo != bar)
        std::cout << "foo and bar are not equal\n";
    if (foo < bar)
        std::cout << "foo is less than bar\n";
    if (foo > bar)
        std::cout << "foo is greater than bar\n";
    if (foo <= bar)
        std::cout << "foo is less than or equal to bar\n";
    if (foo >= bar)
        std::cout << "foo is greater than or equal to bar\n";

    return 0;
}

// swap (multiset overload)
int swap__()
{
    int myints[] = {12, 75, 12, 35, 20, 35};
    std::multiset<int> first(myints, myints + 3);      // 12,12,75
    std::multiset<int> second(myints + 3, myints + 6); // 20,35,35

    swap(first, second);

    std::cout << "first contains:";
    for (std::multiset<int>::iterator it = first.begin(); it != first.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    std::cout << "second contains:";
    for (std::multiset<int>::iterator it = second.begin(); it != second.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << '\n';

    return 0;
}

int main()
{
    // constructing__();
    // multiset__begin_end();
    // multiset__cbegin_cend();
    // multiset__clear();
    // multiset__count();
    // multiset__crbegin_crend();
    // multiset__emplace();
    // multiset__emplace_hint();
    // multiset__empty();
    // multiset__equal_elements();
    // multiset__find();
    // multiset__get_allocator();
    // multiset__insert();
    // multiset__max_size();
    // multiset__size();
    // multiset__rbegin_rend();
    // multiset__operator__();
    multiset__key_comp();
    multiset__value_comp();
    // multiset__lower_bound_upper_bound();
    // multiset__comparipngs();
    // swap__();
}