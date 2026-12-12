#include <stdio.h>
#include <string.h>
#include "data.h"
#include "transaksi.h"
#include "input.h"
#include "barang.h"
#include "penyimpanan.h"
#include "tanggal.h"

/* ================== MODUL B: TRANSAKSI ================== */

/* Mengisi keranjang belanja, mengembalikan jumlah jenis barang */
int isiKeranjang(const struct Barang barang[], int n,
                 struct Transaksi keranjang[], int *totalBelanja)
{
    char kode[10];
    int banyak = 0, i, k, jumlah, sisa;

    *totalBelanja = 0;
    do {
        bacaKode(kode);
        i = cariIndeks(barang, n, kode);
        if (i == -1) {
            printf("Barang tidak ditemukan.\n");
        } else {
            /* cek apakah barang sudah ada di keranjang */
            for (k = 0; k < banyak; k++)
                if (strcmp(keranjang[k].kodeBarang, kode) == 0)
                    break;
            sisa = barang[i].stok - (k < banyak ? keranjang[k].jumlah : 0);
            printf("%s | Harga %d | Stok tersedia %d\n",
                   barang[i].nama, barang[i].harga, sisa);
            jumlah = bacaAngka("Jumlah      : ", 1, MAX_STOK);

            if (jumlah > sisa) {
                printf("Stok tidak cukup. Barang tidak diproses.\n");
            } else if (barang[i].harga > 0 &&
                       jumlah > (MAX_UANG - *totalBelanja) / barang[i].harga) {
                printf("Total belanja terlalu besar. Barang tidak diproses.\n");
            } else {
                if (k == banyak) {
                    strcpy(keranjang[k].kodeBarang, kode);
                    keranjang[k].jumlah = 0;
                    keranjang[k].total = 0;
                    banyak++;
                }
                keranjang[k].jumlah += jumlah;
                keranjang[k].total += jumlah * barang[i].harga;
                *totalBelanja += jumlah * barang[i].harga;
            }
        }
    } while (bacaYaTidak("Tambah barang lagi? (y/n): "));

    return banyak;
}

void cetakStruk(const struct Barang barang[], int n,
                const struct Transaksi keranjang[], int banyak,
                int total, int bayar, const char *tanggal, const char *kasir)
{
    int k, i;

    printf("\n=================== TOKO SEJAHTERA ===================\n");
    printf("No. Transaksi : %d\n", keranjang[0].idTransaksi);
    printf("Tanggal       : %s\n", tanggal);
    printf("Kasir         : %s\n", kasir);
    printf("------------------------------------------------------\n");
    printf("%-30s %6s %14s\n", "Barang", "Jumlah", "Subtotal");
    for (k = 0; k < banyak; k++) {
        i = cariIndeks(barang, n, keranjang[k].kodeBarang);
        printf("%-30.30s %6d %14d\n", barang[i].nama,
               keranjang[k].jumlah, keranjang[k].total);
    }
    printf("------------------------------------------------------\n");
    printf("%-37s %14d\n", "TOTAL", total);
    printf("%-37s %14d\n", "Uang bayar", bayar);
    printf("%-37s %14d\n", "Kembalian", bayar - total);
    printf("======================================================\n");
}

void transaksiPenjualan(struct Barang barang[], int penjualan[][JUMLAH_HARI],
                        int n, int *mingguAktif, const char *kasir)
{
    struct Transaksi keranjang[MAX_BARANG];
    FILE *fr, *ft;
    char teksTanggal[40];
    int banyak, total, bayar, hari, id, i, k, h;
    int tgl, bln, thn, nomor, senin;

    if (n == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    /* tanggal -> hari dalam seminggu (1-7) dan tanggal Senin minggu itu */
    printf("\nTanggal transaksi\n");
    bacaTanggal(&tgl, &bln, &thn);
    nomor = nomorHari(tgl, bln, thn);
    hari = hariKe(nomor);
    senin = nomor - (hari - 1);
    sprintf(teksTanggal, "%s, %02d-%02d-%d", namaHari(hari), tgl, bln, thn);
    printf("%s\n", teksTanggal);

    tampilBarang(barang, n);
    banyak = isiKeranjang(barang, n, keranjang, &total);
    if (banyak == 0) {
        printf("Tidak ada barang yang dibeli.\n");
        return;
    }

    printf("\nTotal belanja: %d\n", total);
    do {
        bayar = bacaAngka("Uang bayar (0 = batal): ", 0, MAX_UANG);
        if (bayar == 0 && total > 0) {
            printf("Transaksi dibatalkan.\n");
            return;
        }
        if (bayar < total)
            printf("Uang kurang %d.\n", total - bayar);
    } while (bayar < total);

    /* kedua file dibuka dulu sebelum stok diubah */
    id = idBerikutnya();
    fr = fopen(FILE_RIWAYAT, "a");
    if (fr == NULL) {
        printf("File riwayat tidak bisa dibuka. Transaksi dibatalkan.\n");
        return;
    }
    ft = fopen(FILE_TANGGAL, "a");
    if (ft == NULL) {
        fclose(fr);
        printf("File tanggal tidak bisa dibuka. Transaksi dibatalkan.\n");
        return;
    }

    /* transaksi di minggu yang lebih baru: matriks mulai dari nol */
    if (*mingguAktif == 0 || senin > *mingguAktif) {
        for (i = 0; i < MAX_BARANG; i++)
            for (h = 0; h < JUMLAH_HARI; h++)
                penjualan[i][h] = 0;
        *mingguAktif = senin;
        printf("Minggu baru dimulai, matriks penjualan dikosongkan.\n");
    }

    for (k = 0; k < banyak; k++) {
        keranjang[k].idTransaksi = id;
        keranjang[k].hari = hari;
        i = cariIndeks(barang, n, keranjang[k].kodeBarang);
        barang[i].stok -= keranjang[k].jumlah;
        if (senin == *mingguAktif)
            penjualan[i][hari - 1] += keranjang[k].jumlah;
        fprintf(fr, "%d;%s;%d;%d;%d\n", id, keranjang[k].kodeBarang,
                keranjang[k].jumlah, keranjang[k].total, hari);
    }
    fprintf(ft, "%d;%d;%d;%d\n", id, tgl, bln, thn);
    fclose(fr);
    fclose(ft);
    cetakStruk(barang, n, keranjang, banyak, total, bayar, teksTanggal, kasir);

    /* langsung disimpan agar stok selalu sesuai dengan riwayat */
    simpanData(barang, penjualan, n, *mingguAktif);
}
