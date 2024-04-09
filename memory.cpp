#include <iostream>
#include <memory>
#include <type_traits>

// dynamic_pointer_cast  brief : dynamic cast to share_ptr
struct base
{
    int value;
	virtual ~base(){}
};
struct derived
    : public base
{
};
void func1()
{
    std::shared_ptr<base> sp0(new derived);
    std::shared_ptr<derived> sp1 = std::dynamic_pointer_cast<derived>(sp0);
    sp0->value = 3;
    std::cout << "sp1->value == " << sp1->value << std::endl;
}

// get_deleter
struct deleter
{
    void operator()(base *pb)
    {
        delete pb;
    }
};
void func2()
{
    std::shared_ptr<base> sp0(new base);
    sp0->value = 3;
    std::cout << "get_deleter(sp0) != 0 == " << std::boolalpha
              << (std::get_deleter<deleter>(sp0) != 0) << std::endl;
    std::shared_ptr<base> sp1(new base, deleter());
    sp0->value = 3;
    std::cout << "get_deleter(sp1) != 0 == " << std::boolalpha
              << (std::get_deleter<deleter>(sp1) != 0) << std::endl;
}

//int main()
//{
//	std::cout << (7 > 9);
//    return (0);
//}