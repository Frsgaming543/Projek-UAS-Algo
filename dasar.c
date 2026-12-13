/*
 * dasar.c : fungsi dasar yang dipakai semua file lain.
 *   Bagian 1 - Input dari keyboard (dengan validasi)
 *   Bagian 2 - Tanggal (hari dalam seminggu, awal minggu)
 *   Bagian 3 - Membaca dan menyimpan file (Modul D)
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "toko.h"

/* ================= BAGIAN 1: INPUT ================= */

/* Membaca satu baris teks. Kelebihan ketikan dibuang. */
void bacaBaris(const char *pesan, char *hasil, int ukuran)
{
    int c;

    printf("%s", pesan);
    fflush(stdout);
    if (fgets(hasil, ukuran, stdin) == NULL) {      /* input habis (Ctrl+Z) */
        printf("\nInput berakhir, program ditutup.\n");
        exit(0);
    }
    if (strchr(hasil, '\n') == NULL)                /* ketikan lebih panjang dari ukuran */
        while ((c = getchar()) != '\n' && c != EOF) { }
    hasil[strcspn(hasil, "\n")] = '\0';             /* buang Enter di akhir */
}

/* Membaca angka bulat antara min dan max. Mengulang sampai benar. */
int bacaAngka(const char *pesan, int min, int max)
{
    char teks[50];
    char *sisa;
    long nilai;

    while (1) {
        bacaBaris(pesan, teks, sizeof(teks));
        nilai = strtol(teks, &sisa, 10);
        /* sisa == teks : tidak ada angka.  *sisa != 0 : ada huruf setelah angka */
        if (sisa != teks && *sisa == '\0' && nilai >= min && nilai <= max)
            return (int)nilai;
        printf("  Input tidak valid. Masukkan angka %d sampai %d.\n", min, max);
    }
}

/* Membaca teks yang tidak kosong dan tanpa tanda ';' (pemisah kolom di file) */
void bacaTeks(const char *pesan, char *hasil, int ukuran)
{
    while (1) {
        bacaBaris(pesan, hasil, ukuran);
        if (hasil[0] != '\0' && strchr(hasil, ';') == NULL)
            return;
        printf("  Tidak boleh kosong atau mengandung tanda ';'.\n");
    }
}

/* Membaca kode barang, otomatis diubah ke huruf besar (b001 -> B001) */
void bacaKode(char *kode)
{
    int i;

    bacaTeks("Kode barang : ", kode, 10);
    for (i = 0; kode[i] != '\0'; i++)
        kode[i] = (char)toupper((unsigned char)kode[i]);
}

/* Mengembalikan 1 untuk y dan 0 untuk n */
int bacaYaTidak(const char *pesan)
{
    char jawab[10];

    while (1) {
        bacaBaris(pesan, jawab, sizeof(jawab));
        if (jawab[1] == '\0' && tolower((unsigned char)jawab[0]) == 'y')
            return 1;
        if (jawab[1] == '\0' && tolower((unsigned char)jawab[0]) == 'n')
            return 0;
        printf("  Jawab dengan y atau n.\n");
    }
}

/* ================= BAGIAN 2: TANGGAL =================
 * Setiap tanggal diubah menjadi "nomor hari" (1 Januari tahun 1 = nomor 1).
 * Dengan nomor itu, hari dalam seminggu dan awal minggu mudah dihitung. */

int hariDalamBulan(int bulan, int tahun)
{
    int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;

    if (bulan == 2 && kabisat)
        return 29;
    return hari[bulan - 1];
}

int tanggalValid(int d, int m, int y)
{
    return y >= TAHUN_MIN && y <= TAHUN_MAX && m >= 1 && m <= 12 &&
           d >= 1 && d <= hariDalamBulan(m, y);
}

/* Jumlah hari sejak 1 Januari tahun 1 sampai tanggal ini */
int nomorHari(int d, int m, int y)
{
    int yy = y - 1, b;
    int nomor = 365 * yy + yy / 4 - yy / 100 + yy / 400 + d;   /* hari di tahun-tahun sebelumnya */

    for (b = 1; b < m; b++)                                    /* hari di bulan-bulan sebelumnya */
        nomor += hariDalamBulan(b, y);
    return nomor;
}

/* 1 = Senin ... 7 = Minggu (1 Januari tahun 1 adalah hari Senin) */
int hariKe(int nomor)
{
    return (nomor - 1) % 7 + 1;
}

/* Nomor hari Senin pada minggu yang memuat tanggal ini */
int awalMinggu(int nomor)
{
    return nomor - (hariKe(nomor) - 1);
}

/* Kebalikan nomorHari: dari nomor menjadi tanggal, bulan, tahun */
void tanggalDariNomor(int nomor, int *d, int *m, int *y)
{
    int tahun = nomor / 366, bulan = 1;

    if (tahun < 1)
        tahun = 1;
    while (nomorHari(1, 1, tahun) > nomor)          /* turun jika terlalu besar */
        tahun--;
    while (nomorHari(1, 1, tahun + 1) <= nomor)     /* naik jika terlalu kecil */
        tahun++;
    while (bulan < 12 && nomorHari(1, bulan + 1, tahun) <= nomor)
        bulan++;
    *y = tahun;
    *m = bulan;
    *d = nomor - nomorHari(1, bulan, tahun) + 1;
}

const char *namaHari(int hari)
{
    const char *nama[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};

    return nama[hari - 1];
}

/* Meminta tanggal, bulan, tahun. Mengulang jika tanggalnya tidak ada di kalender. */
void bacaTanggal(int *d, int *m, int *y)
{
    while (1) {
        *d = bacaAngka("Tanggal (1-31) : ", 1, 31);
        *m = bacaAngka("Bulan (1-12)   : ", 1, 12);
        *y = bacaAngka("Tahun          : ", TAHUN_MIN, TAHUN_MAX);
        if (tanggalValid(*d, *m, *y))
            return;
        printf("  Tanggal %d-%d-%d tidak ada di kalender. Ulangi.\n", *d, *m, *y);
    }
}

/* ================= BAGIAN 3: FILE (MODUL D) ================= */

/* ----- membaca: semua fungsi muat mengembalikan 1 (aman) atau 0 (file rusak) ----- */

static int muatBarang(struct Toko *t)
{
    FILE *f;
    char baris[150];
    int i, jumlah;

    f = fopen(FILE_BARANG, "r");
    if (f == NULL)                                  /* file belum ada: mulai dari kosong */
        return 1;
    if (fgets(baris, sizeof(baris), f) == NULL || sscanf(baris, "%d", &jumlah) != 1 ||
        jumlah < 0 || jumlah > MAX_BARANG) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < jumlah; i++) {
        /* %[^;] = baca semua huruf sampai ketemu ';' (nama boleh berspasi) */
        if (fgets(baris, sizeof(baris), f) == NULL ||
            sscanf(baris, "%9[^;];%39[^;];%d;%d", t->barang[i].kode, t->barang[i].nama,
                   &t->barang[i].harga, &t->barang[i].stok) != 4) {
            fclose(f);
            return 0;
        }
    }
    t->jumlahBarang = jumlah;
    fclose(f);
    return 1;
}

static int muatPenjualan(struct Toko *t)
{
    FILE *f;
    int i, h, jumlah;

    f = fopen(FILE_PENJUALAN, "r");
    if (f == NULL)
        return 1;
    if (fscanf(f, "%d", &jumlah) != 1 || jumlah < 0 || jumlah > t->jumlahBarang) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < jumlah; i++)
        for (h = 0; h < JUMLAH_HARI; h++)
            if (fscanf(f, "%d", &t->penjualan[i][h]) != 1) {
                fclose(f);
                return 0;
            }
    fclose(f);
    return 1;
}

static int muatMinggu(struct Toko *t)
{
    FILE *f;
    int d, m, y;

    f = fopen(FILE_MINGGU, "r");
    if (f == NULL)
        return 1;
    if (fscanf(f, "%d %d %d", &d, &m, &y) != 3 || !tanggalValid(d, m, y) ||
        hariKe(nomorHari(d, m, y)) != 1) {          /* harus tanggal hari Senin */
        fclose(f);
        return 0;
    }
    t->mingguAktif = nomorHari(d, m, y);
    fclose(f);
    return 1;
}

/* Membaca satu baris "username;password". Mengembalikan 1 jika formatnya benar. */
static int bacaAkun(const char *baris, struct Akun *a)
{
    return sscanf(baris, "%19[^;];%19[^;]", a->username, a->password) == 2;
}

static int muatAkun(struct Toko *t)
{
    FILE *f;
    char baris[100];

    f = fopen(FILE_OWNER, "r");
    if (f == NULL) {                                /* belum ada: buat akun owner bawaan */
        strcpy(t->owner.username, "owner");
        strcpy(t->owner.password, "owner123");
        f = fopen(FILE_OWNER, "w");
        if (f == NULL)
            return 0;
        fprintf(f, "%s;%s\n", t->owner.username, t->owner.password);
        fclose(f);
        printf("File %s dibuat. Login owner: owner / owner123\n", FILE_OWNER);
    } else {
        baris[0] = '\0';
        fgets(baris, sizeof(baris), f);
        fclose(f);
        baris[strcspn(baris, "\r\n")] = '\0';
        if (!bacaAkun(baris, &t->owner))
            return 0;
    }

    f = fopen(FILE_KASIR, "r");
    if (f == NULL)
        return 1;
    while (fgets(baris, sizeof(baris), f) != NULL) {
        baris[strcspn(baris, "\r\n")] = '\0';
        if (baris[0] == '\0')                       /* lewati baris kosong */
            continue;
        if (t->jumlahKasir >= MAX_KASIR || !bacaAkun(baris, &t->kasir[t->jumlahKasir])) {
            fclose(f);
            return 0;
        }
        t->jumlahKasir++;
    }
    fclose(f);
    return 1;
}

/* Memuat semua data saat program dimulai */
int muatData(struct Toko *t)
{
    memset(t, 0, sizeof(*t));                       /* semua angka 0, semua teks kosong */
    return muatBarang(t) && muatPenjualan(t) && muatMinggu(t) && muatAkun(t);
}

/* ----- menyimpan ----- */

/* Menyimpan barang, matriks, minggu aktif, dan akun kasir. 1 = berhasil. */
int simpanData(const struct Toko *t)
{
    FILE *f;
    int i, h, d, m, y;

    f = fopen(FILE_BARANG, "w");
    if (f == NULL) {
        printf("Gagal menyimpan %s\n", FILE_BARANG);
        return 0;
    }
    fprintf(f, "%d\n", t->jumlahBarang);
    for (i = 0; i < t->jumlahBarang; i++)
        fprintf(f, "%s;%s;%d;%d\n", t->barang[i].kode, t->barang[i].nama,
                t->barang[i].harga, t->barang[i].stok);
    fclose(f);

    f = fopen(FILE_PENJUALAN, "w");
    if (f == NULL) {
        printf("Gagal menyimpan %s\n", FILE_PENJUALAN);
        return 0;
    }
    fprintf(f, "%d\n", t->jumlahBarang);
    for (i = 0; i < t->jumlahBarang; i++) {
        for (h = 0; h < JUMLAH_HARI; h++)
            fprintf(f, "%d ", t->penjualan[i][h]);
        fprintf(f, "\n");
    }
    fclose(f);

    if (t->mingguAktif > 0) {
        f = fopen(FILE_MINGGU, "w");
        if (f == NULL) {
            printf("Gagal menyimpan %s\n", FILE_MINGGU);
            return 0;
        }
        tanggalDariNomor(t->mingguAktif, &d, &m, &y);
        fprintf(f, "%d %d %d\n", d, m, y);
        fclose(f);
    }

    f = fopen(FILE_KASIR, "w");
    if (f == NULL) {
        printf("Gagal menyimpan %s\n", FILE_KASIR);
        return 0;
    }
    for (i = 0; i < t->jumlahKasir; i++)
        fprintf(f, "%s;%s\n", t->kasir[i].username, t->kasir[i].password);
    fclose(f);
    return 1;
}

/* ----- riwayat transaksi ----- */

/* Membaca satu baris riwayat: id;kode;jumlah;total;hari. 1 jika berhasil. */
int bacaRiwayat(FILE *f, struct Transaksi *tr)
{
    return fscanf(f, "%d;%9[^;];%d;%d;%d", &tr->idTransaksi, tr->kodeBarang,
                  &tr->jumlah, &tr->total, &tr->hari) == 5;
}

/* Membaca satu baris tanggal_transaksi.txt: id;tanggal;bulan;tahun */
int bacaTanggalTransaksi(FILE *f, int *id, int *nomor)
{
    int d, m, y;

    if (fscanf(f, "%d;%d;%d;%d", id, &d, &m, &y) != 4 || !tanggalValid(d, m, y))
        return 0;
    *nomor = nomorHari(d, m, y);
    return 1;
}

/* Nomor transaksi baru = nomor terbesar di riwayat + 1 */
int idBerikutnya(void)
{
    FILE *f;
    struct Transaksi tr;
    int terbesar = 0;

    f = fopen(FILE_RIWAYAT, "r");
    if (f == NULL)
        return 1;
    while (bacaRiwayat(f, &tr))
        if (tr.idTransaksi > terbesar)
            terbesar = tr.idTransaksi;
    fclose(f);
    return terbesar + 1;
}
