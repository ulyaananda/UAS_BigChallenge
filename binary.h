
#ifndef BINARY_H
#define BINARY_H

#include "processing.h"

/* Menyimpan data ke file biner */
int simpan_file_biner(
    const char *nama_file,
    const HasilData *hasil
);

/* Membaca data dari file biner */
int baca_file_biner(
    const char *nama_file,
    HasilData *hasil
);

#endif
