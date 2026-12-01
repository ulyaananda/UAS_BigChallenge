#ifndef PROCESSING_H
#define PROCESSING_H


#define JUMLAH_ABJAD        26     
#define MIN_PANJANG_KATA     4     
#define MAX_PANJANG_KATA   100     
#define MAX_KATA_PER_ABJAD 2000    


typedef struct {
    char kata[MAX_PANJANG_KATA + 1];  
    int  panjang;                     
    int  frekuensi;                   
} DataKata;

typedef struct {
    char     abjad;                       
    int      jumlah;                      
    DataKata daftar[MAX_KATA_PER_ABJAD];  
} KelompokAbjad;


typedef struct {
    KelompokAbjad kelompok[JUMLAH_ABJAD]; 
    int           total_unik;             
} HasilData;


void siapkan_data(HasilData *hasil);
int proses_file(const char *nama_file, HasilData *hasil);
int bersihkan_kata(char *kata);
int tambah_kata(HasilData *hasil, char *kata);

#endif