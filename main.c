
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "processing.h"
#include "sorting.h"
#include "binary.h"
#include "display.h"
#include "search.h"

#define NAMA_FILE_TXT "Data-25K.txt"
#define NAMA_FILE_BIN "hasil.bin"


/* Membaca input angka dari pengguna */
int input_angka(void)
{
    char input[100];
    char *akhir;
    long angka;

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    angka = strtol(input, &akhir, 10);

    while (*akhir == ' ' || *akhir == '\t' ||
           *akhir == '\n' || *akhir == '\r') {
        akhir++;
    }

    if (akhir == input || *akhir != '\0') {
        return -1;
    }

    if (angka < 0 || angka > 1000000) {
        return -1;
    }

    return (int)angka;
}


/* Memproses file teks, mengurutkan, dan menyimpan ke biner */
int buat_file_biner(HasilData *hasil)
{
    printf("\nMemproses file teks...\n");

    siapkan_data(hasil);

    if (!proses_file(NAMA_FILE_TXT, hasil)) {
        printf("Gagal memproses file teks.\n");
        return 0;
    }

    printf("Mengurutkan data menggunakan Bubble Sort...\n");

    urutkan_semua_abjad(hasil);

    printf("Menyimpan data ke file biner...\n");

    if (!simpan_file_biner(NAMA_FILE_BIN, hasil)) {
        printf("Gagal menyimpan file biner.\n");
        return 0;
    }

    printf("Data berhasil diproses dan disimpan.\n");

    return 1;
}


/* Memastikan data tersedia di file biner */
int muat_data_biner(HasilData *hasil, int *sudah_disimpan)
{
    /*
       Jika menu 1 belum pernah dipilih,
       proses dan simpan data terlebih dahulu.
    */
    if (!(*sudah_disimpan)) {
        printf("\nData belum disimpan ke file biner.\n");

        if (!buat_file_biner(hasil)) {
            return 0;
        }

        *sudah_disimpan = 1;
    }

    /* Membaca data dari file biner */
    printf("\nMembaca data dari file biner...\n");

    if (!baca_file_biner(NAMA_FILE_BIN, hasil)) {
        printf("Gagal membaca file biner.\n");
        return 0;
    }

    return 1;
}


/* Menu utama program */
int main(void)
{
    HasilData *hasil = malloc(sizeof(HasilData));

    if (hasil == NULL) {
        printf("Gagal mengalokasikan memori.\n");
        return 1;
    }

    int pilihan;
    int sudah_disimpan = 0;

    do {
        printf("\n");
        printf("============================================\n");
        printf("       PROGRAM PENGOLAHAN DATA KATA\n");
        printf("============================================\n");
        printf("1. Simpan data ke file biner\n");
        printf("2. Tampilkan kata berdasarkan abjad\n");
        printf("3. Cari kata\n");
        printf("4. Keluar\n");
        printf("============================================\n");
        printf("Masukkan pilihan: ");

        pilihan = input_angka();

        switch (pilihan) {

            /* MENU 1: SIMPAN DATA */
            case 1:

                printf("\n--- SIMPAN DATA KE FILE BINER ---\n");

                if (buat_file_biner(hasil)) {
                    sudah_disimpan = 1;
                }

                break;


            /* MENU 2: TAMPILKAN DATA */
            case 2: {
                int n;

                printf("\n--- TAMPILKAN KATA BERDASARKAN ABJAD ---\n");

                if (!muat_data_biner(hasil, &sudah_disimpan)) {
                    printf("Data tidak dapat ditampilkan.\n");
                    break;
                }

                printf("\nMasukkan jumlah kata maksimal per abjad (1-20): ");

                n = input_angka();

                if (n < 1 || n > 20) {
                    printf("Jumlah kata harus antara 1 sampai 20.\n");
                    break;
                }

                tampilkan_berdasarkan_abjad(hasil, n);

                break;
            }


            /* MENU 3: CARI KATA */
            case 3: {
                char kata[MAX_PANJANG_KATA + 2];

                printf("\n--- PENCARIAN KATA ---\n");

                if (!muat_data_biner(hasil, &sudah_disimpan)) {
                    printf("Data tidak dapat dicari.\n");
                    break;
                }

                printf("Masukkan kata yang ingin dicari: ");

                if (fgets(kata, sizeof(kata), stdin) == NULL) {
                    printf("Gagal membaca input.\n");
                    break;
                }

                kata[strcspn(kata, "\n")] = '\0';

                tampilkan_hasil_pencarian(hasil, kata);

                break;
            }


            /* MENU 4: KELUAR */
            case 4:

                printf("\nTerima kasih telah menggunakan program.\n");

                break;


            default:

                printf("\nPilihan tidak valid. Silakan pilih 1-4.\n");

                break;
        }

    } while (pilihan != 4);

    free(hasil);

    return 0;
}
