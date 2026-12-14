#include <iostream> //C++特有的头文件，输入输出流头文件
using namespace std;

/*
	总结三种常见的引用
	    统一的公式：
		      类型名 &引用名=变量名
	    统一的规律：
		      任何类型的引用，它的使用方法都跟指向的变量的使用方法一模一样
	   第一种：指向普通变量的引用
	   第二种：指向指针的引用
	   第三种：指向数组的引用
*/
void getarea(int a,int b)
{
	cout<<""<<endl;
}
int main() //主函数写法跟C语言一模一样
{
	int i;
	int n1=789;
	//定义一个指针
	int *p=&n1;
	//定义一个引用，指向p(p是个指针，所有我们把这种引用就叫做指向指针的引用)
	//严格按照公式：类型名 &引用名=变量名
	int *&b=p;
	//b如何使用呢？--》p如何使用？
	//p怎么用，b就怎么用
	cout<<"p存放的地址是: "<<p<<endl;
	cout<<"b存放的地址是: "<<b<<endl;
	cout<<"*p存放是: "<<*p<<endl;
	cout<<"*b存放是: "<<*b<<endl;
	
	int buf[5]={12,13,14,15,16};
	//定义一个引用，指向数组buf
	//严格按照公式：类型名 &引用名=变量名
	//int (&b1)[5]=buf; //buf的类型不是int，buf的类型是int[5]
	//有些人为了方便大家理解数组的类型，会typedef给数组类型取别名，然后再来定义引用
	typedef int array[5]; //给int[5]类型取别名，叫做array
	array &b1=buf; //array就代表int[5]类型
	
	//b1如何使用呢？--》buf如何使用？
	//buf怎么用，b1就怎么用
	for(i=0; i<5; i++)
	{
		cout<<"buf[i] is:"<<buf[i]<<endl;
		cout<<"b1[i] is:"<<b1[i]<<endl;

	}
	return 0;
}

