#include <iostream> //C++特有的头文件，输入输出流头文件
using namespace std;

/*
	常引用的三个作用
	作用1：防止引用修改指向的变量值
    作用2：实参传递的时候既能传递左值，也能传递右值
	作用3：如果是常量，定义引用，必须使用常引用
*/


int main() //主函数写法跟C语言一模一样
{
	int n=10;
	//int &b=n;
	//b可以修改n的值
	//b=45;
	
	//定义常引用，此时该引用只能访问变量，不可以修改变量
	//const int &b=n;
	//b不可以修改n的值，下面代码是错误的
	//b=45;
	//b可以访问n的值
	//cout<<b<<endl;
	
	const int n1=236; //整型常量
	//错误的，由于n1是const修饰，因此引用指向它，也必须用const修饰
	//int &b=n1;
	//正确的
	const int &b=n1;

	return 0;
}

