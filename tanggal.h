#ifndef TANGGAL_H
#define TANGGAL_H

#include "data.h"

int kabisat(int tahun);
int hariDalamBulan(int bulan, int tahun);
int tanggalValid(int d, int m, int y);
int nomorHari(int d, int m, int y);
int hariKe(int nomor);
void tanggalDariNomor(int nomor, int *d, int *m, int *y);
const char *namaHari(int hari);
void bacaTanggal(int *d, int *m, int *y);

#endif
