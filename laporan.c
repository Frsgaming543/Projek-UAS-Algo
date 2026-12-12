#include <stdio.h>
#include "data.h"
#include "laporan.h"
#include "barang.h"
#include "input.h"
#include "penyimpanan.h"
#include "tanggal.h"

/* ================ MODUL C: LAPORAN MINGGUAN ================ */

int totalPerBarang(int matriks[][JUMLAH_HARI], int baris)
{
    int h, total = 0;

    for (h = 0; h < JUMLAH_HARI; h++)
        total += matriks[baris][h];
    return total;
}

int totalPerHari(int matriks[][JUMLAH_HARI], int n, int hari)
{
    int i, total = 0;

    for (i = 0; i < n; i++)
        total += matriks[i][hari];
    return total;
}

/* Menyusun matriks unit dan pendapatan untuk satu minggu (Senin = nomor senin).
 * Riwayat dan tanggal_transaksi.txt sama-sama berurutan menurut nomor transaksi,
 * jadi keduanya dibaca bersamaan dalam satu putaran. */
void susunMatriksMinggu(const struct Barang barang[], int n, int senin,
                        int matriks[][JUMLAH_HARI], double pendapatan[])
{
    FILE *fr, *ft;
    struct Transaksi t;
    int idT = 0, nomorT = 0, adaT, i, k;

    for (i = 0; i < n; i++)
        for (k = 0; k < JUMLAH_HARI; k++)
            matriks[i][k] = 0;
    for (k = 0; k < JUMLAH_HARI; k++)
        pendapatan[k] = 0;

    fr = fopen(FILE_RIWAYAT, "r");
    if (fr == NULL)
        return;
    ft = fopen(FILE_TANGGAL, "r");
    if (ft == NULL) {
        fclose(fr);
        return;
    }

    adaT = bacaTanggalTransaksi(ft, &idT, &nomorT);
    while (bacaRiwayat(fr, &t)) {
        while (adaT && idT < t.idTransaksi)
            adaT = bacaTanggalTransaksi(ft, &idT, &nomorT);
        if (!adaT)
            break;
        if (idT == t.idTransaksi && nomorT >= senin && nomorT <= senin + 6) {
            k = nomorT - senin;
            i = cariIndeks(barang, n, t.kodeBarang);
            if (i != -1)
                matriks[i][k] += t.jumlah;
            pendapatan[k] += t.total;
        }
    }
    fclose(fr);
    fclose(ft);
}

/* Menulis laporan ke layar (stdout) atau ke file */
void tulisLaporan(FILE *out, const struct Barang barang[], int n, int senin,
                  int matriks[][JUMLAH_HARI], const double pendapatan[])
{
    double seminggu = 0;
    int i, h, t, terbanyak = 0, semua = 0, adaMenipis = 0;
    int d, m, y, d2, m2, y2;

    tanggalDariNomor(senin, &d, &m, &y);
    tanggalDariNomor(senin + 6, &d2, &m2, &y2);
    fprintf(out, "\n=============== LAPORAN MINGGUAN ===============\n");
    fprintf(out, "Periode: Senin %02d-%02d-%d s/d Minggu %02d-%02d-%d\n",
            d, m, y, d2, m2, y2);

    fprintf(out, "\nMatriks penjualan (unit)\n");
    fprintf(out, "%-8s %-20s", "Kode", "Nama");
    for (h = 0; h < JUMLAH_HARI; h++)
        fprintf(out, " %5.3s", namaHari(h + 1));
    fprintf(out, "  Total\n");
    fprintf(out, "%-29s", "");
    for (h = 0; h < JUMLAH_HARI; h++) {
        tanggalDariNomor(senin + h, &d, &m, &y);
        fprintf(out, " %02d/%02d", d, m);
    }
    fprintf(out, "\n");

    for (i = 0; i < n; i++) {
        t = totalPerBarang(matriks, i);
        if (t > terbanyak)
            terbanyak = t;
        fprintf(out, "%-8s %-20.20s", barang[i].kode, barang[i].nama);
        for (h = 0; h < JUMLAH_HARI; h++)
            fprintf(out, " %5d", matriks[i][h]);
        fprintf(out, " %6d\n", t);
    }

    fprintf(out, "%-29s", "TOTAL PER HARI");
    for (h = 0; h < JUMLAH_HARI; h++) {
        t = totalPerHari(matriks, n, h);
        semua += t;
        fprintf(out, " %5d", t);
    }
    fprintf(out, " %6d\n", semua);

    fprintf(out, "\nPendapatan\n");
    for (h = 0; h < JUMLAH_HARI; h++) {
        tanggalDariNomor(senin + h, &d, &m, &y);
        fprintf(out, "  %-6s %02d-%02d-%d : Rp %.0f\n",
                namaHari(h + 1), d, m, y, pendapatan[h]);
        seminggu += pendapatan[h];
    }
    fprintf(out, "  Seminggu            : Rp %.0f\n", seminggu);

    fprintf(out, "\nBarang terlaris\n");
    if (terbanyak == 0) {
        fprintf(out, "  Belum ada penjualan.\n");
    } else {
        for (i = 0; i < n; i++)
            if (totalPerBarang(matriks, i) == terbanyak)
                fprintf(out, "  %s (%d unit)\n", barang[i].nama, terbanyak);
    }

    fprintf(out, "\nPeringatan stok menipis saat ini (kurang dari %d)\n", BATAS_STOK);
    for (i = 0; i < n; i++) {
        if (barang[i].stok < BATAS_STOK) {
            fprintf(out, "  %s - %s, sisa %d\n",
                    barang[i].kode, barang[i].nama, barang[i].stok);
            adaMenipis = 1;
        }
    }
    if (!adaMenipis)
        fprintf(out, "  Semua stok aman.\n");
}

/* Pengguna cukup memasukkan satu tanggal; minggunya (Senin-Minggu) otomatis */
void laporanMingguan(const struct Barang barang[], int n)
{
    int matriks[MAX_BARANG][JUMLAH_HARI];
    double pendapatan[JUMLAH_HARI];
    FILE *f;
    int tgl, bln, thn, nomor, senin;

    printf("\nMasukkan tanggal mana pun di minggu yang ingin dilaporkan\n");
    bacaTanggal(&tgl, &bln, &thn);
    nomor = nomorHari(tgl, bln, thn);
    senin = nomor - (hariKe(nomor) - 1);

    susunMatriksMinggu(barang, n, senin, matriks, pendapatan);
    tulisLaporan(stdout, barang, n, senin, matriks, pendapatan);

    f = fopen(FILE_LAPORAN, "w");
    if (f == NULL) {
        printf("Gagal mengekspor laporan.\n");
        return;
    }
    tulisLaporan(f, barang, n, senin, matriks, pendapatan);
    fclose(f);
    printf("\nLaporan diekspor ke %s\n", FILE_LAPORAN);
}
