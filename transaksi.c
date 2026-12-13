/* transaksi.c : Modul B - transaksi penjualan */
#include <stdio.h>
#include <string.h>
#include "toko.h"

/* Mengisi keranjang belanja. Mengembalikan jumlah jenis barang di keranjang;
 * total harganya dititipkan lewat pointer totalBelanja. */
static int isiKeranjang(const struct Toko *t, struct Transaksi keranjang[], int *totalBelanja)
{
    char kode[10];
    int banyak = 0, i, k, jumlah, sisa, harga;

    *totalBelanja = 0;
    do {
        bacaKode(kode);
        i = cariIndeks(t, kode);
        if (i == -1) {
            printf("Barang tidak ditemukan.\n");
            continue;                               /* lanjut ke pertanyaan "tambah lagi?" */
        }
        harga = t->barang[i].harga;

        for (k = 0; k < banyak; k++)                /* barang ini sudah ada di keranjang? */
            if (strcmp(keranjang[k].kodeBarang, kode) == 0)
                break;
        sisa = t->barang[i].stok;
        if (k < banyak)
            sisa -= keranjang[k].jumlah;            /* kurangi yang sudah dimasukkan */

        printf("%s | Harga %d | Stok tersedia %d\n", t->barang[i].nama, harga, sisa);
        jumlah = bacaAngka("Jumlah      : ", 1, MAX_STOK);

        if (jumlah > sisa) {
            printf("Stok tidak cukup. Barang tidak diproses.\n");
        } else if (*totalBelanja + jumlah * harga > MAX_UANG) {
            printf("Total belanja terlalu besar. Barang tidak diproses.\n");
        } else {
            if (k == banyak) {                      /* barang baru di keranjang */
                strcpy(keranjang[k].kodeBarang, kode);
                keranjang[k].jumlah = 0;
                keranjang[k].total = 0;
                banyak++;
            }
            keranjang[k].jumlah += jumlah;
            keranjang[k].total += jumlah * harga;
            *totalBelanja += jumlah * harga;
        }
    } while (bacaYaTidak("Tambah barang lagi? (y/n): "));

    return banyak;
}

static void cetakStruk(const struct Toko *t, const struct Transaksi keranjang[], int banyak,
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
        i = cariIndeks(t, keranjang[k].kodeBarang);
        printf("%-30.30s %6d %14d\n", t->barang[i].nama, keranjang[k].jumlah, keranjang[k].total);
    }
    printf("------------------------------------------------------\n");
    printf("%-37s %14d\n", "TOTAL", total);
    printf("%-37s %14d\n", "Uang bayar", bayar);
    printf("%-37s %14d\n", "Kembalian", bayar - total);
    printf("======================================================\n");
}

void transaksiPenjualan(struct Toko *t, const char *kasir)
{
    struct Transaksi keranjang[MAX_BARANG];         /* belanjaan transaksi ini saja */
    FILE *fRiwayat, *fTanggal;
    char tanggal[40];
    int banyak, total, bayar, id, i, k, h;
    int tgl, bln, thn, hari, senin;

    if (t->jumlahBarang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    /* 1. Tanggal -> hari (1-7) dan tanggal Senin minggu itu */
    printf("\nTanggal transaksi\n");
    bacaTanggal(&tgl, &bln, &thn);
    hari = hariKe(nomorHari(tgl, bln, thn));
    senin = awalMinggu(nomorHari(tgl, bln, thn));
    sprintf(tanggal, "%s, %02d-%02d-%d", namaHari(hari), tgl, bln, thn);
    printf("%s\n", tanggal);

    /* 2. Isi keranjang */
    tampilBarang(t, 0, t->jumlahBarang);
    banyak = isiKeranjang(t, keranjang, &total);
    if (banyak == 0) {
        printf("Tidak ada barang yang dibeli.\n");
        return;
    }

    /* 3. Pembayaran (ketik 0 untuk batal) */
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

    /* 4. Buka file lebih dulu. Jika gagal, batal sebelum stok diubah. */
    id = idBerikutnya();
    fRiwayat = fopen(FILE_RIWAYAT, "a");
    fTanggal = fopen(FILE_TANGGAL, "a");
    if (fRiwayat == NULL || fTanggal == NULL) {
        if (fRiwayat != NULL) fclose(fRiwayat);
        if (fTanggal != NULL) fclose(fTanggal);
        printf("File riwayat tidak bisa dibuka. Transaksi dibatalkan.\n");
        return;
    }

    /* 5. Transaksi di minggu yang lebih baru: matriks dimulai dari nol */
    if (t->mingguAktif == 0 || senin > t->mingguAktif) {
        for (i = 0; i < MAX_BARANG; i++)
            for (h = 0; h < JUMLAH_HARI; h++)
                t->penjualan[i][h] = 0;
        t->mingguAktif = senin;
        printf("Minggu baru dimulai, matriks penjualan dikosongkan.\n");
    }

    /* 6. Kurangi stok, isi matriks, catat riwayat */
    for (k = 0; k < banyak; k++) {
        keranjang[k].idTransaksi = id;
        keranjang[k].hari = hari;
        i = cariIndeks(t, keranjang[k].kodeBarang);
        t->barang[i].stok -= keranjang[k].jumlah;
        if (senin == t->mingguAktif)                /* hanya jika masih minggu yang dicatat */
            t->penjualan[i][hari - 1] += keranjang[k].jumlah;
        fprintf(fRiwayat, "%d;%s;%d;%d;%d\n", id, keranjang[k].kodeBarang,
                keranjang[k].jumlah, keranjang[k].total, hari);
    }
    fprintf(fTanggal, "%d;%d;%d;%d\n", id, tgl, bln, thn);
    fclose(fRiwayat);
    fclose(fTanggal);

    cetakStruk(t, keranjang, banyak, total, bayar, tanggal, kasir);
    simpanData(t);                                  /* langsung simpan agar data selalu cocok */
}
