#include <stdio.h>
#include <unistd.h>
#include<string.h>



int main(int argc, char **argv)
{   

    FILE*fp=fopen("test.txt","w+");


fputs ("hello",fp);
    sleep(3);


    return 0;
}