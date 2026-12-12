#include <stdio.h>
#include <string.h>
#include "data.h"
#include "barang.h"
#include "input.h"

/* ================= MODUL A: KELOLA BARANG ================= */

/* Mengembalikan indeks barang, atau -1 jika tidak ada */
int cariIndeks(const struct Barang barang[], int n, const char *kode)
{
    int i;

    for (i = 0; i < n; i++)
        if (strcmp(barang[i].kode, kode) == 0)
            return i;
    return -1;
}

void tambahBarang(struct Barang barang[], int penjualan[][JUMLAH_HARI], int *n)
{
    struct Barang baru;
    int h;

    if (*n >= MAX_BARANG) {
        printf("Data barang sudah penuh (maksimal %d).\n", MAX_BARANG);
        return;
    }
    bacaKode(baru.kode);
    if (cariIndeks(barang, *n, baru.kode) != -1) {
        printf("Kode %s sudah dipakai.\n", baru.kode);
        return;
    }
    bacaTeks("Nama barang : ", baru.nama, sizeof(baru.nama));
    baru.harga = bacaAngka("Harga       : ", 0, MAX_HARGA);
    baru.stok = bacaAngka("Stok        : ", 0, MAX_STOK);

    barang[*n] = baru;
    for (h = 0; h < JUMLAH_HARI; h++)
        penjualan[*n][h] = 0;
    (*n)++;
    printf("Barang berhasil ditambahkan.\n");
}

void cetakJudulTabel(void)
{
    printf("\n%-10s %-39s %10s %7s\n", "Kode", "Nama", "Harga", "Stok");
    printf("---------------------------------------------------------------------\n");
}

void cetakBarang(const struct Barang *b)
{
    printf("%-10s %-39s %10d %7d\n", b->kode, b->nama, b->harga, b->stok);
}

void tampilBarang(const struct Barang barang[], int n)
{
    int i;

    if (n == 0) {
        printf("Belum ada data barang.\n");
        return;
    }
    cetakJudulTabel();
    for (i = 0; i < n; i++)
        cetakBarang(&barang[i]);
}

void cariBarang(const struct Barang barang[], int n)
{
    char kode[10];
    int i;

    bacaKode(kode);
    i = cariIndeks(barang, n, kode);
    if (i == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }
    cetakJudulTabel();
    cetakBarang(&barang[i]);
}

void ubahBarang(struct Barang barang[], int n)
{
    char kode[10];
    int i, pilihan;

    bacaKode(kode);
    i = cariIndeks(barang, n, kode);
    if (i == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }
    cetakJudulTabel();
    cetakBarang(&barang[i]);
    printf("\n1. Ubah harga\n2. Ubah stok\n0. Batal\n");
    pilihan = bacaAngka("Pilih: ", 0, 2);
    if (pilihan == 1)
        barang[i].harga = bacaAngka("Harga baru: ", 0, MAX_HARGA);
    else if (pilihan == 2)
        barang[i].stok = bacaAngka("Stok baru : ", 0, MAX_STOK);
    if (pilihan != 0)
        printf("Data berhasil diubah.\n");
}

void menuBarang(struct Barang barang[], int penjualan[][JUMLAH_HARI], int *n)
{
    int pilihan;

    do {
        printf("\n--- KELOLA BARANG ---\n");
        printf("1. Tambah barang\n2. Tampilkan semua barang\n");
        printf("3. Cari barang\n4. Ubah harga/stok\n0. Kembali\n");
        pilihan = bacaAngka("Pilih: ", 0, 4);
        switch (pilihan) {
        case 1: tambahBarang(barang, penjualan, n); break;
        case 2: tampilBarang(barang, *n); break;
        case 3: cariBarang(barang, *n); break;
        case 4: ubahBarang(barang, *n); break;
        }
    } while (pilihan != 0);
}
