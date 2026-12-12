#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "data.h"
#include "input.h"

/* ===================== VALIDASI INPUT ===================== */

/* Membaca satu baris. Sisa karakter yang kepanjangan dibuang. */
void bacaBaris(const char *pesan, char *hasil, int ukuran)
{
    int c;

    printf("%s", pesan);
    fflush(stdout);
    if (fgets(hasil, ukuran, stdin) == NULL) {
        printf("\nInput berakhir, program ditutup.\n");
        exit(0);
    }
    if (strchr(hasil, '\n') != NULL) {
        hasil[strcspn(hasil, "\n")] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

/* Membaca bilangan bulat dalam rentang min..max */
int bacaAngka(const char *pesan, int min, int max)
{
    char buffer[50];
    char *akhir;
    long nilai;

    while (1) {
        bacaBaris(pesan, buffer, sizeof(buffer));
        nilai = strtol(buffer, &akhir, 10);
        if (akhir != buffer && *akhir == '\0' && nilai >= min && nilai <= max)
            return (int)nilai;
        printf("  Input tidak valid. Masukkan angka %d sampai %d.\n", min, max);
    }
}

/* Membaca teks yang tidak kosong dan tidak mengandung ';' */
void bacaTeks(const char *pesan, char *hasil, int ukuran)
{
    while (1) {
        bacaBaris(pesan, hasil, ukuran);
        if (hasil[0] != '\0' && strchr(hasil, ';') == NULL)
            return;
        printf("  Tidak boleh kosong atau mengandung tanda ';'.\n");
    }
}

/* Kode barang selalu disimpan dalam huruf besar */
void bacaKode(char *kode)
{
    int i;

    bacaTeks("Kode barang : ", kode, 10);
    for (i = 0; kode[i] != '\0'; i++)
        kode[i] = (char)toupper((unsigned char)kode[i]);
}

/* Mengembalikan 1 untuk y dan 0 untuk n (huruf besar/kecil sama saja) */
int bacaYaTidak(const char *pesan)
{
    char jawab[10];

    while (1) {
        bacaBaris(pesan, jawab, sizeof(jawab));
        if (jawab[1] == '\0') {
            if (tolower((unsigned char)jawab[0]) == 'y')
                return 1;
            if (tolower((unsigned char)jawab[0]) == 'n')
                return 0;
        }
        printf("  Jawab dengan y atau n.\n");
    }
}
