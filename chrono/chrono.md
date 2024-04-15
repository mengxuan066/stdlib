#### ratio

​	时间节拍(时间精度)
​    template <intmax_t N, intmax_t D = 1> class ratio;
​        N为分子，D为分母，默认用秒表示时间
​        ratio<60,1> minute
​        retio<1,1000> millisecond

#### 时间单位

​    纳秒（nanoseconds）： std::chrono::nanoseconds
​    微秒（microseconds）：std::chrono::microseconds
​    毫秒（milliseconds）：   std::chrono::milliseconds
​    秒（seconds）：     		 std::chrono::seconds
​    分钟（minutes）：     	 std::chrono::minutes
​    小时（hours）：        	  std::chrono::hours

#### 精度

​    整数类型精度：   std::chrono::duration<int, TimeUnit>
​    长整数类型精度： std::chrono::duration<long, TimeUnit>
​    浮点类型精度：   std::chrono::duration<float, TimeUnit>
​    双精度类型精度： std::chrono::duration<double, TimeUnit>

#### 时间单位精度示例

```c++
// 示例
    using namespace std::chrono;

    // 表示10毫秒的duration，使用整数类型精度
    duration<int, std::milli> duration1(10);

    // 表示5秒的duration，使用长整数类型精度
    duration<long, std::seconds> duration2(5);

    // 表示2.5秒的duration，使用浮点类型精度
    duration<float, std::seconds> duration3(2.5);

    // 表示1分钟的duration，使用双精度类型精度
    duration<double, std::minutes> duration4(1);

    // 可以使用auto关键字自动推导出duration的类型
    auto duration5 = duration<int, std::micro>(100);

```

#### duration时间段

​    std::chrono::duration<int> twentySeconds(20);
​    std::chrono::duration<double, std::ratio<60>> halfAMinute (0.5);
​    std::chrono::duration<long,std::ratio<l,1000>> oneMillisecond(l);
​    所以，
​    第一个duration<int>，指明片刻个数是整形，默认单位是1秒， twentySeconds(20)创建对象初始化20秒。
​    第二个duration<double, std::ratio<60>>，片刻个数可以是小数 halfAMinute (0.5)0.5个60秒。
​    第三个同理。

```c++
#include <iostream>
#include <ctime>
#include <ratio>
#include <chrono>
#include <Windows.h>

// duration转换单位
// 存在隐式转换，但是只能大单位转换小单位
void duration_()
{
    // 创建时间段 对象
    std::chrono::seconds twentySeconds(20); // 20秒
    std::chrono::hours oneDay(24);          // 一天24小时
    std::chrono::milliseconds ms(0);        // 0毫秒
    // 算数操作+隐式转换
    ms += oneDay + twentySeconds; // 86 400 000+ 20 000 = 86420 000 milliseconds;
    --ms;                         // 86419999milliseconds;
    ms *= 2;                      // 172839998 milliseconds;
    // 打印
    std::cout << ms.count() << "ms" << std::endl;
    std::cout << std::chrono::nanoseconds(ms).count() << "ns" << std::endl; // ms 转换成纳秒，并显示
}
```

####   duration总结

​	操作                  			结果

​    duration d             	 Default 构造函数；建立一个 duration(default-initialized)
​    duration d(d2)           Copy 构造函数；复制一个 duration （d2 可能拥有不同的单位类型）
​    duration d(val)          以d的单位类型建立一个duration，
​    d = d2                 		将 duration d2 赋值给d (可存在隐式转换)拥有 val tick
​    d.count()               	 返回 duration d的tick数量
​    duration_cast<D>(d)     返回的是“duration d 显式转换为类型D”的结果
​    duration::zero()         获得长度为 0的 duration
​    duration::max()         获得此类型之最大可能的 duration
​    duration::min()          获得此类型之最小可能的 duration
​    duration::rep             获得 tick 的类型
​    duration::period        获得单位类型（unit type）的类型

#### Clock时钟

​    操作              					效果

​    clock::duration      	获得 clock 的 duration 类型
​    clock::rep            	   获得 tick 类型（等价于 clock::duration: :rep)
​    clock:::period      	  获得单位类型的类型（等价于clock::period）
​    clock::time_point      获得 clock的timepoint类型
​    clock::is_steady     	获得 true——如果 clock 是steady
​    clock::now()         	  获得一个用来表现目前时间的 time_point

#### time_point操作函数

操作函数          			返回类型         					效果

​    timepoint t        timepoint      Default 构造函数，根据目前的 epoch 建立一个 timepoint
​    timepoint t(tp2)   timepoint      建立一个timepoint等于tp2 (其 duration单元可更精细)
​    timepoint t(d)     timepoint      建立一个timepoint,拥有epoch之后的duration d
​    time_point_cast<C,D> (tp)   timepoint   将 tp 转换为一个以 clock C和 duration D 表现的timepoint（精细度可以变粗）
​    tp += d            timepoint      为当前的timepoint tp 加上 duration d
​    tp -= d            timepoint      为当前的timepoint tp减去duration d
​    tp + d             timepoint      返回一个新的 timepoint,其值为 tp 加上duration d
​    d + tp             timepoint      返回一个新的 timepoint,其值为 tp 加上duration d
​    tp - d             timepoint      返回一个新的 timepoint,其值为 tp 减去duration d
​    tp1 - tp2          duration       返回timepoint tp1和tp2之间的duration
​    tp1 == tp2         bool           返回timepoint tp1 是否等于timepointtp2
​    tp1 != tp2         bool           返回timepoint tp1 是否异于timepointtp2
​    tp1 < tp2          bool           返回timepoint tp1 是否在timepoint tp2之前
​    tp1 <= tp2         bool           返回timepoint tp1 是否不在timepointtp2之后
​    tp1 > tp2          bool           返回timepoint tp1 是否在 timepoint tp2之后
​    tp1 >= tp2         bool           返回timepoint tp1 是否不在timepointtp2之前
​    tp.time_since_epoch()  duration   返回一个 duration 表示 epoch 和 timepoint tp之间
​    timepoint::min()   timepoint      返回 type timepoint 的第一个可能的timepoint
​    timepoint::max()   timepoint      返回 type timepoint 的最后一个可能的timepoint

/*
template <class Clock, class Duration = typename Clock::duration>
    timepoint（时间点） = epoch(起始点) + duration（时间段）
    timepoint t ;   //根据当前的epoch建立一个timepoint
    t+= d;          //加上一个时间段就可以得到一个新的 timepoint
*/

```cc
void clock_()
{

    // 测试1
    //  用system_clock作为时钟，seconds作为单位 创建对象tp 初始化 2 秒
    std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp(std::chrono::seconds(2));
    // 打印 tp距离起点的 duration （seconds）的个数
    std::cout << "to epoch : " << tp.time_since_epoch().count() << "s" << std::endl;
    // to epoch : 2s
    // 测试2
    //  用system_clock作为时钟，seconds作为单位 创建对象tp 初始化 1分钟
    std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp1(std::chrono::minutes(1));
    // 打印 tp距离起点的 duration （seconds）的个数
    std::cout << "to epoch : " << tp1.time_since_epoch().count() << "s" << std::endl;
    // to epoch : 60s
}
```



#### C++ 标准库提供的三个clock

​    1 system_clock
​        它所表现的timepoint将关联至现行系统的即时时钟(real-time clock)
​        这个clock提供便捷函数to_time_t()和from_time_t().允许我们在timepoint和
​         “C的系统时间类型” time_t之间转换， 这意味着你可转换至／自日历时间
​    2 steady_clock
​        它保证绝不会被调整。 “因此当实际时间流逝， 其timepoint值绝不会减少，
​        而且这些timepoint相对于真实时间都有稳定的前进速率。
​    3 high_resolution_clock
​        它表现的是当前系统中带有最短tick周期的clock.
​        注意， 标准库井不强制规定上述clock的精准度 epoch “最小和最大timepoint的范围

#### 每种clock的特点和适用场景

（1）system_clock：

特点：system_clock是一个系统级别的时钟，用于表示实时时钟，它的时间点是与系统相关联的。它可以受到时钟调整和时区的影响。
适用场景：system_clock适用于获取当前的系统时间、进行日常时间计算和显示。它通常被用作默认的时钟类型。
（2）steady_clock：

特点：steady_clock是一个单调递增的时钟，不受任何时钟调整或时区的影响，提供了一个稳定、可靠的时间基准。
适用场景：steady_clock适用于测量时间间隔、计算算法的执行时间等希望得到稳定和可靠时间测量的场景。由于不受时钟调整的影响，它特别适合用于计算程序的运行时间、测量短时间间隔等要求精确性的计时操作。
（3）high_resolution_clock：

特点：high_resolution_clock是一个可用于测量小时间间隔的时钟，通常使用最高分辨率的时钟源来提供更高的时间精度。在大部分平台上，high_resolution_clock是steady_clock的别名，因此也是一个单调递增的时钟。
适用场景：high_resolution_clock可以用于需要更高时间精度的场景，比如测量微小的时间间隔、对性能进行优化的任务，或者需要尽可能精确的时间测量。
注意：不同的平台可能对这些时钟的实现有所不同，最小时间单位也可能有所不同。可以使用duration_cast将时间间隔转换为所需的时间单位（例如秒、毫秒、纳秒等）。

如果需要表示当前实时时间、进行日常时间计算和显示，可以使用system_clock。而如果需要测量时间间隔、计算算法的执行时间等，可以使用steady_clock。如果需要更高的时间精度，可以使用high_resolution_clock。



#### 不同类型的时钟的示例：

```c++
void different_clock()
{
    using namespace std::chrono;

    // 使用system_clock获取当前时间
    system_clock::time_point system_now = system_clock::now();

    // 使用steady_clock获取开始时间
    steady_clock::time_point steady_start = steady_clock::now();

    Sleep(300);

    // 使用steady_clock获取结束时间
    steady_clock::time_point steady_end = steady_clock::now();

    // 使用high_resolution_clock获取开始时间
    high_resolution_clock::time_point high_res_start = high_resolution_clock::now();

    Sleep(500);

    // 使用high_resolution_clock获取结束时间
    high_resolution_clock::time_point high_res_end = high_resolution_clock::now();

    // 输出时间间隔
    duration<double> steady_duration = duration_cast<duration<double>>(steady_end - steady_start);
    duration<double> high_res_duration = duration_cast<duration<double>>(high_res_end - high_res_start);

    std::cout << "Steady duration: " << steady_duration.count() << " seconds.\n";
    std::cout << "High resolution duration: " << high_res_duration.count() << " seconds.\n";
}
```



#### 应用示例

```c++
// 定时任务
#include <iostream>
#include <chrono>
#include <thread>

int main()
{
    while (true)
    {
        std::cout << "Hello, World!" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
```



```c++
// 测量代码执行时间：使用std::chrono::steady_clock可以测量代码块的执行时间。测量排序算法的执行时间：
#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>

int main()
{
    std::vector<int> nums = {5, 2, 8, 1, 9};

    auto start = std::chrono::steady_clock::now();
    std::sort(nums.begin(), nums.end());
    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double> diff = end - start;
    std::cout << "Sorting took " << diff.count() << " seconds." << std::endl;

    return 0;
}
```



```c++
// 使代码跨平台。使用std::chrono可以实现跨平台的时间处理，避免依赖于特定平台的系统调用。获取当前时间点并打印出来：
#include <iostream>
#include <chrono>

int main()
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::cout << "Current time: " << std::ctime(&time) << std::endl;

    return 0;
}
```

```c++
// 时间格式化：std::chrono库提供了一些用于格式化时间的函数和类。可以使用std::put_time函数将时间对象格式化为字符串，并指定所需的时间格式。它接受一个时间对象和格式化字符串作为参数，返回一个格式化后的字符串。示例代码如下：
#include <iostream>
#include <chrono>
#include <iomanip>

int main()
{
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::cout << "Current time: " << std::put_time(std::localtime(&t), "%c") << std::endl;
    return 0;
}
```



#### 总结

C++的std::chrono时间库提供了处理时间相关操作的功能。
核心概念：

1. 时钟（Clock）：表示时间的源头，提供了时间的基准和刻度。常见的时钟有系统时钟（system_clock）、稳定时钟（steady_clock）和高精度时钟（high_resolution_clock）。
2. 时间点（Time Point）：表示特定时钟上的一个时间。时间点可使用时钟的成员函数now()获取，也可以通过时钟的to_time_point()函数从时间表示转换得到。
3. 时间间隔（Duration）：表示一段时间的表示，可以是秒、毫秒、微秒、纳秒等等。时间间隔的类型为duration，比如duration<int, std::ratio<1, 1000>>表示毫秒。

使用方法：

（1）获取当前时间点：使用时钟的now()成员函数可以获取当前时间点，返回一个时间点对象。
    std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
（2）计算时间间隔：使用时间点对象相减可以计算时间间隔，返回一个时间间隔对象。
    std::chrono::duration<double> diff = end - start;
    double seconds = diff.count();
（3）休眠指定时间：使用std::this_thread::sleep_for()函数可以使当前线程休眠指定的时间间隔。
    std::this_thread::sleep_for(std::chrono::seconds(1));
（4）转换时间表示：可以通过时钟的成员函数to_time_t()将时间点对象转换为time_t表示，或使用ctime()函数将time_t转换为字符串表示。
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::cout << "Current time: " << std::ctime(&time) << std::endl;