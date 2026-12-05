
#include <stdio.h>
#include "display.h"

/* Menampilkan kata berdasarkan kelompok abjad */
void tampilkan_berdasarkan_abjad(const HasilData *hasil, int n)
{
    if (hasil == NULL) {
        printf("Data tidak tersedia.\n");
        return;
    }

    printf("\n");
    printf("===========================================\n");
    printf("       DAFTAR KATA BERDASARKAN ABJAD\n");
    printf("===========================================\n");

    for (int i = 0; i < JUMLAH_ABJAD; i++) {
        const KelompokAbjad *kelompok = &hasil->kelompok[i];

        printf("\nHuruf %c (%d kata):\n",
               kelompok->abjad, kelompok->jumlah);
        
        int batas = kelompok->jumlah;

        if (batas > n) {
            batas = n;
        }

        for (int j = 0; j < batas; j++) {
            printf("%-20s Frekuensi: %d\n",
                    kelompok->daftar[j].kata,
                    kelompok->daftar[j].frekuensi);
        }   
    }
    printf("\nTotal kata unik: %d\n", hasil->total_unik);
}


/* Menampilkan kata berdasarkan frekuensi */
void tampilkan_berdasarkan_frekuensi(const HasilData *hasil)
{
    if (hasil == NULL) {
        printf("Data tidak tersedia.\n");
        return;
    }

    printf("\n");
    printf("===============================================\n");
    printf("       DAFTAR KATA BERDASARKAN FREKUENSI\n");
    printf("===============================================\n");

    printf("%-5s %-20s %-15s\n", "No.", "Kata", "Frekuensi");
    printf("----------------------------------------\n");

    int nomor = 1;

    for (int i = 0; i < JUMLAH_ABJAD; i++) {
        const KelompokAbjad *kelompok = &hasil->kelompok[i];

        for (int j = 0; j < kelompok->jumlah; j++) {
            const DataKata *data = &kelompok->daftar[j];

            printf("%-5d %-20s %-15d\n",
                   nomor,
                   data->kata,
                   data->frekuensi);

            nomor++;
        }
    }
}

