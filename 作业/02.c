#include <stdio.h> 
#include <string.h>

char * my_Strtok(char * p1 , char const * p2  )
{
    static char * pos = NULL ; // 被static修饰的指针pos　被存放与　数据段中，　他的初始化只会被执行一次


    if ( p1 != NULL )
    {

        pos = p1 ;
    }

    char * p3 = pos ;
    
    while (*pos != '\0' )
    {
        
        for (int i = 0; i < strlen(p2); i++)
        {
            if (*pos == p2[i]) // 让　pos　与分隔符进行逐一比较
            {
                *pos = '\0';
                pos ++ ;   // 指向下一个未分隔的入口

                return p3 ; //　返回已经分隔好的字符串的入口地址
            }    
        }

        if (*(pos+1) == '\0')
        {   
            pos ++ ;
            return p3;
        }
        
        pos ++ ;
    }
    
    return NULL   ;
}


int main(int argc, char const *argv[])
{
    
    char msg [] = {"Hello-Even Jayc - asdf asdf-asdf"}; //需要分割的字符串

    char * dlime = "- ";

    char * ret_p = my_Strtok(msg , dlime );

    printf("ret_p:%s\n" , ret_p);


    while ( ret_p = my_Strtok( NULL  , dlime) )
    {
        printf("%s\n" , ret_p );
    }


    return 0;
}