#include <iostream>
using namespace std;

/*
	语法格式：
	class 类名
	{
		类中的成员:分为两大类
		成员函数(成员方法)--》描述类的行为
		成员变量(成员属性)--》描述类的属性
	};
	类名：习惯性首字母大写
	使用类：创建该类的变量，既可以使用该类
	        类名 变量名;
	注意：定义类的时候，如果你不使用任何权限修饰符--》默认都是私有的
	      一般来说成员函数定义成公有的，成员变量一般定义成私有的
*/
//定义一个猫类
class Cat
{
public:
	//成员函数--》描述猫的行为
	void catchMouse() //驼峰命名法：第一个单词都是小写，第二个单词开始首字符大写
	{
		cout<<"(>^ω^<)喵抓老鼠"<<endl;
	}
	void sleep()
	{
		cout<<"猫睡觉"<<endl;
	}
private:
	//成员变量--》描述猫的属性
	int age; //年龄
	float weight; //重量
	char name[20]; //姓名
};
//定义一个矩形类
class oblong
{
public:
	//成员函数--》
	//周长函数
	void perimeter()
	{
		cout<<"矩形周长："<<2*(a+b)<<endl;
	}

	//面积函数
	void area()
	{
		cout<<"矩形面积："<<a*b<<endl;
	}

	void setwandh(int _a,int _b)
	{
		a=_a;
		b=_b;
	}

private:
	//成员变量--》
	int a;
	int b;
	
};
int main()
{
	//使用类
	
	oblong x ; 
	x.setwandh(2,3);
	x.perimeter();
	x.area();
	
}
