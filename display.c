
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
        int batas = kelompok->jumlah;

        if (batas > n) {
            batas = n;
        }

        printf("%c {", kelompok->abjad);

        for (int j = 0; j < batas; j++) {
            printf("%s%s (%d)",
                   (j > 0) ? ", " : "",
                   kelompok->daftar[j].kata,
                   kelompok->daftar[j].frekuensi);
        }

         printf("}\n");
    }
    printf("\nTotal kata unik: %d\n", hasil->total_unik);
}

