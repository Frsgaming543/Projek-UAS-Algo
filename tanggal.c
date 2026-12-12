#include <stdio.h>
#include "data.h"
#include "tanggal.h"
#include "input.h"

/* ================== MODUL TANGGAL ==================
 * Tanggal diubah menjadi "nomor hari": 1 Januari tahun 1 = nomor 1.
 * Dengan nomor ini, hari dalam seminggu dan awal minggu (Senin)
 * dapat dihitung dengan operasi bilangan bulat biasa.
 */

int kabisat(int tahun)
{
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int hariDalamBulan(int bulan, int tahun)
{
    static const int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (bulan == 2 && kabisat(tahun))
        return 29;
    return hari[bulan - 1];
}

int tanggalValid(int d, int m, int y)
{
    return y >= TAHUN_MIN && y <= TAHUN_MAX && m >= 1 && m <= 12 &&
           d >= 1 && d <= hariDalamBulan(m, y);
}

int nomorHari(int d, int m, int y)
{
    int yy = y - 1, b;
    int nomor = 365 * yy + yy / 4 - yy / 100 + yy / 400 + d;

    for (b = 1; b < m; b++)
        nomor += hariDalamBulan(b, y);
    return nomor;
}

/* 1 = Senin ... 7 = Minggu (1 Januari tahun 1 adalah hari Senin) */
int hariKe(int nomor)
{
    return (nomor - 1) % 7 + 1;
}

void tanggalDariNomor(int nomor, int *d, int *m, int *y)
{
    int tahun = nomor / 366, bulan = 1;

    if (tahun < 1)
        tahun = 1;
    while (nomorHari(1, 1, tahun) > nomor)
        tahun--;
    while (nomorHari(1, 1, tahun + 1) <= nomor)
        tahun++;
    while (bulan < 12 && nomorHari(1, bulan + 1, tahun) <= nomor)
        bulan++;
    *y = tahun;
    *m = bulan;
    *d = nomor - nomorHari(1, bulan, tahun) + 1;
}

const char *namaHari(int hari)
{
    static const char *nama[7] = {"Senin", "Selasa", "Rabu", "Kamis",
                                  "Jumat", "Sabtu", "Minggu"};
    return nama[hari - 1];
}

/* Meminta tanggal, bulan, tahun; mengulang jika tanggal tidak ada di kalender */
void bacaTanggal(int *d, int *m, int *y)
{
    while (1) {
        *d = bacaAngka("Tanggal (1-31)   : ", 1, 31);
        *m = bacaAngka("Bulan (1-12)     : ", 1, 12);
        *y = bacaAngka("Tahun            : ", TAHUN_MIN, TAHUN_MAX);
        if (tanggalValid(*d, *m, *y))
            return;
        printf("  Tanggal %d-%d-%d tidak ada di kalender. Ulangi.\n", *d, *m, *y);
    }
}
