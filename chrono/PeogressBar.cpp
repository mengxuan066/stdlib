#include <iostream>
#include <ctime>
#include <ratio>
#include <chrono>
#include <Windows.h>
#include <iomanip>
using namespace std;


int aa = 5;
int bb = 7;
int total = aa * bb;
int count = 0;

void sle()
{
    Sleep(500);
}

void showProgress(double progress)
{
    std::cout << "\r";
    double precent = progress * 100;

    // 设置进度条的长度为50个字符
    int barWidth = 50;

    // 输出进度条
    std::cout << '[';
    int pos = barWidth * (progress / total);
    for (int i = 0; i < barWidth; ++i)
    {
        if (i < pos)
            std::cout << '=';
        else if (i == pos)
            std::cout << '>';
        else
            std::cout << ' ';
    }
    std::cout << "] " << precent/total << "% ";

    // 如果进度未完成，则输出换行符，否则保持在同一行
    if (progress < 1)
        std::cout << std::flush;
}


int main()
{
    for (int i = 0; i < aa; i++)
    {
        for (int j = 0; j < bb; j++)
        {
            count++;
            std::chrono::system_clock::time_point startTime = std::chrono::system_clock::now();
            sle();
            std::chrono::system_clock::time_point endTime = std::chrono::system_clock::now();
            showProgress(count);
            std::cout << "It is expected to take " << std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count() * (total - count) << " ms" ;
        }
    }
}