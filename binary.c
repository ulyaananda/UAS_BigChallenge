
#include <stdio.h>
#include <string.h>

#include "binary.h"


/* ==================================================
   FUNGSI 1: MENYIMPAN DATA KE FILE BINER
   ================================================== */

int simpan_file_biner(
    const char *nama_file,
    const HasilData *hasil
) {
    FILE *fp;
    int i, j;

    int total_kata;
    char abjad;
    int jumlah_kata;
    int panjang_kata;
    int frekuensi;

    fp = fopen(nama_file, "wb");

    if (fp == NULL) {
        printf("Gagal membuka file untuk penyimpanan!\n");
        return 0;
    }

    /* Menyimpan header: total kata unik */
    total_kata = hasil->total_unik;

    if (fwrite(&total_kata, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    /* Menyimpan data dari abjad a sampai z */
    for (i = 0; i < JUMLAH_ABJAD; i++) {

        abjad = hasil->kelompok[i].abjad;
        jumlah_kata = hasil->kelompok[i].jumlah;

        /* Menyimpan abjad */
        if (fwrite(&abjad, sizeof(char), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }

        /* Menyimpan jumlah kata pada abjad tersebut */
        if (fwrite(&jumlah_kata, sizeof(int), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }

        /* Menyimpan setiap kata */
        for (j = 0; j < jumlah_kata; j++) {

            panjang_kata =
                hasil->kelompok[i].daftar[j].panjang;

            frekuensi =
                hasil->kelompok[i].daftar[j].frekuensi;

            /* Menyimpan panjang kata */
            if (fwrite(&panjang_kata, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }

            /* Menyimpan isi kata tanpa karakter '\0' */
            if (fwrite(
                hasil->kelompok[i].daftar[j].kata,
                sizeof(char),
                panjang_kata,
                fp
            ) != (size_t)panjang_kata) {
                fclose(fp);
                return 0;
            }

            /* Menyimpan frekuensi kata */
            if (fwrite(&frekuensi, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }
        }
    }

    fclose(fp);

    printf("Data berhasil disimpan ke file biner!\n");

    return 1;
}


/* ==================================================
   FUNGSI 2: MEMBACA DATA DARI FILE BINER
   ================================================== */

int baca_file_biner(
    const char *nama_file,
    HasilData *hasil
) {
    FILE *fp;
    int i, j;

    int total_kata;
    char abjad;
    int jumlah_kata;
    int panjang_kata;
    int frekuensi;
    int jumlah_total = 0;

    fp = fopen(nama_file, "rb");

    if (fp == NULL) {
        printf("Gagal membuka file biner!\n");
        return 0;
    }

    /* Membaca header */
    if (fread(&total_kata, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (total_kata < 0 ||
        total_kata > JUMLAH_ABJAD * MAX_KATA_PER_ABJAD) {
        fclose(fp);
        return 0;
    }

    /* Mengosongkan struktur sebelum diisi */
    memset(hasil, 0, sizeof(HasilData));

    hasil->total_unik = total_kata;

    /* Membaca data abjad a sampai z */
    for (i = 0; i < JUMLAH_ABJAD; i++) {

        /* Membaca abjad */
        if (fread(&abjad, sizeof(char), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }

        /* Membaca jumlah kata */
        if (fread(&jumlah_kata, sizeof(int), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }

        if (abjad != 'a' + i ||
            jumlah_kata < 0 ||
            jumlah_kata > MAX_KATA_PER_ABJAD) {
            fclose(fp);
            return 0;
        }

        hasil->kelompok[i].abjad = abjad;
        hasil->kelompok[i].jumlah = jumlah_kata;

        /* Membaca setiap kata */
        for (j = 0; j < jumlah_kata; j++) {

            /* Membaca panjang kata */
            if (fread(&panjang_kata, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }

            if (panjang_kata < MIN_PANJANG_KATA ||
                panjang_kata > MAX_PANJANG_KATA) {
                fclose(fp);
                return 0;
            }

            /* Membaca isi kata */
            if (fread(
                hasil->kelompok[i].daftar[j].kata,
                sizeof(char),
                panjang_kata,
                fp
            ) != (size_t)panjang_kata) {
                fclose(fp);
                return 0;
            }

            /* Menambahkan karakter akhir string */
            hasil->kelompok[i].daftar[j].kata[panjang_kata] = '\0';

            /* Membaca frekuensi */
            if (fread(&frekuensi, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }

            if (frekuensi < 1 ||
                hasil->kelompok[i].daftar[j].kata[0] != abjad) {
                fclose(fp);
                return 0;
            }

            hasil->kelompok[i].daftar[j].panjang = panjang_kata;
            hasil->kelompok[i].daftar[j].frekuensi = frekuensi;

            jumlah_total++;
        }
    }

    fclose(fp);

    /* Memastikan jumlah kata sesuai header */
    if (jumlah_total != total_kata) {
        return 0;
    }

    printf("Data berhasil dibaca dari file biner!\n");

    return 1;
}
