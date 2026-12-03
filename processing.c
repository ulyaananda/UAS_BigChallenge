
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "processing.h"

#define MAX_BARIS   100000
#define MAX_TAG     50

#define TAG_LAIN         0
#define TAG_BODY_BUKA    1
#define TAG_BODY_TUTUP   2
#define TAG_URL_BUKA     3
#define TAG_URL_TUTUP    4
#define TAG_TITLE_BUKA   5
#define TAG_TITLE_TUTUP  6


/* Mengisi nilai awal semua kelompok abjad */
void siapkan_data(HasilData *hasil)
{
    int i;

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        hasil->kelompok[i].abjad = 'a' + i;
        hasil->kelompok[i].jumlah = 0;
    }

    hasil->total_unik = 0;
}


/* Membersihkan teks dan mengubah huruf menjadi kecil */
int bersihkan_kata(char *kata)
{
    int i;
    int jumlah_huruf = 0;

    for (i = 0; kata[i] != '\0'; i++) {
        if (kata[i] >= 'A' && kata[i] <= 'Z') {
            kata[i] = tolower((unsigned char)kata[i]);
        }

        if (kata[i] >= 'a' && kata[i] <= 'z') {
            jumlah_huruf++;
        } else {
            kata[i] = ' ';
        }
    }

    return jumlah_huruf;
}


/* Menambahkan kata dan menghitung frekuensinya */
int tambah_kata(HasilData *hasil, char *kata)
{
    int indeks;
    int i;
    int n;
    int panjang;

    panjang = strlen(kata);

    if (panjang < MIN_PANJANG_KATA ||
        panjang > MAX_PANJANG_KATA) {
        return 0;
    }

    indeks = kata[0] - 'a';

    if (indeks < 0 || indeks >= JUMLAH_ABJAD) {
        return 0;
    }

    n = hasil->kelompok[indeks].jumlah;

    /* Memeriksa apakah kata sudah pernah ditemukan */
    for (i = 0; i < n; i++) {
        if (strcmp(hasil->kelompok[indeks].daftar[i].kata, kata) == 0) {
            hasil->kelompok[indeks].daftar[i].frekuensi++;
            return 1;
        }
    }

    /* Memeriksa kapasitas array */
    if (n >= MAX_KATA_PER_ABJAD) {
        return 0;
    }

    strcpy(hasil->kelompok[indeks].daftar[n].kata, kata);
    hasil->kelompok[indeks].daftar[n].panjang = panjang;
    hasil->kelompok[indeks].daftar[n].frekuensi = 1;

    hasil->kelompok[indeks].jumlah++;
    hasil->total_unik++;

    return 1;
}


/* Menentukan jenis tag */
static int jenis_tag(char *tag)
{
    int i;

    for (i = 0; tag[i] != '\0' &&
                tag[i] != ' ' &&
                tag[i] != '\t' &&
                tag[i] != '\n' &&
                tag[i] != '\r'; i++) {
    }

    tag[i] = '\0';

    if (strcmp(tag, "body") == 0)
        return TAG_BODY_BUKA;

    if (strcmp(tag, "/body") == 0)
        return TAG_BODY_TUTUP;

    if (strcmp(tag, "url") == 0)
        return TAG_URL_BUKA;

    if (strcmp(tag, "/url") == 0)
        return TAG_URL_TUTUP;

    if (strcmp(tag, "title") == 0)
        return TAG_TITLE_BUKA;

    if (strcmp(tag, "/title") == 0)
        return TAG_TITLE_TUTUP;

    return TAG_LAIN;
}


/* Memecah teks menjadi kata */
static void proses_teks(char *teks, HasilData *hasil)
{
    char *kata;

    bersihkan_kata(teks);

    kata = strtok(teks, " \t\r\n");

    while (kata != NULL) {

        if (strlen(kata) >= MIN_PANJANG_KATA &&
            strlen(kata) <= MAX_PANJANG_KATA) {

            if (tambah_kata(hasil, kata) == 0) {
                printf("Peringatan: kata \"%s\" tidak dapat disimpan.\n", kata);
            }
        }

        kata = strtok(NULL, " \t\r\n");
    }
}


/* Membaca file teks dan menghimpun kata */
int proses_file(const char *nama_file, HasilData *hasil)
{
    FILE *fp;

    char baris[MAX_BARIS];
    char teks[MAX_BARIS];
    char tag[MAX_TAG];

    int panjang_tag = 0;
    int panjang_teks;
    int dalam_tag = 0;
    int dalam_body = 0;
    int dalam_url = 0;
    int dalam_title = 0;

    int i;
    char c;
    char berikutnya;

    fp = fopen(nama_file, "r");

    if (fp == NULL) {
        printf("Error: file \"%s\" tidak dapat dibuka.\n", nama_file);
        return 0;
    }

    while (fgets(baris, MAX_BARIS, fp) != NULL) {

        panjang_teks = 0;

        for (i = 0; baris[i] != '\0'; i++) {

            c = baris[i];
            berikutnya = baris[i + 1];

            if (dalam_tag == 1) {

                if (c == '>') {

                    tag[panjang_tag] = '\0';
                    dalam_tag = 0;

                    switch (jenis_tag(tag)) {

                        case TAG_BODY_BUKA:
                            dalam_body = 1;
                            dalam_url = 0;
                            dalam_title = 0;
                            break;

                        case TAG_BODY_TUTUP:
                            dalam_body = 0;
                            dalam_url = 0;
                            dalam_title = 0;
                            break;

                        case TAG_URL_BUKA:
                            dalam_url = 1;
                            break;

                        case TAG_URL_TUTUP:
                            dalam_url = 0;
                            break;

                        case TAG_TITLE_BUKA:
                            dalam_title = 1;
                            break;

                        case TAG_TITLE_TUTUP:
                            dalam_title = 0;
                            break;

                        default:
                            break;
                    }

                } else if (panjang_tag < MAX_TAG - 1) {

                    if (c >= 'A' && c <= 'Z') {
                        c = tolower((unsigned char)c);
                    }

                    tag[panjang_tag] = c;
                    panjang_tag++;
                }

            } else if (c == '<' &&
                       ((berikutnya >= 'a' && berikutnya <= 'z') ||
                        (berikutnya >= 'A' && berikutnya <= 'Z') ||
                        berikutnya == '/' || berikutnya == '!')) {

                dalam_tag = 1;
                panjang_tag = 0;

                if (dalam_body == 1 &&
                    dalam_url == 0 &&
                    dalam_title == 0 &&
                    panjang_teks < MAX_BARIS - 1) {

                    teks[panjang_teks] = ' ';
                    panjang_teks++;
                }

            } else if (dalam_body == 1 &&
                       dalam_url == 0 &&
                       dalam_title == 0) {

                if (panjang_teks < MAX_BARIS - 1) {
                    teks[panjang_teks] = c;
                    panjang_teks++;
                }
            }
        }

        teks[panjang_teks] = '\0';

        proses_teks(teks, hasil);
    }

    fclose(fp);

    return 1;
}
