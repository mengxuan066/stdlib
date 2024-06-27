// accumulate example
#include <iostream>   // std::cout
#include <functional> // std::minus
#include <numeric>    // std::accumulate  std::adjacent_difference

int myfunction(int x, int y) { return x + 2 * y; }
struct myclass
{
    int operator()(int x, int y) { return x + 3 * y; }
} myobject;

int accumulate__()
{
    int init = 100;
    int numbers[] = {10, 20, 30};

    std::cout << "using default accumulate: ";
    std::cout << std::accumulate(numbers, numbers + 3, init);
    std::cout << '\n';

    std::cout << "using functional's minus: ";
    std::cout << std::accumulate(numbers, numbers + 3, init, std::minus<int>());
    std::cout << '\n';

    std::cout << "using custom function: ";
    std::cout << std::accumulate(numbers, numbers + 3, init, myfunction);
    std::cout << '\n';

    std::cout << "using custom object: ";
    std::cout << std::accumulate(numbers, numbers + 3, init, myobject);
    std::cout << '\n';

    return 0;
}

// adjacent_difference example
int myop(int x, int y) { return x + y; }

int adjacent_difference__()
{
    int val[] = {1, 2, 3, 5, 9, 11, 12};
    int result[7];

    // Compute adjacent difference of range 计算邻差的距离
    std::adjacent_difference(val, val + 7, result);
    std::cout << "using default adjacent_difference: ";
    for (int i = 0; i < 7; i++)
        std::cout << result[i] << ' ';
    std::cout << '\n';
    // Compute adjacent multiply of range 计算邻积
    std::adjacent_difference(val, val + 7, result, std::multiplies<int>());
    std::cout << "using functional operation multiplies: ";
    for (int i = 0; i < 7; i++)
        std::cout << result[i] << ' ';
    std::cout << '\n';
    // Compute adjacent add of range 计算邻和
    std::adjacent_difference(val, val + 7, result, myop);
    std::cout << "using custom function: ";
    for (int i = 0; i < 7; i++)
        std::cout << result[i] << ' ';
    std::cout << '\n';
    return 0;
}

// inner_product example
int myaccumulator(int x, int y) { return x - y; }
int myproduct(int x, int y) { return x + y; }

int inner_product__()
{
    int init = 100;
    int series1[] = {10, 20, 30};
    int series2[] = {1, 2, 3};

    // Compute cumulative inner product of range
    // 计算值域的累积内积
    /*
    * The behavior of this function template is equivalent to:
        template <class InputIterator1, class InputIterator2, class T>
        T inner_product (InputIterator1 first1, InputIterator1 last1,
                    InputIterator2 first2, T init)
        {
            while (first1!=last1) {
                 init = init + (*first1)*(*first2);
                // or: init = binary_op1 (init, binary_op2(*first1,*first2));
                 ++first1; ++first2;
            }
            return init;
        }
    */
    std::cout << "using default inner_product: ";
    std::cout << std::inner_product(series1, series1 + 3, series2, init);
    std::cout << '\n';
    /*
    template <class InputIterator1, class InputIterator2, class T,
          class BinaryOperation1, class BinaryOperation2>
   T inner_product (InputIterator1 first1, InputIterator1 last1,
                    InputIterator2 first2, T init,
                    BinaryOperation1 binary_op1,
                    BinaryOperation2 binary_op2);

    除了上面四个输入参数外，还多了两个二元可调用对象，
    第一个op1是对init最后返回结果的操作，版本1中默认为+
    第二个op2是对内积操作的自定义，版本1中默认为乘
    */
    std::cout << "using functional operations: ";
    std::cout << std::inner_product(series1, series1 + 3, series2, init,
                                    std::minus<int>(), std::divides<int>());
    std::cout << '\n';

    std::cout << "using custom functions: ";
    std::cout << std::inner_product(series1, series1 + 3, series2, init,
                                    myaccumulator, myproduct);
    std::cout << '\n';

    return 0;
}

// iota example
/*
Store increasing sequence

Assigns to every element in the range [first,last)
successive values of val, as if incremented with ++val after
each element is written.

The behavior of this function template is equivalent to:

template <class ForwardIterator, class T>
void iota (ForwardIterator first, ForwardIterator last, T val)
{
  while (first!=last) {
    *first = val;
    ++first;
    ++val;
  }
}
*/
int iota__()
{
    int numbers[10];
    std::iota(numbers, numbers + 10, 100);
    std::cout << "numbers:";
    for (int &i : numbers)
        std::cout << ' ' << i;
    std::cout << '\n';
    return 0;
}

// partial_sum example
/*
Compute partial sums of range

Assigns to every element in the range starting at result the partial
sum of the corresponding elements in the range [first,last).

The behavior of this function template is equivalent to:

template <class InputIterator, class OutputIterator>
   OutputIterator partial_sum (InputIterator first, InputIterator last,
                               OutputIterator result)
{
  if (first!=last) {
    typename iterator_traits<InputIterator>::value_type val = *first;
    *result = val;
    while (++first!=last) {
      val = val + *first;   // or: val = binary_op(val,*first)
      *++result = val;
    }
    ++result;
  }
  return result;
}
*/
int myope(int x, int y) { return x + y + 1; }
int partial_sum__()
{
    int val[] = {1, 2, 3, 4, 5};
    int result[5];

    // Compute partial sums of range
    std::partial_sum(val, val + 5, result);
    std::cout << "using default partial_sum: ";
    for (int i = 0; i < 5; i++)
        std::cout << result[i] << ' ';
    std::cout << '\n';

    // Compute partial factorial of range
    std::partial_sum(val, val + 5, result, std::multiplies<int>());
    std::cout << "using functional operation multiplies: ";
    for (int i = 0; i < 5; i++)
        std::cout << result[i] << ' ';
    std::cout << '\n';

    std::partial_sum(val, val + 5, result, myope);
    std::cout << "using custom function: ";
    for (int i = 0; i < 5; i++)
        std::cout << result[i] << ' ';
    std::cout << '\n';
    return 0;
}

int main()
{
    // accumulate__();
    // adjacent_difference__();
    // inner_product__();
    // iota__();
    partial_sum__();
}