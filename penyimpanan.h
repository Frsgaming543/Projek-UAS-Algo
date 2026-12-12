#ifndef PENYIMPANAN_H
#define PENYIMPANAN_H

#include <stdio.h>
#include "data.h"

int simpanData(const struct Barang barang[], int penjualan[][JUMLAH_HARI], int n,
               int mingguAktif);
int muatBarang(struct Barang barang[], int *n);
int muatPenjualan(int penjualan[][JUMLAH_HARI], int n);
int bacaRiwayat(FILE *f, struct Transaksi *t);
int idBerikutnya(void);

int muatMingguAktif(int *senin);
int bacaTanggalTransaksi(FILE *f, int *id, int *nomor);

#endif
