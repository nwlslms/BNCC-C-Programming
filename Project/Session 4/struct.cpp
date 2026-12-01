#include <stdio.h>

typedef struct {
    char nama[50];
    int umur;
    float ipk;
} Mahasiswa;

// struct Mahasiswa {
//     char nama[50];
//     int umur;
//     float ipk;
// }

typedef struct Tree {
    struct Tree *left, *right;
} Tree;

int main () {
    // Buatlah penyimpan mahasiswa
    // char nama[2][21];
    // int umur[2];
    // char NIM[2][10];

    // Mahasiswa nawwal = {"Nawwal", 20, 3.55};
    // printf("Nama: %s", nawwal.nama);
    // nawwal.umur = 21;

    Mahasiswa datas[3];
    datas[0] = {"Nawwal", 20, 3.55};
    datas[1] = {"", 20, 3.75};
    printf("Nama: ");
    scanf(" %s", datas[1].nama);


    Mahasiswa *ptr;
    ptr = &datas[1];
    datas[1].umur = 21;
    ptr->umur = 20;
    (*ptr).umur = 20;
    return 0;
}