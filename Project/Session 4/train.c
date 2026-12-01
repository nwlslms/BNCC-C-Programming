#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nama[21];
    char NIM[10];
    float nilai;
} Mahasiswa;

int main () {
    printf("Jumlah mahasiswa (max 5): ");
    int jum; scanf("%d", &jum);
    
    Mahasiswa *arr = (Mahasiswa*)malloc(sizeof(Mahasiswa) * jum);
    
    for(int i = 0; i < jum ;i++ ) {
        printf("\nMahasiswa ke-%d\n", i+1);
        printf("Nama\t: "); scanf(" %[^\n]", arr[i].nama);
        printf("NIM\t: "); scanf(" %s", arr[i].NIM);
        printf("Nilai\t: "); scanf("%f", &arr[i].nilai);
    }
    printf("Nama\t\t\tNIM\t\t\tNilai\n");
    printf("------------------------------------------\n");
    for(int i = 0; i < jum; i++) {
        printf("%s\t\t\t%s\t\t%.2f\n", arr[i].nama, arr[i].NIM, arr[i].nilai);
    }
    return 0;
}