#include "DxWordDoc.h"
#include "DxWindowImpl.h"
#include "DxApplication.h"
#include "DxWidget.h"
#include "IEventInterface.h"
#include "MDx11BasicGeometry.h"
#include <HPath_File.h>
#include "DxLabel.h"
#include "DxTextBlock.h"
#include "DxEditWidget.h"
#include "DxEdit.h"
#include "DxListWindow.h"
#include "DxTableWidget.h"
#include <MTLDataBind.h>
#include <MTLSlot.h>
#include <MVector.h>
#include <MParallelFun.h>
#include "DxTreeItem.h"
#include "DxTreeWindow.h"
#include "DxTabWidget.h"
#include "DxCheckBox.h"
#include "DxRadioButton.h"
#include "DxPushButton.h"
#include "DxProgressBar.h"
#include "DxComboBox.h"
#include "DxSpinBox.h"
#include "DxGroupBox.h"
#include "DxLayout.h"
#include "DxWindow.h"
#include "DxFloatWindow.h"
#include "DxMenu.h"
#include "DxDialog.h"
#include "DxAction.h"
#include "Dx3DWidget.h"
#include "MPlotWindow.h"
#include "DxTableWindow.h"
#include "DxColorPalette.h"
#include "DxCommDialog.h"
#include "MPlaneWindowBase.h"
#include "MContourWindow.h"
#include "MPolarPlotWindow.h"
#include <MMatrixSheet.h>
#include "MDirectPlotImpl.h"
#include "MDcartplot3d.h"
#include "MKPlot2d.h"
#include "MKPlot3d.h"
#include "MCylinderPlot.h"
#include "MSmoothPlane.h"
#include "MSpherePlot.h"
#include "MMainWindow.h"
#include "MMenuBar.h"
#include <MMemDB.h>
#include <MMapWrap.h>
#include <MTypeWrap.h>
#include <MTypeTool.h>
#include "MUnitWindow.h"
#include "MTreeModule.h"
#include "MFrameWindow.h"
#include <HVector.h>
#include "MStream.h"
#include "MAppEvent.h"
#include <HLua_Fun.h>
#include "MAsioComInstance.h"
#include "MSerialize.h"
#include "DxNoCaptionDialog.h"
#include "DxNoCaptionPopWindow.h"
#include "DxAnimationWindow.h"
#include "MFileSystem.h"
#include "MPlanePointWindowBase.h"
#include "MPlanePointWindow.h"
#include "DxTabWidget.h"
#include "DxBox.h"
#include "DxScrollArea.h"
#include "MSystem.h"
#include "MMainWindow.h"
#include "MMenuBar.h"
#include "DxDockWindow.h"
#include "DxDockContainer.h"
#include "DxMiniDockContainer.h"
#include "DxToolBar.h"
#include "DxTabWindow.h"
#include <MAny.h>
#include <MAnyMap.h>
#include <MTypeTool.h>
#include "DxMainWindow.h"
#include "DxMenuBar.h"
#include "DxMenu.h"
#include "DxTimer.h"
#include "DxPlotWindow.h"
#include <MMatrixSheet.h>
#include <DxCalendar.h>
#include <MSystem.h>
#include <MLoggerBox.h>
#include <OleIdl.h>
#include <dbghelp.h> 
#include <MMatrixSheet.h>
#include <DxSimpleDialog.h>
#include <MUserListItem.h>
#include <DxTableWindowEx.h>
#include <MFrequencyWindow.h>
#include <DxDrawWindow.h>
#include <MDxMeshWindow.h>
#include <DxPrintDialog.h>
#include <MPolarPlaneWindow.h>
#include <DxStyleManager.h>
#include <DxItemWindow.h>
#include <DxPicture.h>
#include <DxMemoryMap.h>
#include <DxCodeConvert.h>
#include <DxFont.h>
#include <DxDataStream.h>
#include <DxZMCodeMap.h>
#include <DxCKNet.h>
#include <MBlockText.h>
#include <MConfigParse.h>
#include <DxHandWriteWindow.h>
#include <MWidget.h>
#include <MPushButton.h>
#include <MGroupBox.h>
#include <MListItem.h>
#include <MLineEdit.h>
#include <MEditWidget.h>
#include <MFlatButton.h>
#include <MProgressBar.h>
#include <MComboBox.h>
#include <MTabWidget.h>
#include <MPlotControl.h>
#include <MTableWindow.h>
#include <DxFullScreenWindow.h>
#include <DxXmlWndManager.h>
#include <MIniReader.h>
#include <DxWebBroserWindow.h>
#include <hangul.h>
#include <DxVideoWindow.h>
#include <DxSoundPlayer.h>
#include <MPlaneControl.h>
#include <MDirectPlotControl.h>
#include <MPlotSimpleWindow.h>
#include <cstring>
#include <cstdlib>
#include <MAsioComInstance.h>
#pragma comment(lib,"Dbghelp")

#include <iostream>
#include <fstream>
#include <MString.h>
#include <HMath.h>


#include <visa.h>
#include <visaext.h>
#include <visatype.h>
#include <NetworkAnalyzerEx.h>


using namespace std;



// 矢网连接示例
//int Vna()
//{
//	NetworkAnalyzerEx *mPNA = new NetworkAnalyzerEx(1); //0 = RS ; 1 = keysight ; 2 = 41所
//	if (mPNA->connect_vna("192.168.1.99"))
//	{
//
//		mPNA->power_shutdown(false);
//		cout << mPNA->readOPC();
//		std::string strCMD = "DISP:ENAB ON\n";
//		mPNA->sendCmdToService(strCMD.c_str(), strCMD.size());
//	}
//	return 0;
//}



// async的使用
#include <iostream>     // std::cout
#include <future>       // std::async, std::future, std::launch
#include <chrono>       // std::chrono::milliseconds
#include <thread>       // std::this_thread::sleep_for

void print_ten(char c, int ms) {
	for (int i = 0; i < 10; ++i) {
		std::this_thread::sleep_for(std::chrono::milliseconds(ms));
		std::cout << c;
	}
}

void fun1()
{
	std::cout << "with launch::async:\n";
	std::future<void> foo = std::async(std::launch::async, print_ten, '*', 100);
	std::future<void> bar = std::async(std::launch::async, print_ten, '@', 200);
	// async "get" (wait for foo and bar to be ready):
	foo.get();
	bar.get();
	std::cout << "\n\n";

	std::cout << "with launch::deferred:\n";
	foo = std::async(std::launch::deferred, print_ten, '*', 100);
	bar = std::async(std::launch::deferred, print_ten, '@', 200);
	// deferred "get" (perform the actual calls):
	foo.get();
	bar.get();
	std::cout << '\n';
}



// future::get
#include <iostream>       // std::cout, std::ios
#include <future>         // std::async, std::future
#include <exception>      // std::exception

int get_int() {
	std::cin.exceptions(std::ios::failbit);   // throw on failbit set
	int x;
	std::cin >> x;                             // sets failbit if invalid
	return x;
}

void fun2()
{
	std::future<int> fut = std::async(get_int);

	std::cout << "Please, enter an integer value: ";

	try {
		int x = fut.get();
		std::cout << "You entered: " << x << '\n';
	}
	catch (std::exception&) {
		std::cout << "[exception caught]";
	}
}



// //future::wait
#include <iostream>       // std::cout
#include <future>         // std::async, std::future
#include <chrono>         // std::chrono::milliseconds

// a non-optimized way of checking for prime numbers:
bool is_prime(int x) {
	for (int i = 2; i<x; ++i) if (x%i == 0) return false;
	return true;
}

void fun3()
{
	// call function asynchronously:
	std::future<bool> fut = std::async(is_prime, 194232491);

	std::cout << "checking...\n";
	fut.wait();  // 等待共享状态准备好，否则将阻塞调用线程，直至共享状态准备好，
				 // 一旦准备好，将解除阻塞并返回，不读取数据，也不抛出异常

	std::cout << "\n194232491 ";
	if (fut.get())      // 保证在wait返回后就绪(而不是阻塞)
		std::cout << "is prime.\n";
	else
		std::cout << "is not prime.\n";

}



// future::wait_for
#include <iostream>       // std::cout
#include <future>         // std::async, std::future
#include <chrono>         // std::chrono::milliseconds

// a non-optimized way of checking for prime numbers:
//bool is_prime(int x) {
//	for (int i = 2; i<x; ++i) if (x%i == 0) return false;
//	return true;
//}

void fun4()
{
	// call function asynchronously:
	std::future<bool> fut = std::async(is_prime, 700020007);

	// do something while waiting for function to set future:
	std::cout << "checking, please wait";
	std::chrono::milliseconds span(100);
	while (fut.wait_for(span) == std::future_status::timeout)
		std::cout << '.';

	bool x = fut.get();

	std::cout << "\n700020007 " << (x ? "is" : "is not") << " prime.\n";

}




//// abs complex example
#include <iostream>     // std::cout
#include <complex>      // std::complex, std::abs

void fun5()
{
	std::complex<double> a(4, 3);
	std::cout << std::abs(a) << '\n';

}



// make_shared example
#include <iostream>
#include <memory>

void fun6() {

	std::shared_ptr<int> foo = std::make_shared<int>(10);
	// same as:
	std::shared_ptr<int> foo2(new int(10));

	auto bar = std::make_shared<int>(20);

	auto baz = std::make_shared<std::pair<int, int>>(30, 40);

	std::cout << "*foo: " << *foo << '\n';
	std::cout << "*bar: " << *bar << '\n';
	std::cout << "*baz: " << baz->first << ' ' << baz->second << '\n';

}


// deque::front
#include <iostream>
#include <deque>

void fun7()
{
	std::deque<int> mydeque;

	mydeque.push_front(77);
	mydeque.push_back(20);

	mydeque.front() -= mydeque.back();

	std::cout << "mydeque.front() is now " << mydeque.front() << '\n';

}


// inserting into a deque
#include <iostream>
#include <deque>
#include <vector>

void fun8()
{
	std::deque<int> mydeque;

	// set some initial values:
	for (int i = 1; i<6; i++) mydeque.push_back(i); // 1 2 3 4 5

	std::deque<int>::iterator it = mydeque.begin();
	++it;

	it = mydeque.insert(it, 10);                  // 1 10 2 3 4 5
	// "it" now points to the newly inserted 10

	mydeque.insert(it, 2, 20);                     // 1 20 20 10 2 3 4 5
	// "it" no longer valid!

	it = mydeque.begin() + 2;

	std::vector<int> myvector(2, 30);
	mydeque.insert(it, myvector.begin(), myvector.end());
	// 1 20 30 30 20 10 2 3 4 5

	std::cout << "mydeque contains:";
	for (it = mydeque.begin(); it != mydeque.end(); ++it)
		std::cout << ' ' << *it;
	std::cout << '\n';

}


// istreambuf_iterator
void fun9()
{
	string str;
	ifstream file("temp.txt");
	ofstream ff("1.txt");
	std::streambuf *coutbuf = std::cout.rdbuf();
	str.assign(istreambuf_iterator<char>(file.rdbuf()), istreambuf_iterator<char>());  //读取到input字符串
	cout.rdbuf(ff.rdbuf());  // 设置输出重定向
	cout << str;
	cout.rdbuf(coutbuf);
	MString data = MFileSystem::MGuidString();
	cout << data;
}



// condition_variable::notify_one
#include <iostream>           // std::cout
#include <thread>             // std::thread
#include <mutex>              // std::mutex, std::unique_lock
#include <condition_variable> // std::condition_variable

std::mutex mtx;
std::condition_variable produce, consume;

int cargo = 0;     // shared value by producers and consumers

void consumer() {
	std::unique_lock<std::mutex> lck(mtx);
	while (cargo == 0) consume.wait(lck);
	std::cout << cargo << '\n';
	cargo = 0;
	produce.notify_one();
}

void producer(int id) {
	std::unique_lock<std::mutex> lck(mtx);
	while (cargo != 0) produce.wait(lck);
	cargo = id;
	consume.notify_one();
}

void fun10()
{
	std::thread consumers[10], producers[10];
	// spawn 10 consumers and 10 producers:
	for (int i = 0; i<10; ++i) {
		consumers[i] = std::thread(consumer);
		producers[i] = std::thread(producer, i + 1);
	}

	// join them back:
	for (int i = 0; i<10; ++i) {
		producers[i].join();
		consumers[i].join();
	}
}


// condition_variable
bool bHaveNotify;
std::condition_variable mMainConditon;
bool b_exit{ true };

void mainthread()
{
	std::mutex mtx;
	std::unique_lock<std::mutex> lock(mtx);
	while (b_exit)
	{
		mMainConditon.wait(lock);
		bHaveNotify = true;
		std::cout << "hello" << std::endl;
	}
}


void Notify()
{
	bHaveNotify = false;
	while (!bHaveNotify)
	{
		mMainConditon.notify_all();
	}
}

void fun11()
{
	std::thread aaa = std::thread(mainthread);
	for (int i = 0; i < 3; i++)
	{
		Notify();
		if (i == 2)
		{
			b_exit = false;
		}
	}
	aaa.join();
}



//int main(int argc, char *argv[])
//{
//	fun11();
//	return 0;
//}

