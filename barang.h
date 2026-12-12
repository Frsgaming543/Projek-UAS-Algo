#ifndef BARANG_H
#define BARANG_H

#include "data.h"

int cariIndeks(const struct Barang barang[], int n, const char *kode);
void tambahBarang(struct Barang barang[], int penjualan[][JUMLAH_HARI], int *n);
void cetakJudulTabel(void);
void cetakBarang(const struct Barang *b);
void tampilBarang(const struct Barang barang[], int n);
void cariBarang(const struct Barang barang[], int n);
void ubahBarang(struct Barang barang[], int n);
void menuBarang(struct Barang barang[], int penjualan[][JUMLAH_HARI], int *n);

#endif
