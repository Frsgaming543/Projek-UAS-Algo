#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "data.h"

int isiKeranjang(const struct Barang barang[], int n,
                 struct Transaksi keranjang[], int *totalBelanja);
void cetakStruk(const struct Barang barang[], int n,
                const struct Transaksi keranjang[], int banyak,
                int total, int bayar, const char *tanggal, const char *kasir);
void transaksiPenjualan(struct Barang barang[], int penjualan[][JUMLAH_HARI],
                        int n, int *mingguAktif, const char *kasir);

#endif
