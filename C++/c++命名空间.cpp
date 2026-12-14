#include <iostream>
using namespace std;

namespace OOO
{
    int add(int a,int b)
    {
       
        cout<<"两数相加："<<a+b<<endl;
        return 0;
    }
}

int main()
{
   cout<<"sum:"<<OOO::add(1,2)<<endl;
    return 0;
}
