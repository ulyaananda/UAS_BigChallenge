# UAS Big Challenge

## Deskripsi

Program ini merupakan aplikasi berbasis bahasa C untuk mengolah data teks, 
menghitung frekuensi kata, mengelompokkan kata berdasarkan huruf awal, 
mengurutkan hasilnya, menyimpan dan membaca data melalui file biner,
serta melakukan pencarian kata.

Pastikan file `Data-25K.txt` berada di folder yang sama dengan program,
kecuali program dikonfigurasi menggunakan lokasi lain.

## Struktur File

Pastikan file sumber berikut tersedia dalam satu folder proyek: 
- `main.c` 
- `processing.c` dan `processing.h` 
- `sorting.c` dan`sorting.h` 
- `binary.c` dan `binary.h` 
- `display.c` dan `display.h` 
- `search.c` dan `search.h` 
- `Data-25K.txt` 
- `Makefile` (jika menggunakan `make`)

## 1. Kompilasi Menggunakan GCC Tanpa Makefile

Buka terminal pada folder proyek, lalu jalankan perintah sesuai sistem operasi.

### Windows

Pastikan GCC sudah terpasang dan dapat diakses melalui terminal,
misalnya melalui MinGW-w64 atau MSYS2.

``` bash
gcc -Wall -Wextra -std=c99 main.c processing.c sorting.c binary.c display.c search.c -o program.exe
```

Jalankan program:

``` bash
./program.exe
```

### Linux

Jika GCC belum terpasang pada Ubuntu/Debian, jalankan:

``` bash
sudo apt update
sudo apt install build-essential
```

Kompilasi:

``` bash
gcc -Wall -Wextra -std=c99 main.c processing.c sorting.c binary.c display.c search.c -o program
```

Jalankan:

``` bash
./program
```

### macOS

Pastikan Command Line Tools sudah terpasang. Jika belum, jalankan:

``` bash
xcode-select --install
```

Kompilasi:

``` bash
gcc -Wall -Wextra -std=c99 main.c processing.c sorting.c binary.c display.c search.c -o program
```

Jalankan:

``` bash
./program
```

## 2. Kompilasi Menggunakan Makefile

Jika folder proyek memiliki `Makefile`, 
buka terminal pada folder tersebut dan jalankan:

``` bash
make
```
Pada Windows melalui MSYS2 UCRT64, perintah berikut juga dapat dijalankan:
``` bash
mingw32-make
```

Untuk membersihkan file hasil kompilasi sesuai aturan `clean` di
Makefile:

``` bash
make clean
```
Pada Windows melalui MSYS2 UCRT64:
``` bash
mingw32-make clean 
```

Setelah kompilasi berhasil, jalankan program:

**Windows**

``` bash
./program.exe
```

**Windows melalui MSYS2 UCRT64**
``` bash
./program
```

**Linux dan macOS**

``` bash
./program
```

Catatan: `make` hanya dapat digunakan jika Makefile tersedia dan GNU
Make sudah terpasang. Pada Windows, GNU Make dapat digunakan melalui
lingkungan seperti MSYS2 atau toolchain yang menyediakannya.

## 3. Kompilasi Melalui Terminal Visual Studio Code

1.  Buka folder proyek di Visual Studio Code.
2.  Pilih **Terminal → New Terminal**.
3.  Pastikan terminal berada di folder proyek yang berisi `main.c`.
4.  Jalankan perintah GCC tanpa Makefile pada bagian 1, atau jalankan
    `make` maupun `mingw32-make` jika menggunakan Makefile.
5.  Jika kompilasi berhasil, jalankan file program menggunakan perintah
    sesuai sistem operasi.

## 4. Menjalankan Program

Setelah program berhasil dikompilasi, jalankan file hasil kompilasi dan
ikuti pilihan menu yang ditampilkan.

Pastikan `Data-25K.txt` tersedia pada lokasi yang diharapkan program.
File `hasil.bin` akan digunakan untuk menyimpan data dalam format biner
ketika proses penyimpanan dijalankan.

## 5. Mengatasi Masalah Kompilasi

-   **`gcc` is not recognized**: GCC belum terpasang atau folder `bin`
    GCC belum ditambahkan ke PATH.
-   **`make` is not recognized**: GNU Make belum terpasang atau belum
    tersedia di PATH. Gunakan perintah GCC tanpa Makefile sebagai
    alternatif.
-   **No such file or directory**: Periksa nama file dan pastikan
    terminal berada di folder proyek yang benar.
-   **Undefined reference**: Pastikan semua file `.c` yang diperlukan
    sudah dicantumkan pada perintah kompilasi.
-   **File `Data-25K.txt` tidak ditemukan**: Periksa lokasi file masukan
    dan sesuaikan dengan lokasi yang digunakan program.

