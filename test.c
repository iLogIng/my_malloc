#include <stdio.h>
#include "my_malloc.h"

int main() {

    int *p1 = my_malloc(sizeof(int) * 10);
    int *p2 = my_malloc(sizeof(int) * 20);

    *p1 = 42;
    *p2 = 100;

    printf("%d %d\n", *p1, *p2);

    my_free(p1);
    my_free(p2);

    return 0;
}