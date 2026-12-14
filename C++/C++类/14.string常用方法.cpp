#include <iostream>
#include <string.h>
using namespace std;

/*
	string常用方法
	我想不出什么理由，你不使用string
*/
int main()
{
	//定义string的对象
	string str1="hello";
	string str2="gec";
	string str3="el";
	string str4="abchello123";
	string str5="tyhello456";
	
	//追加字符串
	//str1.append(str2);
	//str1.append(str2,1,2); //把str2从下标1开始，连续2个字节追加
	//str1.append(10,'@');  //追加10个@
	//cout<<"str1 is:"<<str1<<endl;
	
	//赋值--》会覆盖掉原来的内容(无论新的字符串是长还是短)
	//str1.assign("gec");
	//cout<<"str1 is: "<<str1<<endl;
	
	//获取下标
	//cout<<str1.at(3)<<endl;
	
	//获取末尾字符  
	//cout<<"末尾字符 "<<str1.back()<<endl;
	
	//把string转换成C语言风格的字符串,为了兼容使用C语言的某些方法
	//strcmp(str1,str2); //编译保存，类型不一致
	//const char *p1=str1.c_str();
	//const char *p2=str2.c_str();
	//const char *p1=str1.data();
	//const char *p2=str2.data();
	//cout<<p1<<endl;
	//cout<<p2<<endl;
	//strcmp(p1,p2); //编译成功，类型是正确的
	
	//清空字符串
	//str1.clear();
	//cout<<"str1 is: "<<str1<<endl;
	
	//比较字符串
	//int ret=str1.compare("hello");
	//int ret=str1.compare(1,2,str3); //把str1从下标1开始，连续2个字符，跟str3比较
	//int ret=str4.compare(3,5,str5,2,5); //把str4从下标3开始，连续5个字符，跟str5下标2开始连续5个字符比较
	//if(ret==0)
		//cout<<"两个字符串一样"<<endl;
	//else
		//cout<<"两个字符串不相同"<<endl;
	
	//拷贝字符串
	//char buf[10]={0};
	//str1.copy(buf,2);  //把str1从下标0开始，连续2个字符拷贝到buf中
	//str1.copy(buf,2,3);  //把str1从下标3开始，连续2个字符拷贝到buf中
	//cout<<"buf is: "<<buf<<endl;
	
	//判断字符串是否为空
	//if(str1.empty())
		//cout<<"str1是个空字符串"<<endl;
	
	//擦除字符串
	str4.erase(3,5); //str4下标3开始删除5个字符
	cout<<"str4 is: "<<str4<<endl;
	
	find();
	
	front()
	
	insert();
	
	length();
	
	pop_back();
	
	push_back();
	
	replace(); //替换
	
	size();
	
	substr(); //截取子串
	
	swap(); //交换两个字符串的值
	
	return 0;
}
