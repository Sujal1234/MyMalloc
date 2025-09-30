#include <stdio.h>
#include "alloc.h"

int main(){
    // Random test
    char *str = my_malloc(8);    
    *str = 'g';
    int *test = my_malloc(4);
    *test = 430;
    
    printf("%d\n", *test);
    printf("%c\n", *str);

    my_free(str);
    my_free(test);
    return 0;
}