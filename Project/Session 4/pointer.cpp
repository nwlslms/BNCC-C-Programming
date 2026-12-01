#include <stdio.h>

int main () {
    int a = 10;
    int *ptr = &a;
    printf("%d", *ptr);

    int arr[5];
    int *ptra = &arr[0];
    arr + 1; //arr[0] + 1
             //menggeser bit sejumlah sizeof(tipeData);
    int *ptr2  = nullptr;
    return 0;
}