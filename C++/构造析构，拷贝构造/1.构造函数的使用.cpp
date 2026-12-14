#include <iostream>
using namespace std;

/*
	构造函数的使用
	语法规则：
	    类名(形参)
		{
			具体代码
		}
	特点：
	    第一：构造函数没有返回值类型
		第二：构造函数名字必须跟类的名字一模一样，区分大小写
*/

//定义猫类
class Cat
{
public:
	//之前的做法定义setxxx方法
	// void setAttr(string _name,int _age)
	// {
		// name=_name;
		// age=_age;
	// }
	
	//新的做法：定义构造函数来对猫的成员变量进行初始化
	Cat(string _name,int _age)
	{
		cout<<"猫的构造函数(string,int)被调用"<<endl;
		name=_name;
		age=_age;
	}
	void show()
	{
		cout<<"猫的名字,年龄是: "<<name<<"  "<<age<<endl;
	}
	
private:
	string name;
	int age;
};
int main()
{
	//创建猫的对象
	//以前的写法--》以前没有学构造函数，不需要传递参数
	//Cat c1;
	
	//现在的写法--》现在彭老师写的构造函数，要求传递两个参数
	Cat c1("旺财",5);
	c1.show();
	return 0;
}
