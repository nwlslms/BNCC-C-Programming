#include <stdio.h>

int main () {
    int array[5] = {0};
    printf("array[0]: %d\n", array[0]);
    printf("&array[0]: %p\n", &array[0]);
    printf("array: %p\n", array);

    int a = 12;
    int *ptr = &a;
    printf("a: %d\n", a);
    printf("&a: %p\n", &a);
    printf("*ptr: %d\n", *ptr);
    printf("ptr: %p\n", ptr);
    printf("&ptr[0]: %p\n", &ptr[0]);
    printf("ptr[0]: %d\n", ptr[0]);
    return 0;
}