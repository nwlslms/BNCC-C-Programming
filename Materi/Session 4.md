# C Programming - C: Session 4

> Review
- [x] Pointer
    - Menyimpan alamat memori variabel lain
    - Operator `&` (address-of) dan `*` (dereference)
    - Pointer arithmetic, null pointer, dan wild pointer
- [x] Array
    - Array satu dimensi dan multidimensi
    - Index dimulai dari 0
    - Array 2 dimensi disimpan secara row-major
- [x] Pointer & Array
    - `arr[i]` setara dengan `*(arr + i)`
    - Traversal dan perubahan array lewat pointer
    - Array sebagai parameter function
- [x] Mini Program
    - Data Mahasiswa dengan array dan pointer

> Main Course (Theory - 30 Minutes)
- [x] Struct
    > Kumpulan variabel dengan tipe berbeda yang dibungkus dalam satu nama.
    - Array: banyak data dengan tipe **sama**.
    - Struct: banyak data dengan tipe **berbeda** dalam satu kesatuan.
    - Analogi: struct seperti formulir yang punya beberapa kolom (nama, umur, ipk).

    - Deklarasi struct

        ```c
        struct Mahasiswa {
            char nama[50];
            int umur;
            float ipk;
        };
        ```

    - Membuat variabel struct

        ```c
        struct Mahasiswa mhs;
        ```

    - Inisialisasi

        ```c
        struct Mahasiswa mhs = {"Nawwal", 20, 3.75};
        ```

    - Mengakses member dengan `.`

        ```c
        printf("%s\n", mhs.nama);
        printf("%d\n", mhs.umur);
        printf("%.2f\n", mhs.ipk);

        mhs.umur = 21; // mengubah isi member
        ```

    - `typedef` agar tidak perlu menulis `struct` terus

        ```c
        typedef struct {
            char nama[50];
            int umur;
            float ipk;
        } Mahasiswa;

        Mahasiswa mhs = {"Nawwal", 20, 3.75};
        ```

    - Array of struct

        ```c
        Mahasiswa kelas[3] = {
            {"Nawwal", 20, 3.75},
            {"Salim", 19, 3.50},
            {"Budi", 21, 3.20}
        };

        printf("%s\n", kelas[1].nama); // Salim
        ```

    - Pointer ke struct

        ```c
        Mahasiswa mhs = {"Nawwal", 20, 3.75};
        Mahasiswa *ptr = &mhs;

        printf("%s\n", ptr->nama); // sama dengan (*ptr).nama
        printf("%d\n", ptr->umur); // sama dengan (*ptr).umur
        ```

        > `ptr->member` adalah cara singkat untuk menulis `(*ptr).member`.

    - Struct di memori
        > Member disimpan berurutan sesuai deklarasi, tetapi compiler bisa menambahkan **padding** agar alignment-nya benar.

        ```c
        struct Mahasiswa {
            char nama[20]; // offset 0,  20 byte
            int umur;      // offset 20, 4 byte
            float ipk;     // offset 24, 4 byte
        };
        ```

        |Member|Offset|Ukuran|
        |:-:|:-:|:-:|
        |`nama`|0|20 byte|
        |`umur`|20|4 byte|
        |`ipk`|24|4 byte|
        |Total| |28 byte|

    - Padding & alignment

        ```c
        struct Contoh {
            char a;  // offset 0
            int b;   // offset 4 (3 byte padding setelah a)
            char c;  // offset 8
        };           // sizeof = 12 byte, bukan 6
        ```

        > Padding muncul karena `int` biasanya harus berada di alamat kelipatan 4.
        > Urutan member juga mempengaruhi ukuran struct.

        ```c
        struct A { char a; int b; char c; }; // 12 byte
        struct B { int b; char a; char c; }; // 8 byte
        ```

    - Cek layout struct dengan `sizeof` dan `offsetof`

        ```c
        #include <stdio.h>
        #include <stddef.h>

        struct Contoh {
            char a;
            int b;
            char c;
        };

        int main() {
            printf("sizeof struct : %d\n", (int) sizeof(struct Contoh));
            printf("offset a      : %d\n", (int) offsetof(struct Contoh, a));
            printf("offset b      : %d\n", (int) offsetof(struct Contoh, b));
            printf("offset c      : %d\n", (int) offsetof(struct Contoh, c));

            return 0;
        }
        ```

        ```txt
        Output:
        sizeof struct : 12
        offset a      : 0
        offset b      : 4
        offset c      : 8
        ```

    - Nested struct (opsional)

        ```c
        typedef struct {
            int tanggal, bulan, tahun;
        } Tanggal;

        typedef struct {
            char nama[50];
            Tanggal lahir;
        } Orang;

        Orang o = {"Nawwal", {17, 8, 2005}};
        printf("%d\n", o.lahir.tahun); // 2005
        ```

- [x] Function
    > Kumpulan code yang diberi nama dan bisa dipanggil berkali-kali.
    - Tujuan: memecah program besar menjadi bagian kecil, reusable, mudah dibaca, dan mudah di-debug.
    - Struktur function

        ```c
        tipeKembalian namaFunction(tipe parameter1, tipe parameter2) {
            // isi function
            return nilai;
        }
        ```

    - Function dengan return value

        ```c
        #include <stdio.h>

        int luasPersegiPanjang(int panjang, int lebar) {
            return panjang * lebar;
        }

        int main() {
            int luas = luasPersegiPanjang(5, 3);

            printf("Luas: %d\n", luas); // 15
            return 0;
        }
        ```

    - Function tanpa return value (`void`)

        ```c
        void cetakGaris(int n) {
            for (int i = 0; i < n; i++) {
                printf("-");
            }
            printf("\n");
        }
        ```

    - Function dengan beberapa parameter

        ```c
        float rataRata(float total, int jumlah) {
            return total / jumlah;
        }
        ```

    - Prototype
        > Deklarasi function di atas `main` agar bisa dipanggil walaupun definisinya di bawah.

        ```c
        #include <stdio.h>

        int tambah(int a, int b); // prototype

        int main() {
            printf("%d\n", tambah(5, 3)); // 8
            return 0;
        }

        int tambah(int a, int b) {
            return a + b;
        }
        ```

    - Scope variabel

        ```c
        #include <stdio.h>

        int global = 100;

        void test() {
            int lokal = 10;

            printf("%d\n", global); // boleh
            printf("%d\n", lokal);  // boleh
        }

        int main() {
            // printf("%d\n", lokal); // SALAH, lokal hanya ada di dalam test
            return 0;
        }
        ```

        > Variabel lokal hanya hidup di dalam function tempat ia dideklarasikan.

    - Array sebagai parameter

        ```c
        void printArray(int arr[], int n) {
            for (int i = 0; i < n; i++) {
                printf("%d ", arr[i]);
            }
            printf("\n");
        }
        ```

        > Ukuran array tidak ikut terkirim, jadi jumlah elemen harus diberikan lewat parameter `n`.

    - Struct sebagai parameter dan return value

        ```c
        #include <stdio.h>

        typedef struct {
            int x;
            int y;
        } Titik;

        Titik buatTitik(int x, int y) {
            Titik t;

            t.x = x;
            t.y = y;

            return t;
        }

        int main() {
            Titik t = buatTitik(3, 5);
            printf("%d, %d\n", t.x, t.y); // 3, 5

            return 0;
        }
        ```

- [x] Passing Parameter
    > Bagaimana nilai dikirim dari pemanggil ke function.
    - By value
        > Yang dikirim adalah **salinan nilai**. Perubahan di dalam function tidak mempengaruhi variabel asli.

        ```c
        #include <stdio.h>

        void ubahByValue(int x) {
            x = 100;
        }

        int main() {
            int a = 10;

            ubahByValue(a);
            printf("%d\n", a); // tetap 10

            return 0;
        }
        ```

    - By reference
        > Yang dikirim adalah **alamat** variabel (pointer). Function bisa mengubah nilai asli.

        ```c
        #include <stdio.h>

        void ubahByReference(int *x) {
            *x = 100;
        }

        int main() {
            int a = 10;

            ubahByReference(&a);
            printf("%d\n", a); // 100

            return 0;
        }
        ```

    - Perbandingan

        |Aspek|By Value|By Reference|
        |:-:|:-:|:-:|
        |Yang dikirim|Nilai (salinan)|Alamat (pointer)|
        |Parameter|`int x`|`int *x`|
        |Pemanggilan|`ubah(a)`|`ubah(&a)`|
        |Perubahan di function|Tidak mempengaruhi asli|Mempengaruhi asli|
        |Cocok untuk|Data kecil / read-only|Data yang perlu diubah atau data besar|

    - Swap dengan by reference

        ```c
        #include <stdio.h>

        void tukar(int *a, int *b) {
            int temp = *a;
            *a = *b;
            *b = temp;
        }

        int main() {
            int x = 10, y = 20;

            tukar(&x, &y);
            printf("x=%d, y=%d\n", x, y); // x=20, y=10

            return 0;
        }
        ```

    - Mengembalikan lebih dari satu nilai
        > Karena `return` hanya bisa mengembalikan satu nilai, gunakan pointer parameter.

        ```c
        #include <stdio.h>

        void minMax(int arr[], int n, int *min, int *max) {
            *min = arr[0];
            *max = arr[0];

            for (int i = 1; i < n; i++) {
                if (arr[i] < *min) *min = arr[i];
                if (arr[i] > *max) *max = arr[i];
            }
        }

        int main() {
            int data[5] = {7, 2, 9, 4, 8};
            int min, max;

            minMax(data, 5, &min, &max);
            printf("Min: %d, Max: %d\n", min, max); // Min: 2, Max: 9

            return 0;
        }
        ```

    - Struct: by value vs by reference

        ```c
        void tampilMahasiswa(Mahasiswa m) {
            printf("%s: %.2f\n", m.nama, m.nilai);
        }

        void isiNilai(Mahasiswa *m, float nilai) {
            m->nilai = nilai;
        }
        ```

        > Kirim struct lewat pointer jika datanya besar atau perlu diubah, karena by value menyalin seluruh isi struct.

    - Kapan pakai yang mana?
        - By value: perhitungan sederhana dan data tidak boleh berubah.
        - By reference: perlu mengubah nilai asli, mengembalikan banyak nilai, atau menghindari copy data besar.
        - Gunakan `const` pada pointer jika hanya membaca.

            ```c
            void tampil(const Mahasiswa *m) {
                printf("%s\n", m->nama);
            }
            ```

> Practice (70 Minutes)
- [x] Program 1: Struct untuk Menyimpan Data
    > Buat program yang menyimpan data beberapa mahasiswa (nama, NIM, nilai), lalu menampilkannya dalam bentuk tabel.

    ```c
    #include <stdio.h>

    #define MAX 5

    typedef struct {
        char nama[50];
        char nim[15];
        float nilai;
    } Mahasiswa;

    int main() {
        Mahasiswa mhs[MAX];
        int n;

        printf("Jumlah mahasiswa (max %d): ", MAX);
        scanf("%d", &n);

        if (n > MAX) {
            n = MAX;
            printf("Jumlah dibatasi menjadi %d.\n", MAX);
        }

        for (int i = 0; i < n; i++) {
            printf("\nMahasiswa ke-%d\n", i + 1);

            printf("Nama  : ");
            scanf(" %49[^\n]", mhs[i].nama);

            printf("NIM   : ");
            scanf(" %14s", mhs[i].nim);

            printf("Nilai : ");
            scanf("%f", &mhs[i].nilai);
        }

        printf("\n%-20s %-15s %s\n", "Nama", "NIM", "Nilai");
        printf("----------------------------------------------\n");

        for (int i = 0; i < n; i++) {
            printf("%-20s %-15s %.2f\n", mhs[i].nama, mhs[i].nim, mhs[i].nilai);
        }

        return 0;
    }
    ```

    ```txt
    Jumlah mahasiswa (max 5): 2

    Mahasiswa ke-1
    Nama  : Nawwal
    NIM   : 24123456
    Nilai : 90

    Mahasiswa ke-2
    Nama  : Salim
    NIM   : 24123457
    Nilai : 85

    Nama                 NIM             Nilai
    ----------------------------------------------
    Nawwal               24123456        90.00
    Salim                24123457        85.00
    ```

- [x] Program 2: Function dengan Parameter dan Return Value
    > Gunakan function untuk menghitung rata-rata, mencari nilai tertinggi, dan menentukan grade.

    ```c
    #include <stdio.h>

    typedef struct {
        char nama[50];
        float nilai;
    } Mahasiswa;

    float rataRata(Mahasiswa mhs[], int n) {
        float total = 0;

        for (int i = 0; i < n; i++) {
            total += mhs[i].nilai;
        }

        return total / n;
    }

    int indexTertinggi(Mahasiswa mhs[], int n) {
        int index = 0;

        for (int i = 1; i < n; i++) {
            if (mhs[i].nilai > mhs[index].nilai) {
                index = i;
            }
        }

        return index;
    }

    char grade(float nilai) {
        if (nilai >= 85) return 'A';
        if (nilai >= 75) return 'B';
        if (nilai >= 65) return 'C';
        if (nilai >= 50) return 'D';
        return 'E';
    }

    int main() {
        Mahasiswa mhs[3] = {
            {"Nawwal", 90},
            {"Salim", 75},
            {"Budi", 60}
        };
        int n = 3;

        printf("%-15s %-6s %s\n", "Nama", "Nilai", "Grade");
        for (int i = 0; i < n; i++) {
            printf("%-15s %-6.2f %c\n", mhs[i].nama, mhs[i].nilai, grade(mhs[i].nilai));
        }

        printf("\nRata-rata : %.2f\n", rataRata(mhs, n));

        int idx = indexTertinggi(mhs, n);
        printf("Tertinggi: %s (%.2f)\n", mhs[idx].nama, mhs[idx].nilai);

        return 0;
    }
    ```

    ```txt
    Nama            Nilai  Grade
    Nawwal          90.00  A
    Salim           75.00  B
    Budi            60.00  D

    Rata-rata : 75.00
    Tertinggi: Nawwal (90.00)
    ```

- [x] Program 3: By Value vs By Reference
    > Bandingkan perubahan nilai saat struct dikirim by value dan by reference.

    ```c
    #include <stdio.h>

    typedef struct {
        char nama[50];
        int umur;
    } Orang;

    void ubahUmurByValue(Orang o) {
        o.umur = 99;
    }

    void ubahUmurByReference(Orang *o) {
        o->umur = 99;
    }

    void tukar(int *a, int *b) {
        int temp = *a;
        *a = *b;
        *b = temp;
    }

    int main() {
        Orang orang = {"Nawwal", 20};

        printf("Awal          : %s, %d tahun\n", orang.nama, orang.umur);

        ubahUmurByValue(orang);
        printf("Setelah value : %s, %d tahun\n", orang.nama, orang.umur);

        ubahUmurByReference(&orang);
        printf("Setelah ref   : %s, %d tahun\n", orang.nama, orang.umur);

        int x = 10, y = 20;
        printf("\nSebelum tukar: x=%d, y=%d\n", x, y);

        tukar(&x, &y);
        printf("Setelah tukar: x=%d, y=%d\n", x, y);

        return 0;
    }
    ```

    ```txt
    Awal          : Nawwal, 20 tahun
    Setelah value : Nawwal, 20 tahun
    Setelah ref   : Nawwal, 99 tahun

    Sebelum tukar: x=10, y=20
    Setelah tukar: x=20, y=10
    ```

- [x] Mini Program: Sistem Data Mahasiswa
    > Gabungkan struct, array of struct, function, dan pointer dalam satu program menu.

    ```c
    #include <stdio.h>
    #include <string.h>

    #define MAX 10

    typedef struct {
        char nama[50];
        char nim[15];
        float nilai;
    } Mahasiswa;

    void inputMahasiswa(Mahasiswa *mhs, int *jumlah) {
        if (*jumlah >= MAX) {
            printf("Data penuh!\n");
            return;
        }

        Mahasiswa *m = &mhs[*jumlah];

        printf("Nama  : ");
        scanf(" %49[^\n]", m->nama);

        printf("NIM   : ");
        scanf(" %14s", m->nim);

        printf("Nilai : ");
        scanf("%f", &m->nilai);

        (*jumlah)++;
        printf("Data berhasil ditambahkan.\n");
    }

    void tampilMahasiswa(Mahasiswa mhs[], int jumlah) {
        if (jumlah == 0) {
            printf("Belum ada data.\n");
            return;
        }

        printf("\n%-20s %-15s %s\n", "Nama", "NIM", "Nilai");
        for (int i = 0; i < jumlah; i++) {
            printf("%-20s %-15s %.2f\n", mhs[i].nama, mhs[i].nim, mhs[i].nilai);
        }
    }

    float rataRata(Mahasiswa mhs[], int jumlah) {
        float total = 0;

        for (int i = 0; i < jumlah; i++) {
            total += mhs[i].nilai;
        }

        return total / jumlah;
    }

    int indexTertinggi(Mahasiswa mhs[], int jumlah) {
        int index = 0;

        for (int i = 1; i < jumlah; i++) {
            if (mhs[i].nilai > mhs[index].nilai) {
                index = i;
            }
        }

        return index;
    }

    void cariMahasiswa(Mahasiswa mhs[], int jumlah, char keyword[]) {
        int ditemukan = 0;

        for (int i = 0; i < jumlah; i++) {
            if (strstr(mhs[i].nama, keyword) != NULL) {
                printf("%-20s %-15s %.2f\n", mhs[i].nama, mhs[i].nim, mhs[i].nilai);
                ditemukan = 1;
            }
        }

        if (!ditemukan) {
            printf("Mahasiswa dengan nama \"%s\" tidak ditemukan.\n", keyword);
        }
    }

    int main() {
        Mahasiswa mhs[MAX];
        int jumlah = 0;
        int pilihan;
        char keyword[50];

        do {
            printf("\n===== MENU =====\n");
            printf("1. Input Data\n");
            printf("2. Tampilkan Data\n");
            printf("3. Rata-rata & Tertinggi\n");
            printf("4. Cari Mahasiswa\n");
            printf("5. Keluar\n");
            printf("Pilih: ");
            scanf("%d", &pilihan);

            switch (pilihan) {
                case 1:
                    inputMahasiswa(mhs, &jumlah);
                    break;

                case 2:
                    tampilMahasiswa(mhs, jumlah);
                    break;

                case 3: {
                    if (jumlah == 0) {
                        printf("Belum ada data.\n");
                        break;
                    }

                    int idx = indexTertinggi(mhs, jumlah);
                    printf("Rata-rata : %.2f\n", rataRata(mhs, jumlah));
                    printf("Tertinggi: %s (%.2f)\n", mhs[idx].nama, mhs[idx].nilai);
                    break;
                }

                case 4:
                    if (jumlah == 0) {
                        printf("Belum ada data.\n");
                        break;
                    }

                    printf("Cari nama: ");
                    scanf(" %49[^\n]", keyword);
                    cariMahasiswa(mhs, jumlah, keyword);
                    break;

                case 5:
                    printf("Program selesai.\n");
                    break;

                default:
                    printf("Pilihan tidak valid!\n");
                    break;
            }
        } while (pilihan != 5);

        return 0;
    }
    ```

    ```txt
    ===== MENU =====
    1. Input Data
    2. Tampilkan Data
    3. Rata-rata & Tertinggi
    4. Cari Mahasiswa
    5. Keluar
    Pilih: 1
    Nama  : Nawwal
    NIM   : 24123456
    Nilai : 90
    Data berhasil ditambahkan.

    ...

    Pilih: 2

    Nama                 NIM             Nilai
    Nawwal               24123456        90.00

    ...

    Pilih: 3
    Rata-rata : 90.00
    Tertinggi: Nawwal (90.00)

    ...

    Pilih: 4
    Cari nama: Naw
    Nawwal               24123456        90.00

    ...

    Pilih: 5
    Program selesai.
    ```

- [x] Latihan Tambahan
    - Buat struct `Buku` berisi judul, penulis, dan tahun, lalu tampilkan datanya.
    - Buat function `void tukar(Mahasiswa *a, Mahasiswa *b)` untuk menukar dua struct.
    - Buat function `int cariMahasiswa(Mahasiswa mhs[], int n, char nama[])` yang mengembalikan index, atau `-1` jika tidak ditemukan.
    - Urutkan array of struct berdasarkan nilai dari tertinggi ke terendah.
    - Buat function yang mengembalikan struct, misalnya `Mahasiswa buatMahasiswa(char nama[], float nilai)`.
    - Hitung rata-rata nilai hanya untuk mahasiswa yang lulus (nilai >= 60).

> Common Mistakes
- [x] Struct
    - Lupa titik koma setelah deklarasi struct

        ```c
        struct Mahasiswa {
            char nama[50];
            int umur;
        } // SALAH, kurang ;
        ```

    - Lupa `struct` saat tidak memakai `typedef`

        ```c
        struct Mahasiswa mhs; // BENAR
        Mahasiswa mhs;        // SALAH jika tidak pakai typedef
        ```

    - Salah memakai `.` dan `->`

        ```c
        Mahasiswa *ptr = &mhs;

        printf("%s\n", ptr.nama);  // SALAH
        printf("%s\n", ptr->nama); // BENAR
        ```

    - `scanf` untuk member bertipe char array

        ```c
        scanf("%s", &mhs.nama); // & tidak perlu
        scanf("%s", mhs.nama);  // BENAR
        ```

- [x] Function
    - Memanggil function sebelum dideklarasikan tanpa prototype
    - Lupa `return` pada function yang punya return value
    - Tipe parameter atau return value tidak cocok
    - Mengira perubahan by value mempengaruhi variabel pemanggil
    - Lupa mengirim jumlah elemen saat array menjadi parameter

> Next Session
File I/O dan Final Project
