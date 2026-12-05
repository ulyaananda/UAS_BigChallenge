#include <string.h>
#include "sorting.h"

int perlu_tukar(const DataKata *a, const DataKata *b)
{
   
    if (a->frekuensi < b->frekuensi) {
        return 1;
    }
    if (a->frekuensi > b->frekuensi) {
        return 0;
    }
    if (a->panjang > b->panjang) {
        return 1;
    }
    if (a->panjang < b->panjang) {
        return 0;
    }
    if (strcmp(a->kata, b->kata) > 0) {
        return 1;
    }

    return 0;
}


void urutkan_kelompok(KelompokAbjad *kelompok)
{
    int i;
    int j;
    int n;
    int ada_tukar;
    DataKata sementara;

    n = kelompok->jumlah;

    for (i = 0; i < n - 1; i++) {
        ada_tukar = 0;

        for (j = 0; j < n - 1 - i; j++) {
            if (perlu_tukar(&kelompok->daftar[j], &kelompok->daftar[j + 1]) == 1) {
                sementara = kelompok->daftar[j];
                kelompok->daftar[j] = kelompok->daftar[j + 1];
                kelompok->daftar[j + 1] = sementara;
                ada_tukar = 1;
            }
        }
        if (ada_tukar == 0) {
            break;
        }
    }
}


void urutkan_semua_abjad(HasilData *hasil)
{
    int i;

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        urutkan_kelompok(&hasil->kelompok[i]);
    }
}