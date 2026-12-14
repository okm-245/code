#include <iostream> //C++特有的头文件，输入输出流头文件
using namespace std;

/*
	C++为啥发明引用?
	C++的引用有什么用？
	    C++中引用是变量的别名，如果把引用作为函数的形参，传递实参的时候，实参跟形参是同一个变量
		cpu在执行代码可以节约拷贝数据的系统消耗(尤其是数据量比较大的时候)，从而提高程序的运行效率
*/
struct Systemmsg //保存操作系统运行状态信息
{
	//有几千个成员变量：意思一下，这个结构体很大
	int state;
	char arg[1000];
	double num;
};

int fun(struct Systemmsg msg1) //传值：实参把自己的值拷贝一份给形参，实参和形参相互独立
{
	cout<<"传值，形参msg1的地址："<<&msg1<<endl;
	return 0;
}

int otherfun(struct Systemmsg &msg1) //传引用:引用作为形参就是传引用
{
	cout<<"传引用，形参msg1的地址："<<&msg1<<endl;
	return 0;
}

int main() //主函数写法跟C语言一模一样
{
	struct Systemmsg mymsg1={1,"gec",23.5};
	cout<<"mymsg1的地址是: "<<&mymsg1<<endl;
	fun(mymsg1);
	otherfun(mymsg1);
	return 0;
}

