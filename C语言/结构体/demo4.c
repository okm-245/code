#include <stdio.h>
#include <stddef.h>


   struct animals
{
    char dog;          // m = 1          
    unsigned long cat; // m = 8
    short pig;         // m = 2
    char fox;          // m = 1
    long a;
    float b;
} ; 


int main() {
    printf("Offset of 'dog': %lu\n", offsetof(struct animals, dog));
    printf("Offset of 'cat': %lu\n", offsetof(struct animals, cat));
    printf("Offset of 'pig': %lu\n", offsetof(struct animals, pig));
    printf("Offset of 'fox': %lu\n", offsetof(struct animals, fox));
     printf("Offset of 'a': %lu\n", offsetof(struct animals, a));
      printf("Offset of 'b': %lu\n", offsetof(struct animals, b));
    printf("sizeof(struct animals )=%ld\n",sizeof(struct animals ));     

    return 0;
}