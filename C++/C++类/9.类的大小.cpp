include <iostream>
using namespace std;

/*
	类的大小：跟成员属性有关，跟成员函数无关
	          也要满足字节对齐(跟结构体一样)
			     第一步：找到类型最大的成员  >=8字节 结构体按照9字节对齐
				                              <8字节，结构体按照最大类型对齐
				 第二步：画个图把结构体成员一个个排列(对齐)
*/
//定义一个猫类
class Cat
{
public:
	//成员函数--》描述猫的行为
	void catchMouse();
	void sleep();
private:
	//成员变量--》描述猫的属性
	int age; //年龄     4
	float weight; //重量 4
	char name[21]; //姓名 21
};

//类名::表示告诉编译器，这个catchMouse属于Cat类的成员函数
void Cat::catchMouse() 
{
	int buf[100];
	cout<<"(>^ω^<)喵抓老鼠"<<endl;
}

void Cat::sleep()
{
	cout<<"猫睡觉"<<endl;
}

int main()
{
	cout<<"猫大小: "<<sizeof(Cat)<<endl;
	return 0;
}
