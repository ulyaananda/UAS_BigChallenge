#ifndef DISPLAY_H
#define DISPLAY_H

#include "processing.h"

/* Menampilkan kata berdasarkan kelompok abjad */
void tampilkan_berdasarkan_abjad(const HasilData *hasil, int n);

/* Menampilkan kata berdasarkan frekuensi */
void tampilkan_berdasarkan_frekuensi(const HasilData *hasil);

#endif