
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "binary.h"

/* Memeriksa apakah isi kata valid */
static int kata_valid(const char *kata, int panjang, char abjad)
{
    int i;

    if (panjang < MIN_PANJANG_KATA ||
        panjang > MAX_PANJANG_KATA) {
        return 0;
    }

    if (kata[0] != abjad) {
        return 0;
    }

    for (i = 0; i < panjang; i++) {
        if (kata[i] < 'a' || kata[i] > 'z') {
            return 0;
        }
    }

    return 1;
}

/* Menyimpan data ke file biner */
int simpan_file_biner(const char *nama_file, const HasilData *hasil)
{
    FILE *fp;
    int i, j;
    int total = 0;

    if (hasil == NULL || nama_file == NULL)
        return 0;

    /* Validasi sebelum menyimpan */
    for (i = 0; i < JUMLAH_ABJAD; i++) {
        const KelompokAbjad *kelompok = &hasil->kelompok[i];

        if (kelompok->abjad != 'a' + i ||
            kelompok->jumlah < 0 ||
            kelompok->jumlah > MAX_KATA_PER_ABJAD) {
            return 0;
        }

        total += kelompok->jumlah;

        for (j = 0; j < kelompok->jumlah; j++) {
            const DataKata *data = &kelompok->daftar[j];

            if ((size_t)data->panjang != strlen(data->kata) ||
                !kata_valid(data->kata, data->panjang,
                            kelompok->abjad) ||
                data->frekuensi < 1) {
                return 0;
            }
        }
    }

    if (total != hasil->total_unik)
        return 0;

    fp = fopen(nama_file, "wb");

    if (fp == NULL) {
        printf("Gagal membuka file untuk penyimpanan!\n");
        return 0;
    }

    if (fwrite(&total, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        char abjad = hasil->kelompok[i].abjad;
        int jumlah = hasil->kelompok[i].jumlah;

        if (fwrite(&abjad, sizeof(char), 1, fp) != 1 ||
            fwrite(&jumlah, sizeof(int), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }

        for (j = 0; j < jumlah; j++) {
            const DataKata *data = &hasil->kelompok[i].daftar[j];

            if (fwrite(&data->panjang, sizeof(int), 1, fp) != 1 ||
                fwrite(data->kata, sizeof(char),
                       data->panjang, fp) != (size_t)data->panjang ||
                fwrite(&data->frekuensi, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }
        }
    }

    if (fclose(fp) != 0)
        return 0;

    printf("Data berhasil disimpan ke file biner!\n");
    return 1;
}

/* Membaca data dari file biner */
int baca_file_biner(const char *nama_file, HasilData *hasil)
{
    FILE *fp;
    HasilData *sementara;
    int i, j;
    int total_kata;
    int jumlah_total = 0;
    int berhasil = 0;

    if (nama_file == NULL || hasil == NULL)
        return 0;

    fp = fopen(nama_file, "rb");

    if (fp == NULL) {
        printf("Gagal membuka file biner!\n");
        return 0;
    }

    /* Menggunakan memori dinamis agar tidak membebani stack */
    sementara = malloc(sizeof(HasilData));

    if (sementara == NULL) {
        fclose(fp);
        return 0;
    }

    memset(sementara, 0, sizeof(HasilData));

    if (fread(&total_kata, sizeof(int), 1, fp) != 1)
        goto selesai;

    if (total_kata < 0 ||
        total_kata > JUMLAH_ABJAD * MAX_KATA_PER_ABJAD)
        goto selesai;

    sementara->total_unik = total_kata;

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        char abjad;
        int jumlah_kata;

        if (fread(&abjad, sizeof(char), 1, fp) != 1 ||
            fread(&jumlah_kata, sizeof(int), 1, fp) != 1)
            goto selesai;

        if (abjad != 'a' + i ||
            jumlah_kata < 0 ||
            jumlah_kata > MAX_KATA_PER_ABJAD)
            goto selesai;

        sementara->kelompok[i].abjad = abjad;
        sementara->kelompok[i].jumlah = jumlah_kata;

        for (j = 0; j < jumlah_kata; j++) {
            DataKata *data = &sementara->kelompok[i].daftar[j];

            if (fread(&data->panjang, sizeof(int), 1, fp) != 1)
                goto selesai;

            if (data->panjang < MIN_PANJANG_KATA ||
                data->panjang > MAX_PANJANG_KATA)
                goto selesai;

            if (fread(data->kata, sizeof(char),
                      data->panjang, fp) != (size_t)data->panjang)
                goto selesai;

            data->kata[data->panjang] = '\0';

            if (fread(&data->frekuensi, sizeof(int), 1, fp) != 1)
                goto selesai;

            if (!kata_valid(data->kata, data->panjang, abjad) ||
                data->frekuensi < 1)
                goto selesai;

            jumlah_total++;
        }
    }

    if (jumlah_total != total_kata)
        goto selesai;

    /*memastikan tidak ada data tambahan di akhir file*/
    if (fgetc(fp) != EOF)
        goto selesai;

    /* Data baru disalin jika seluruh proses berhasil */
    if (fclose(fp) != 0) {
        free(sementara);
        return 0;
    }

    *hasil = *sementara;
    berhasil = 1;

    printf("Data berhasil dibaca dari file biner!\n");

    free(sementara);
    return berhasil;

selesai:
    fclose(fp);
    free(sementara);
    return 0;
}
