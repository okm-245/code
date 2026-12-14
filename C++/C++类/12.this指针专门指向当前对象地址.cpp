include <iostream>
using namespace std;

/*
	this指针专门指向当前对象的地址
*/

class Cat
{
public:
	void setAge(int _age)
	{
		/*
			this指针的底层原理：
			c1.setAge(7);
			Cat *this=&c1; //当前对象的地址
		*/
		cout<<"setAge成员函数this指针专门存放当前对象的地址: "<<this<<endl;
		age=_age;
	}
	void show()
	{
		cout<<"show这个成员函数this指针专门存放当前对象的地址: "<<this<<endl;
	}
private:
	int age;
};

int main()
{
	//创建5只猫对象
	Cat c1,c2,c3,c4,c5; //int a1,a2;  int a1; int a2;
	
	//先把五个对象的地址打印一下
	cout<<"c1的地址: "<<&c1<<endl;
	cout<<"c2的地址: "<<&c2<<endl;
	cout<<"c3的地址: "<<&c3<<endl;
	cout<<"c4的地址: "<<&c4<<endl;
	cout<<"c5的地址: "<<&c5<<endl;
	
	cout<<"=====================成员函数调用====================="<<endl;
	//设置年龄
	c1.setAge(7);
	c2.setAge(5);
	c3.setAge(7);
	c4.setAge(5);
	c5.setAge(5);
	
	//调用成员函数
	cout<<"=====================成员函数调用====================="<<endl;
	c1.show();
	c2.show();
	c3.show();
	c4.show();
	c5.show();
	return 0;
}
