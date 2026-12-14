#include <iostream>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;

/*
	拷贝构造函数的使用
	语法规则
	    类名(const 类名 &other)
		{
			//具体代码
		}
		Cat(const Cat &other)
		{
			//具体代码
		}
	特点：
	    1.拷贝构造函数只有一种写法，没有重载
		2.拷贝构造函数只能是初始化赋值的时候才调用
		
*/

//定义猫类
class Cat
{
public:
	Cat()
	{
		cout<<"猫类无参构造"<<endl;
	}
	Cat(string _name,int _age)
	{
		cout<<"猫类string,int类型的构造函数"<<endl;
		name=_name;
		age=_age;
	}
	//自定义拷贝构造函数
	Cat(const Cat &other)
	{
		cout<<"拷贝构造函数被调用了"<<endl;
	}
	void show()
	{
		cout<<"猫的名字："<<name<<"  年龄: "<<age<<endl;
	}
	
private:
	string name;
	int age;
};
int main()
{
	//创建猫对象
	Cat c1("旺财",5);  //调用带参数的构造函数
	//c1初始化赋值给c2
	//Cat c2=c1;  //调用拷贝构造函数
	
	//通过对比：强化理解
	Cat c2;  //调用无参构造
	//常规赋值
	c2=c1;  //普通的赋值运算，跟构造，拷贝构造都无关
	c1.show();
	c2.show();
	return 0; 
}
