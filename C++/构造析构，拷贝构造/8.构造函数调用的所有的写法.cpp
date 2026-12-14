#include <iostream>
using namespace std;

/*
	构造函数调用所有的写法
*/

//定义猫类
class Cat
{
public:
	//新的做法：定义构造函数来对猫的成员变量进行初始化
	Cat(string _name,int _age)
	{
		cout<<"猫的构造函数(string,int)被调用"<<endl;
		name=_name;
		age=_age;
	}
	Cat()
	{
		cout<<"猫类的无参构造被调用"<<endl;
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
	//使用栈空间
	//Cat c1; //无参构造
	//Cat c2(); //不会调用任何构造函数
	
	//C++搞双标
	//Cat *c1=new Cat;   //调用无参构造
	//Cat *c2=new Cat(); //调用无参构造
	
	//主动释放
	//delete c1;
	//delete c2;
	
	//Cat c1("旺财",5);  //调用两个参数的构造函数
	//Cat *c1=new Cat("旺财",5);  //调用两个参数的构造函数
	//Cat c2=Cat("小黄",6);  //调用两个参数的构造函数
	//Cat c2=new Cat("小黄",6);  //调用两个参数的构造函数
	
	//Cat c1; //调用无参构造
	//c1=Cat("小花",4); //右边调用两个参数的构造，构造一个临时对象赋值给c1
	
	Cat c1={"啊黄",3}; //C++11新增的语法特性
	Cat c2{"小黄",4};
	
	
	
	return 0;
}
