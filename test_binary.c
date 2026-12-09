
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "processing.h"
#include "binary.h"

int main()
{
    static HasilData data_awal;
    static HasilData data_baca;

    int i, j;
    int sama = 1;

    printf("=== PENGUJIAN MODUL BINARY ===\n\n");

    /* Tahap 1: Menyiapkan data */
    siapkan_data(&data_awal);

    /* Tahap 2: Memproses file teks */
    printf("1. Memproses file teks...\n");

    if (!proses_file("Data-25K.txt", &data_awal)) {
        printf("Gagal memproses file teks!\n");
        return 1;
    }

    printf("Jumlah kata unik: %d\n\n", data_awal.total_unik);

    /* Tahap 3: Menyimpan data ke file biner */
    printf("2. Menyimpan data ke file biner...\n");

    if (!simpan_file_biner("hasil.bin", &data_awal)) {
        printf("Gagal menyimpan file biner!\n");
        return 1;
    }

    printf("\n");

    /* Tahap 4: Membaca file biner */
    printf("3. Membaca file biner...\n");

    if (!baca_file_biner("hasil.bin", &data_baca)) {
        printf("Gagal membaca file biner!\n");
        return 1;
    }

    printf("\n");

    /* Tahap 5: Membandingkan hasil */
    printf("4. Membandingkan data...\n");

    if (data_awal.total_unik != data_baca.total_unik) {
        sama = 0;
    }

    for (i = 0; i < JUMLAH_ABJAD && sama; i++) {

        if (data_awal.kelompok[i].abjad !=
            data_baca.kelompok[i].abjad ||
            data_awal.kelompok[i].jumlah !=
            data_baca.kelompok[i].jumlah) {

            sama = 0;
            break;
        }

        for (j = 0; j < data_awal.kelompok[i].jumlah; j++) {

            DataKata *a = &data_awal.kelompok[i].daftar[j];
            DataKata *b = &data_baca.kelompok[i].daftar[j];

            if (strcmp(a->kata, b->kata) != 0 ||
                a->panjang != b->panjang ||
                a->frekuensi != b->frekuensi) {

                sama = 0;
                break;
            }
        }
    }

    if (sama) {
        printf("BERHASIL: Data sebelum dan sesudah file biner sama!\n");
    } else {
        printf("GAGAL: Terdapat perbedaan data!\n");
    }

    return 0;
}
