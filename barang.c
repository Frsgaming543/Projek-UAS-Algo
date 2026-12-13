/* barang.c : Modul A - manajemen barang */
#include <stdio.h>
#include <string.h>
#include "toko.h"

tesss

/* Mencari posisi barang di array. Hasil -1 berarti tidak ada. */
int cariIndeks(const struct Toko *t, const char *kode)
{
    int i;

    for (i = 0; i < t->jumlahBarang; i++)
        if (strcmp(t->barang[i].kode, kode) == 0)
            return i;
    return -1;
}

/* Menampilkan barang nomor 'dari' sampai 'sampai - 1' sebagai tabel */
void tampilBarang(const struct Toko *t, int dari, int sampai)
{
    int i;

    if (t->jumlahBarang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }
    printf("\n%-10s %-39s %10s %7s\n", "Kode", "Nama", "Harga", "Stok");
    printf("---------------------------------------------------------------------\n");
    for (i = dari; i < sampai; i++)
        printf("%-10s %-39s %10d %7d\n", t->barang[i].kode, t->barang[i].nama,
               t->barang[i].harga, t->barang[i].stok);
}

void cariBarang(const struct Toko *t)
{
    char kode[10];
    int i;

    bacaKode(kode);
    i = cariIndeks(t, kode);
    if (i == -1)
        printf("Barang tidak ditemukan.\n");
    else
        tampilBarang(t, i, i + 1);                  /* tampilkan satu barang saja */
}

static void tambahBarang(struct Toko *t)
{
    struct Barang *b;

    if (t->jumlahBarang >= MAX_BARANG) {
        printf("Data barang sudah penuh (maksimal %d).\n", MAX_BARANG);
        return;
    }
    b = &t->barang[t->jumlahBarang];                /* b menunjuk ke tempat kosong berikutnya */
    bacaKode(b->kode);
    if (cariIndeks(t, b->kode) != -1) {
        printf("Kode %s sudah dipakai.\n", b->kode);
        return;
    }
    bacaTeks("Nama barang : ", b->nama, sizeof(b->nama));
    b->harga = bacaAngka("Harga       : ", 0, MAX_HARGA);
    b->stok = bacaAngka("Stok        : ", 0, MAX_STOK);
    t->jumlahBarang++;
    printf("Barang berhasil ditambahkan.\n");
}

static void ubahBarang(struct Toko *t)
{
    char kode[10];
    int i, pilihan;

    bacaKode(kode);
    i = cariIndeks(t, kode);
    if (i == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }
    tampilBarang(t, i, i + 1);
    printf("\n1. Ubah harga\n2. Ubah stok\n0. Batal\n");
    pilihan = bacaAngka("Pilih: ", 0, 2);
    if (pilihan == 1)
        t->barang[i].harga = bacaAngka("Harga baru : ", 0, MAX_HARGA);
    else if (pilihan == 2)
        t->barang[i].stok = bacaAngka("Stok baru  : ", 0, MAX_STOK);
    if (pilihan != 0)
        printf("Data berhasil diubah.\n");
}

void menuBarang(struct Toko *t)
{
    int pilihan;

    do {
        printf("\n--- KELOLA BARANG ---\n");
        printf("1. Tambah barang\n2. Tampilkan semua barang\n");
        printf("3. Cari barang\n4. Ubah harga/stok\n0. Kembali\n");
        pilihan = bacaAngka("Pilih: ", 0, 4);
        switch (pilihan) {
        case 1: tambahBarang(t); break;
        case 2: tampilBarang(t, 0, t->jumlahBarang); break;
        case 3: cariBarang(t); break;
        case 4: ubahBarang(t); break;
        }
    } while (pilihan != 0);
}
