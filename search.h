
#ifndef SEARCH_H
#define SEARCH_H

#include "processing.h"

/* Mencari kata dan menentukan peringkatnya */
int cari_kata(const HasilData *hasil, const char *kata, DataKata *hasil_cari, int *peringkat);

/* Menampilkan hasil pencarian */
void tampilkan_hasil_pencarian(const HasilData *hasil, const char *kata);

#endif
