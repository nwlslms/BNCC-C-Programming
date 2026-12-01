#include <stdio.h>

void menu();
void starts();
void printArray(int *arr, int n);
int main () {
    menu();
    int arr[21];
    printArray(arr, sizeof(arr) / sizeof(arr[0]));
    printf("PROGRAM SELESAI!\n");
    return 0;
}

void menu() {
    while(1) {
        int inp;
        printf("1. Start\n2. Exit\n>> ");
        scanf("%d", &inp);

        if (inp == 1) {
            starts();
        } else {
            return;
        }
    }
}

void starts() {

}