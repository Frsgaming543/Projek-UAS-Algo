#ifndef LAPORAN_H
#define LAPORAN_H

#include <stdio.h>
#include "data.h"

int totalPerBarang(int matriks[][JUMLAH_HARI], int baris);
int totalPerHari(int matriks[][JUMLAH_HARI], int n, int hari);
void susunMatriksMinggu(const struct Barang barang[], int n, int senin,
                        int matriks[][JUMLAH_HARI], double pendapatan[]);
void tulisLaporan(FILE *out, const struct Barang barang[], int n, int senin,
                  int matriks[][JUMLAH_HARI], const double pendapatan[]);
void laporanMingguan(const struct Barang barang[], int n);

#endif
