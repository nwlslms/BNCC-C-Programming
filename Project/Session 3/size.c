#include <stdio.h>

int main () {
    int nilai[5];

printf("%d byte\n", (int) sizeof(nilai));    // 20 byte (5 x 4 byte)
printf("%d byte\n", (int) sizeof(nilai[0])); // 4 byte
printf("%d elemen\n", (int) (sizeof(nilai) / sizeof(nilai[0]))); // 20 / 4 = 5
    return 0;
}