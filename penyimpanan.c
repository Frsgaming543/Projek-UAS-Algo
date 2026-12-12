#include <stdio.h>
#include "data.h"
#include "penyimpanan.h"
#include "tanggal.h"

/* ===================== MODUL D: FILE ===================== */

/* Mengembalikan 1 jika berhasil, 0 jika gagal */
int simpanData(const struct Barang barang[], int penjualan[][JUMLAH_HARI], int n,
               int mingguAktif)
{
    FILE *fb, *fp, *fm;
    int i, h, d, m, y;

    fb = fopen(FILE_BARANG, "w");
    if (fb == NULL) {
        printf("Gagal menyimpan %s\n", FILE_BARANG);
        return 0;
    }
    fprintf(fb, "%d\n", n);
    for (i = 0; i < n; i++)
        fprintf(fb, "%s;%s;%d;%d\n", barang[i].kode, barang[i].nama,
                barang[i].harga, barang[i].stok);
    fclose(fb);

    fp = fopen(FILE_PENJUALAN, "w");
    if (fp == NULL) {
        printf("Gagal menyimpan %s\n", FILE_PENJUALAN);
        return 0;
    }
    fprintf(fp, "%d\n", n);
    for (i = 0; i < n; i++) {
        for (h = 0; h < JUMLAH_HARI; h++)
            fprintf(fp, "%d ", penjualan[i][h]);
        fprintf(fp, "\n");
    }
    fclose(fp);

    /* tanggal Senin dari minggu yang sedang dicatat matriks */
    if (mingguAktif > 0) {
        fm = fopen(FILE_MINGGU, "w");
        if (fm == NULL) {
            printf("Gagal menyimpan %s\n", FILE_MINGGU);
            return 0;
        }
        tanggalDariNomor(mingguAktif, &d, &m, &y);
        fprintf(fm, "%d %d %d\n", d, m, y);
        fclose(fm);
    }
    return 1;
}

/* Jika file belum ada, data tetap kosong. Return 0 jika file rusak. */
int muatBarang(struct Barang barang[], int *n)
{
    FILE *f;
    char baris[150];
    int i, jumlah;
    struct Barang b;

    *n = 0;
    f = fopen(FILE_BARANG, "r");
    if (f == NULL)
        return 1;

    if (fgets(baris, sizeof(baris), f) == NULL ||
        sscanf(baris, "%d", &jumlah) != 1 || jumlah < 0 || jumlah > MAX_BARANG) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < jumlah; i++) {
        if (fgets(baris, sizeof(baris), f) == NULL ||
            sscanf(baris, "%9[^;];%39[^;];%d;%d",
                   b.kode, b.nama, &b.harga, &b.stok) != 4) {
            fclose(f);
            return 0;
        }
        barang[i] = b;
    }
    *n = jumlah;
    fclose(f);
    return 1;
}

int muatPenjualan(int penjualan[][JUMLAH_HARI], int n)
{
    FILE *f;
    int i, h, jumlah;

    f = fopen(FILE_PENJUALAN, "r");
    if (f == NULL)
        return 1;

    if (fscanf(f, "%d", &jumlah) != 1 || jumlah < 0 || jumlah > n) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < jumlah; i++) {
        for (h = 0; h < JUMLAH_HARI; h++) {
            if (fscanf(f, "%d", &penjualan[i][h]) != 1) {
                fclose(f);
                return 0;
            }
        }
    }
    fclose(f);
    return 1;
}

/* Membaca satu catatan dari file riwayat */
int bacaRiwayat(FILE *f, struct Transaksi *t)
{
    return fscanf(f, "%d;%9[^;];%d;%d;%d", &t->idTransaksi, t->kodeBarang,
                  &t->jumlah, &t->total, &t->hari) == 5;
}

/* Nomor transaksi berikutnya = nomor terbesar di riwayat + 1 */
int idBerikutnya(void)
{
    FILE *f;
    struct Transaksi t;
    int terbesar = 0;

    f = fopen(FILE_RIWAYAT, "r");
    if (f == NULL)
        return 1;
    while (bacaRiwayat(f, &t))
        if (t.idTransaksi > terbesar)
            terbesar = t.idTransaksi;
    fclose(f);
    return terbesar + 1;
}

/* Membaca tanggal Senin minggu aktif. 0 jika belum ada. Return 0 jika file rusak. */
int muatMingguAktif(int *senin)
{
    FILE *f;
    int d, m, y;

    *senin = 0;
    f = fopen(FILE_MINGGU, "r");
    if (f == NULL)
        return 1;
    if (fscanf(f, "%d %d %d", &d, &m, &y) != 3 || !tanggalValid(d, m, y) ||
        hariKe(nomorHari(d, m, y)) != 1) {
        fclose(f);
        return 0;
    }
    *senin = nomorHari(d, m, y);
    fclose(f);
    return 1;
}

/* Membaca satu catatan dari tanggal_transaksi.txt: id;tanggal;bulan;tahun */
int bacaTanggalTransaksi(FILE *f, int *id, int *nomor)
{
    int d, m, y;

    if (fscanf(f, "%d;%d;%d;%d", id, &d, &m, &y) != 4 || !tanggalValid(d, m, y))
        return 0;
    *nomor = nomorHari(d, m, y);
    return 1;
}
