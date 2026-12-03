#ifndef SORTING_H
#define SORTING_H

#include "processing.h"

/* Membandingkan dua kata.
   Return 1 jika kata a HARUS ditukar dengan kata b
   (artinya a seharusnya berada SETELAH b), selain itu return 0. */
int perlu_tukar(const DataKata *a, const DataKata *b);

/* Mengurutkan semua kata pada satu abjad (bubble sort) */
void urutkan_kelompok(KelompokAbjad *kelompok);

/* Mengurutkan kata pada semua abjad a sampai z */
void urutkan_semua_abjad(HasilData *hasil);

#endif