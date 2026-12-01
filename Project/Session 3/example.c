#include <stdio.h>

int main() {
    int nilai = 85;
    // int *ptr = &nilai;
    int *ptr;
    ptr = &nilai;
    // Variable pointer hanya menyimpan nilai

    printf("Nilai       : %d\n", nilai);
    printf("Alamat nilai: %p\n", &nilai);
    printf("Isi pointer : %p\n", ptr);
    printf("Alamat ptr: %p\n", &ptr);
    printf("Dereference : %d\n", *ptr);
    *ptr = 100; // mengubah nilai lewat pointer
    printf("Nilai baru  : %d\n", nilai); // 100
    ptr + 1;
    // 0x108 -> 0x112
    return 0;
}