/*
 * toko.h : satu-satunya file header program.
 * Isinya: konstanta, struct, dan daftar fungsi (prototipe) dari semua file .c
 */
#ifndef TOKO_H
#define TOKO_H

#include <stdio.h>

/* ---------- Konstanta ---------- */
#define MAX_BARANG    20            /* jumlah barang maksimal = jumlah baris matriks */
#define MAX_KASIR     20
#define JUMLAH_HARI   7             /* kolom matriks: Senin sampai Minggu */
#define BATAS_STOK    5             /* stok di bawah ini dianggap menipis */
#define MAX_HARGA     1000000
#define MAX_STOK      1000
#define MAX_UANG      1000000000    /* batas total belanja (aman untuk int) */
#define PANJANG_AKUN  20            /* username dan password maksimal 19 huruf */
#define MIN_PASSWORD  4
#define TAHUN_MIN     1900
#define TAHUN_MAX     2100

/* ---------- Nama file ---------- */
#define FILE_BARANG    "barang.txt"
#define FILE_PENJUALAN "penjualan.txt"
#define FILE_RIWAYAT   "riwayat_transaksi.txt"
#define FILE_TANGGAL   "tanggal_transaksi.txt"
#define FILE_MINGGU    "minggu_aktif.txt"
#define FILE_OWNER     "akun_owner.txt"
#define FILE_KASIR     "akun_kasir.txt"
#define FILE_LAPORAN   "laporan_mingguan.txt"

/* ---------- Hasil login ---------- */
#define LOGIN_KELUAR 0
#define PERAN_OWNER  1
#define PERAN_KASIR  2
#define LOGIN_GAGAL  3

/* ---------- Struct ---------- */
struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Transaksi {              /* satu baris riwayat_transaksi.txt */
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari;                   /* 1 = Senin ... 7 = Minggu */
};

struct Akun {
    char username[PANJANG_AKUN];
    char password[PANJANG_AKUN];
};

/* Semua data program dibungkus satu struct, dibuat di main(), lalu
 * dikirim ke fungsi lewat pointer. Tidak ada variabel global. */
struct Toko {
    struct Barang barang[MAX_BARANG];
    int jumlahBarang;
    int penjualan[MAX_BARANG][JUMLAH_HARI];   /* matriks: baris = barang, kolom = hari */
    int mingguAktif;                          /* nomor hari Senin minggu yang dicatat matriks, 0 = belum ada */
    struct Akun owner;
    struct Akun kasir[MAX_KASIR];
    int jumlahKasir;
};

/* ---------- dasar.c : input, tanggal, file ---------- */
void bacaBaris(const char *pesan, char *hasil, int ukuran);
int  bacaAngka(const char *pesan, int min, int max);
void bacaTeks(const char *pesan, char *hasil, int ukuran);
void bacaKode(char *kode);
int  bacaYaTidak(const char *pesan);

int  hariDalamBulan(int bulan, int tahun);
int  tanggalValid(int d, int m, int y);
int  nomorHari(int d, int m, int y);
int  hariKe(int nomor);
int  awalMinggu(int nomor);
void tanggalDariNomor(int nomor, int *d, int *m, int *y);
const char *namaHari(int hari);
void bacaTanggal(int *d, int *m, int *y);

int  muatData(struct Toko *t);
int  simpanData(const struct Toko *t);
int  bacaRiwayat(FILE *f, struct Transaksi *tr);
int  bacaTanggalTransaksi(FILE *f, int *id, int *nomor);
int  idBerikutnya(void);

/* ---------- barang.c : Modul A ---------- */
int  cariIndeks(const struct Toko *t, const char *kode);
void tampilBarang(const struct Toko *t, int dari, int sampai);
void cariBarang(const struct Toko *t);
void menuBarang(struct Toko *t);

/* ---------- transaksi.c : Modul B ---------- */
void transaksiPenjualan(struct Toko *t, const char *kasir);

/* ---------- laporan.c : Modul C ---------- */
void laporanMingguan(const struct Toko *t);

#endif
