# C Programming - C: Session 3

> Review
- [x] Program Control
    - If, else if, else
    - Switch case
    - Ternary `syarat ? True : False`
    - Nested if
- [x] Program Loop
    - For, while, do-while
    - Break & continue
    - Nested loop
- [x] Mini Program
    - Program Penilaian Mahasiswa
    - Program Mesin ATM Sederhana

> Main Course (Theory - 30 Minutes)
- [x] Memory & Address
    > Setiap variabel yang kita buat disimpan di memori pada alamat tertentu.
    - Memori komputer bisa dibayangkan seperti deretan rumah.
    - Setiap rumah punya **alamat** dan **isi**.
    - Variabel = nama rumah, nilai = isi rumah, alamat = lokasi rumah.
    - Satu alamat memori mewakili **1 byte**.
    - Alamat biasanya ditulis dalam bilangan **hexadecimal** (contoh: `0x7ffd5e3a`).

        ```txt
        Alamat      Isi         Variabel
        0x100       85          nilai
        0x104       'A'         grade
        0x108       3.14        phi
        ```

- [x] Pointer
    > Variabel yang menyimpan **alamat memori** dari variabel lain.
    - Pointer tidak menyimpan nilai secara langsung, tapi menunjuk ke lokasi nilainya.
    - Deklarasi menggunakan tanda `*`.

        ```c
        int nilai = 85;
        int *ptr = &nilai; // ptr menyimpan alamat dari nilai
        ```

    - Operator penting

        |Operator|Nama|Fungsi|
        |:-:|:-:|:-:|
        |`&`|Address-of|Mengambil alamat memori suatu variabel|
        |`*`|Dereference|Mengakses nilai yang ditunjuk pointer|

    - Contoh cara kerja

        ```c
        #include <stdio.h>

        int main() {
            int nilai = 85;
            int *ptr = &nilai;

            printf("Nilai       : %d\n", nilai);
            printf("Alamat nilai: %p\n", (void*) &nilai);
            printf("Isi pointer : %p\n", (void*) ptr);
            printf("Dereference : %d\n", *ptr);

            *ptr = 100; // mengubah nilai lewat pointer
            printf("Nilai baru  : %d\n", nilai); // 100

            return 0;
        }
        ```

        ```txt
        Output:
        Nilai       : 85
        Alamat nilai: 0x7ffd5e3a
        Isi pointer : 0x7ffd5e3a
        Dereference : 85
        Nilai baru  : 100
        ```

    - Ukuran pointer

        ```c
        printf("%d byte\n", (int) sizeof(int*));   // 8 byte di 64-bit, 4 byte di 32-bit
        printf("%d byte\n", (int) sizeof(char*));  // sama, pointer selalu menyimpan alamat
        ```

        > Ukuran pointer tergantung arsitektur komputer, **bukan** tipe data yang ditunjuk.

    - Pointer arithmetic
        > Pointer bisa ditambah/dikurang, tapi yang bergeser adalah **alamat**, bukan nilainya.

        ```c
        int arr[3] = {10, 20, 30};
        int *p = arr;

        printf("%d\n", *p);       // 10
        printf("%d\n", *(p + 1)); // 20
        printf("%d\n", *(p + 2)); // 30

        p++;            // p sekarang menunjuk ke arr[1]
        printf("%d\n", *p);       // 20
        ```

        > `p + 1` bukan berarti alamat bertambah 1 byte, tapi bertambah `sizeof(int)` = 4 byte.

    - Null pointer
        > Pointer yang tidak menunjuk ke alamat mana pun.
        - Gunakan `NULL` agar pointer tidak berisi alamat sembarang.

        ```c
        int *ptr = NULL;

        if (ptr != NULL) {
            printf("%d\n", *ptr);
        }
        ```

    - Wild pointer
        > Pointer yang belum diinisialisasi. Isinya alamat acak dan berbahaya jika di-dereference.

        ```c
        int *ptr;       // wild pointer, jangan langsung dipakai
        *ptr = 10;      // BAHAYA: undefined behavior / bisa crash
        ```

    - Pointer ke pointer (opsional)

        ```c
        int nilai = 85;
        int *ptr = &nilai;
        int **ptr2 = &ptr; // menyimpan alamat dari ptr

        printf("%d\n", **ptr2); // 85
        ```

- [x] Array
    > Kumpulan data dengan **tipe yang sama** yang disimpan **berurutan** di memori.
    - Array punya ukuran tetap saat dideklarasikan.
    - Setiap elemen punya **index**, dimulai dari **0**.
    - Elemen terakhir ada di index `ukuran - 1`.
    - `n` elemen, `0 - n-1`.
    - Deklarasi

        ```c
        tipeData namaArray[ukuran];

        int nilai[5];        // 5 int
        char nama[50];       // 50 char
        float rataRata[10];  // 10 float
        ```

    - Inisialisasi

        ```c
        int a[5] = {10, 20, 30, 40, 50};
        int b[5] = {0};          // semua elemen = 0
        int c[] = {1, 2, 3};     // ukuran otomatis = 3
        ```

    - Mengakses elemen

        ```c
        int nilai[5] = {10, 20, 30, 40, 50};

        printf("%d\n", nilai[0]); // 10
        printf("%d\n", nilai[4]); // 50

        nilai[2] = 99; // mengubah elemen index 2
        ```

    - Array satu dimensi
        > Array yang hanya punya satu index (satu baris).

        ```c
        #include <stdio.h>

        int main() {
            int nilai[5] = {70, 85, 90, 60, 75};

            for (int i = 0; i < 5; i++) {
                printf("nilai[%d] = %d\n", i, nilai[i]);
            }

            return 0;
        }
        ```

        ```txt
        Output:
        nilai[0] = 70
        nilai[1] = 85
        nilai[2] = 90
        nilai[3] = 60
        nilai[4] = 75
        ```

    - Ukuran array

        ```c
        int nilai[5];

        printf("%d byte\n", (int) sizeof(nilai));    // 20 byte (5 x 4 byte)
        printf("%d byte\n", (int) sizeof(nilai[0])); // 4 byte
        printf("%d elemen\n", (int) (sizeof(nilai) / sizeof(nilai[0]))); // 5
        ```

        > Trik `sizeof` hanya bekerja di scope array dideklarasikan. Jika array sudah menjadi parameter function, ia berubah menjadi pointer.

    - Array multidimensi
        > Array yang punya lebih dari satu index.

        ```c
        // 2 dimensi (baris x kolom)
        int matrix[2][3] = {
            {1, 2, 3},
            {4, 5, 6}
        };
        /*
        1 2 3
        4 5 6
        */
        printf("%d\n", matrix[0][0]); // 1
        printf("%d\n", matrix[1][2]); // 6
        ```

        > Array 2 dimensi disimpan **row-major**: baris pertama dulu, lanjut baris berikutnya.

        ```txt
        Memory:
        0x100: 1   <- matrix[0][0]
        0x104: 2   <- matrix[0][1]
        0x108: 3   <- matrix[0][2]
        0x10C: 4   <- matrix[1][0]
        0x110: 5   <- matrix[1][1]
        0x114: 6   <- matrix[1][2]
        ```

        ```c
        // 3 dimensi
        int kubus[2][2][2] = {
            {{1, 2}, {3, 4}},
            {{5, 6}, {7, 8}}
        };

        printf("%d\n", kubus[1][0][1]); // 6
        ```

        - Nested loop untuk array 2 dimensi

            ```c
            for (int i = 0; i < 2; i++) {
                for (int j = 0; j < 3; j++) {
                    printf("%d ", matrix[i][j]);
                }
                printf("\n");
            }
            ```

    - Batas array
        > C **tidak** mengecek batas array. Mengakses index di luar ukuran adalah undefined behavior.

        ```c
        int nilai[5];

        nilai[5] = 100;  // SALAH, index hanya 0-4
        nilai[-1] = 10;  // SALAH
        ```

- [x] Pointer & Array
    > Nama array dapat dipakai sebagai **pointer ke elemen pertama** array (array decay).
    - Jadi `arr` setara dengan `&arr[0]`.

        ```c
        int arr[5] = {10, 20, 30, 40, 50};

        printf("%p\n",  arr);     // alamat arr[0]
        printf("%p\n", &arr[0]); // sama
        ```

    - Hubungan index dan pointer

        |Akses index|Akses pointer|
        |:-:|:-:|
        |`arr[0]`|`*(arr + 0)`|
        |`arr[1]`|`*(arr + 1)`|
        |`arr[i]`|`*(arr + i)`|
        |`&arr[i]`|`arr + i`|

        ```c
        int arr[5] = {10, 20, 30, 40, 50};

        printf("%d\n", arr[2]);       // 30
        printf("%d\n", *(arr + 2));   // 30

        printf("%p\n", (void*) &arr[2]); // alamat arr[2]
        printf("%p\n", (void*) (arr + 2)); // sama
        ```

    - Traversal dengan pointer

        ```c
        int arr[5] = {10, 20, 30, 40, 50};
        int *p;

        for (p = arr; p < arr + 5; p++) {
            printf("%d ", *p);
        }
        ```

    - Mengubah array lewat pointer

        ```c
        int arr[3] = {1, 2, 3};
        int *p = arr;

        *p = 10;       // arr[0] = 10
        *(p + 1) = 20; // arr[1] = 20
        ```

    - Array 2 dimensi dengan pointer

        ```c
        int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};

        printf("%d\n", matrix[1][2]);           // 6
        printf("%d\n", *(*(matrix + 1) + 2));   // 6
        ```

    - Pointer sebagai parameter function

        ```c
        #include <stdio.h>

        void printArray(int *arr, int n) {
            for (int i = 0; i < n; i++) {
                printf("%d ", *(arr + i));
            }
            printf("\n");
        }

        int main() {
            int nilai[5] = {10, 20, 30, 40, 50};
            printArray(nilai, 5); // array otomatis menjadi pointer
            return 0;
        }
        ```

> Practice (70 Minutes)
- [x] Program 1: Array untuk Menyimpan Data
    > Buat program yang meminta 5 nilai, lalu menampilkan data, total, rata-rata, nilai tertinggi, dan terendah.

    ```c
    #include <stdio.h>

    int main() {
        int nilai[5];
        int total = 0;

        for (int i = 0; i < 5; i++) {
            printf("Masukkan nilai ke-%d: ", i + 1);
            scanf("%d", &nilai[i]);
        }

        printf("\nData nilai: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", nilai[i]);
        }
        printf("\n");

        int max = nilai[0];
        int min = nilai[0];

        for (int i = 0; i < 5; i++) {
            total += nilai[i];

            if (nilai[i] > max) {
                max = nilai[i];
            }
            if (nilai[i] < min) {
                min = nilai[i];
            }
        }

        printf("Total     : %d\n", total);
        printf("Rata-rata : %.2f\n", (float) total / 5);
        printf("Tertinggi : %d\n", max);
        printf("Terendah  : %d\n", min);

        return 0;
    }
    ```

    ```txt
    Masukkan nilai ke-1: 80
    Masukkan nilai ke-2: 90
    Masukkan nilai ke-3: 70
    Masukkan nilai ke-4: 100
    Masukkan nilai ke-5: 60

    Data nilai: 80 90 70 100 60
    Total     : 400
    Rata-rata : 80.00
    Tertinggi : 100
    Terendah  : 60
    ```

- [x] Program 2: Pointer untuk Mengakses Elemen Array
    > Gunakan pointer untuk menampilkan, menjumlahkan, dan membalik isi array.

    ```c
    #include <stdio.h>

    int main() {
        int arr[5] = {10, 20, 30, 40, 50};
        int *p;
        int total = 0;

        printf("Akses index  : ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");

        printf("Akses pointer: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", *(arr + i));
        }
        printf("\n");

        // jumlah dengan pointer
        for (p = arr; p < arr + 5; p++) {
            total += *p;
        }
        printf("Total        : %d\n", total);

        // balik array dengan dua pointer
        int *kiri = arr;
        int *kanan = arr + 4;

        while (kiri < kanan) {
            int temp = *kiri;
            *kiri = *kanan;
            *kanan = temp;

            kiri++;
            kanan--;
        }

        printf("Setelah dibalik: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", *(arr + i));
        }
        printf("\n");

        return 0;
    }
    ```

    ```txt
    Akses index  : 10 20 30 40 50
    Akses pointer: 10 20 30 40 50
    Total        : 150
    Setelah dibalik: 50 40 30 20 10
    ```

- [x] Program 3: Array 2 Dimensi
    > Buat program untuk menyimpan matrix 2x3, menampilkannya, lalu membuat transpose-nya.

    ```c
    #include <stdio.h>

    int main() {
        int matrix[2][3];
        int transpose[3][2];

        printf("Masukkan 6 angka untuk matrix 2x3:\n");
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                scanf("%d", &matrix[i][j]);
            }
        }

        printf("\nMatrix:\n");
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                printf("%d ", matrix[i][j]);
            }
            printf("\n");
        }

        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                transpose[j][i] = matrix[i][j];
            }
        }

        printf("\nTranspose:\n");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 2; j++) {
                printf("%d ", transpose[i][j]);
            }
            printf("\n");
        }

        return 0;
    }
    ```

    ```txt
    Masukkan 6 angka untuk matrix 2x3:
    1 2 3 4 5 6

    Matrix:
    1 2 3
    4 5 6

    Transpose:
    1 4
    2 5
    3 6
    ```

- [x] Mini Program: Data Mahasiswa
    > Gabungkan array, pointer, dan menu. Simpan nama serta nilai mahasiswa, lalu tampilkan dan cari nilai tertinggi.

    ```c
    #include <stdio.h>

    #define MAX 10

    int main() {
        char nama[MAX][50];
        int nilai[MAX];
        int jumlah = 0;
        int pilihan;

        do {
            printf("\n===== MENU =====\n");
            printf("1. Input Data\n");
            printf("2. Tampilkan Data\n");
            printf("3. Nilai Tertinggi\n");
            printf("4. Keluar\n");
            printf("Pilih: ");
            scanf("%d", &pilihan);

            switch (pilihan) {
                case 1:
                    if (jumlah >= MAX) {
                        printf("Data penuh!\n");
                        break;
                    }

                    printf("Nama  : ");
                    scanf(" %49[^\n]", nama[jumlah]);
                    printf("Nilai : ");
                    scanf("%d", &nilai[jumlah]);

                    jumlah++;
                    break;

                case 2:
                    if (jumlah == 0) {
                        printf("Belum ada data.\n");
                        break;
                    }

                    printf("\n%-20s %s\n", "Nama", "Nilai");
                    for (int i = 0; i < jumlah; i++) {
                        printf("%-20s %d\n", *(nama + i), *(nilai + i));
                    }
                    break;

                case 3: {
                    int *tertinggi;
                    int index;

                    if (jumlah == 0) {
                        printf("Belum ada data.\n");
                        break;
                    }

                    tertinggi = nilai;
                    for (int i = 1; i < jumlah; i++) {
                        if (*(nilai + i) > *tertinggi) {
                            tertinggi = nilai + i;
                        }
                    }

                    index = tertinggi - nilai;
                    printf("Tertinggi: %s dengan nilai %d\n", nama[index], *tertinggi);
                    break;
                }

                case 4:
                    printf("Program selesai.\n");
                    break;

                default:
                    printf("Pilihan tidak valid!\n");
                    break;
            }
        } while (pilihan != 4);

        return 0;
    }
    ```

    ```txt
    ===== MENU =====
    1. Input Data
    2. Tampilkan Data
    3. Nilai Tertinggi
    4. Keluar
    Pilih: 1
    Nama  : Nawwal
    Nilai : 90

    ===== MENU =====
    1. Input Data
    2. Tampilkan Data
    3. Nilai Tertinggi
    4. Keluar
    Pilih: 2

    Nama                 Nilai
    Nawwal               90
    ```

- [x] Latihan Tambahan
    - Hitung berapa kali suatu angka muncul di dalam array.
    - Cari nilai rata-rata setiap baris pada matrix 2 dimensi.
    - Buat function `void balikArray(int *arr, int n)` untuk membalik array.
    - Hitung jumlah elemen array dengan pointer, tanpa index.
    - Buat program yang menyimpan 5 nama, lalu urutkan secara alfabet.

> Common Mistakes
- [x] Pointer & Array
    - Lupa `&` saat `scanf`

        ```c
        scanf("%d", nilai[0]);   // SALAH
        scanf("%d", &nilai[0]);  // BENAR
        ```

    - Mengakses index di luar batas array
    - Menggunakan pointer yang belum diinisialisasi
    - Mengira `arr` bisa di-assign ulang

        ```c
        int arr[5];
        arr = nilai; // SALAH, nama array bukan variabel biasa
        ```

    - Mengira `sizeof(arr)` di dalam function menghasilkan ukuran array

        ```c
        void test(int arr[]) {
            printf("%d\n", sizeof(arr)); // ukuran pointer, bukan array
        }
        ```

> Next Session
Function, Struct, dan Program Modular
