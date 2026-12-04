
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "search.h"

/* Mencari kata dan menentukan peringkatnya */
int cari_kata(
    const HasilData *hasil,
    const char *kata,
    DataKata *hasil_cari,
    int *peringkat
)
{
    if (hasil == NULL || kata == NULL ||
        hasil_cari == NULL || peringkat == NULL) {
        return -1;
    }

    char kata_dicari[MAX_PANJANG_KATA + 1];
    size_t panjang = strlen(kata);

    if (panjang == 0 || panjang > MAX_PANJANG_KATA) {
        return -1;
    }

    /* Mengubah kata menjadi huruf kecil */
    for (size_t i = 0; i < panjang; i++) {
        unsigned char karakter = (unsigned char)kata[i];

        if (!isalpha(karakter)) {
            return -1;
        }

        kata_dicari[i] = (char)tolower(karakter);
    }

    kata_dicari[panjang] = '\0';

    /* Memastikan huruf pertama berada pada kelompok A-Z */
    if (kata_dicari[0] < 'a' || kata_dicari[0] > 'z') {
        return -1;
    }

    int indeks = kata_dicari[0] - 'a';
    const KelompokAbjad *kelompok = &hasil->kelompok[indeks];

    int posisi = -1;

    /* Mencari kata dalam kelompok abjad */
    for (int i = 0; i < kelompok->jumlah; i++) {
        if (strcmp(kelompok->daftar[i].kata, kata_dicari) == 0) {
            posisi = i;
            break;
        }
    }

    if (posisi == -1) {
        return 0;
    }

    /* Menyimpan informasi kata yang ditemukan */
    *hasil_cari = kelompok->daftar[posisi];

    /* Menghitung peringkat berdasarkan frekuensi,
       panjang kata, dan urutan alfabet */
    int jumlah_diatas = 0;

    for (int i = 0; i < JUMLAH_ABJAD; i++) {
        const KelompokAbjad *grup = &hasil->kelompok[i];

        for (int j = 0; j < grup->jumlah; j++) {
            const DataKata *data = &grup->daftar[j];

            if (data->frekuensi > hasil_cari->frekuensi) {
                jumlah_diatas++;
            }
            else if (data->frekuensi == hasil_cari->frekuensi &&
                     data->panjang > hasil_cari->panjang) {
                jumlah_diatas++;
            }
            else if (data->frekuensi == hasil_cari->frekuensi &&
                     data->panjang == hasil_cari->panjang &&
                     strcmp(data->kata, hasil_cari->kata) < 0) {
                jumlah_diatas++;
            }
        }
    }

    *peringkat = jumlah_diatas + 1;

    return 1;
}


/* Menampilkan hasil pencarian */
void tampilkan_hasil_pencarian(
    const HasilData *hasil,
    const char *kata
)
{
    DataKata hasil_cari;
    int peringkat;

    int status = cari_kata(
        hasil,
        kata,
        &hasil_cari,
        &peringkat
    );
    printf("\n");
    printf("========================================\n");
    printf("           HASIL PENCARIAN KATA\n");
    printf("========================================\n");

    if (status == -1) {
        printf("Input atau data tidak valid.\n");
        return;
    }

    if (status == 0) {
        printf("Kata '%s' tidak ditemukan.\n", kata);
        return;
    }

    printf("Kata       : %s\n", hasil_cari.kata);
    printf("Frekuensi  : %d\n", hasil_cari.frekuensi);
    printf("Panjang    : %d karakter\n", hasil_cari.panjang);
    printf("Peringkat  : %d\n", peringkat);

    printf("========================================\n");
}
