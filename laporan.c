/* laporan.c : Modul C - laporan mingguan */
#include <stdio.h>
#include "toko.h"

/* Jumlah satu baris matriks = total satu barang selama seminggu */
static int totalPerBarang(int matriks[][JUMLAH_HARI], int baris)
{
    int h, total = 0;

    for (h = 0; h < JUMLAH_HARI; h++)
        total += matriks[baris][h];
    return total;
}

/* Jumlah satu kolom matriks = total semua barang pada satu hari */
static int totalPerHari(int matriks[][JUMLAH_HARI], int jumlahBaris, int hari)
{
    int i, total = 0;

    for (i = 0; i < jumlahBaris; i++)
        total += matriks[i][hari];
    return total;
}

/* Menyusun matriks unit dan pendapatan untuk satu minggu (Senin = nomor 'senin').
 * riwayat_transaksi.txt dan tanggal_transaksi.txt sama-sama urut nomor transaksi,
 * jadi keduanya dibaca bersamaan dalam satu putaran. */
static void susunMatriks(const struct Toko *t, int senin, int matriks[][JUMLAH_HARI],
                         double pendapatan[])
{
    FILE *fRiwayat, *fTanggal;
    struct Transaksi tr;
    int idT = 0, nomorT = 0, adaT, i, k;

    for (i = 0; i < t->jumlahBarang; i++)
        for (k = 0; k < JUMLAH_HARI; k++)
            matriks[i][k] = 0;
    for (k = 0; k < JUMLAH_HARI; k++)
        pendapatan[k] = 0;

    fRiwayat = fopen(FILE_RIWAYAT, "r");
    fTanggal = fopen(FILE_TANGGAL, "r");
    if (fRiwayat == NULL || fTanggal == NULL) {
        if (fRiwayat != NULL) fclose(fRiwayat);
        if (fTanggal != NULL) fclose(fTanggal);
        return;
    }

    adaT = bacaTanggalTransaksi(fTanggal, &idT, &nomorT);
    while (bacaRiwayat(fRiwayat, &tr)) {
        while (adaT && idT < tr.idTransaksi)        /* susul nomor transaksi di file tanggal */
            adaT = bacaTanggalTransaksi(fTanggal, &idT, &nomorT);
        if (!adaT)
            break;
        if (idT == tr.idTransaksi && nomorT >= senin && nomorT <= senin + 6) {
            k = nomorT - senin;                     /* 0 = Senin ... 6 = Minggu */
            i = cariIndeks(t, tr.kodeBarang);
            if (i != -1)
                matriks[i][k] += tr.jumlah;
            pendapatan[k] += tr.total;
        }
    }
    fclose(fRiwayat);
    fclose(fTanggal);
}

/* ----- bagian-bagian laporan. 'out' bisa stdout (layar) atau file ----- */

static void tulisMatriks(FILE *out, const struct Toko *t, int senin, int matriks[][JUMLAH_HARI])
{
    int i, h, d, m, y, semua = 0;

    fprintf(out, "\nMatriks penjualan (unit)\n");
    fprintf(out, "%-8s %-20s", "Kode", "Nama");
    for (h = 0; h < JUMLAH_HARI; h++)
        fprintf(out, " %5.3s", namaHari(h + 1));    /* %.3s = 3 huruf pertama */
    fprintf(out, "  Total\n%-29s", "");
    for (h = 0; h < JUMLAH_HARI; h++) {
        tanggalDariNomor(senin + h, &d, &m, &y);
        fprintf(out, " %02d/%02d", d, m);
    }
    fprintf(out, "\n");

    for (i = 0; i < t->jumlahBarang; i++) {         /* satu baris per barang */
        fprintf(out, "%-8s %-20.20s", t->barang[i].kode, t->barang[i].nama);
        for (h = 0; h < JUMLAH_HARI; h++)
            fprintf(out, " %5d", matriks[i][h]);
        fprintf(out, " %6d\n", totalPerBarang(matriks, i));
    }

    fprintf(out, "%-29s", "TOTAL PER HARI");        /* baris jumlah tiap kolom */
    for (h = 0; h < JUMLAH_HARI; h++) {
        fprintf(out, " %5d", totalPerHari(matriks, t->jumlahBarang, h));
        semua += totalPerHari(matriks, t->jumlahBarang, h);
    }
    fprintf(out, " %6d\n", semua);
}

static void tulisPendapatan(FILE *out, int senin, const double pendapatan[])
{
    double seminggu = 0;
    int h, d, m, y;

    fprintf(out, "\nPendapatan\n");
    for (h = 0; h < JUMLAH_HARI; h++) {
        tanggalDariNomor(senin + h, &d, &m, &y);
        fprintf(out, "  %-6s %02d-%02d-%d : Rp %.0f\n", namaHari(h + 1), d, m, y, pendapatan[h]);
        seminggu += pendapatan[h];
    }
    fprintf(out, "  Seminggu            : Rp %.0f\n", seminggu);
}

/* Barang terlaris = total mingguan terbesar. Jika seri, semuanya ditampilkan. */
static void tulisTerlaris(FILE *out, const struct Toko *t, int matriks[][JUMLAH_HARI])
{
    int i, terbanyak = 0;

    for (i = 0; i < t->jumlahBarang; i++)           /* cari nilai terbesar */
        if (totalPerBarang(matriks, i) > terbanyak)
            terbanyak = totalPerBarang(matriks, i);

    fprintf(out, "\nBarang terlaris\n");
    if (terbanyak == 0)
        fprintf(out, "  Belum ada penjualan.\n");
    for (i = 0; i < t->jumlahBarang && terbanyak > 0; i++)
        if (totalPerBarang(matriks, i) == terbanyak)
            fprintf(out, "  %s (%d unit)\n", t->barang[i].nama, terbanyak);
}

static void tulisStokMenipis(FILE *out, const struct Toko *t)
{
    int i, ada = 0;

    fprintf(out, "\nPeringatan stok menipis saat ini (kurang dari %d)\n", BATAS_STOK);
    for (i = 0; i < t->jumlahBarang; i++) {
        if (t->barang[i].stok < BATAS_STOK) {
            fprintf(out, "  %s - %s, sisa %d\n", t->barang[i].kode, t->barang[i].nama,
                    t->barang[i].stok);
            ada = 1;
        }
    }
    if (!ada)
        fprintf(out, "  Semua stok aman.\n");
}

static void tulisLaporan(FILE *out, const struct Toko *t, int senin,
                         int matriks[][JUMLAH_HARI], const double pendapatan[])
{
    int d1, m1, y1, d2, m2, y2;

    tanggalDariNomor(senin, &d1, &m1, &y1);
    tanggalDariNomor(senin + 6, &d2, &m2, &y2);
    fprintf(out, "\n=============== LAPORAN MINGGUAN ===============\n");
    fprintf(out, "Periode: Senin %02d-%02d-%d s/d Minggu %02d-%02d-%d\n", d1, m1, y1, d2, m2, y2);

    tulisMatriks(out, t, senin, matriks);
    tulisPendapatan(out, senin, pendapatan);
    tulisTerlaris(out, t, matriks);
    tulisStokMenipis(out, t);
}

/* Pengguna cukup memasukkan satu tanggal; minggunya (Senin-Minggu) dihitung otomatis */
void laporanMingguan(const struct Toko *t)
{
    int matriks[MAX_BARANG][JUMLAH_HARI];
    double pendapatan[JUMLAH_HARI];
    FILE *f;
    int tgl, bln, thn, senin;

    printf("\nMasukkan tanggal mana pun di minggu yang ingin dilaporkan\n");
    bacaTanggal(&tgl, &bln, &thn);
    senin = awalMinggu(nomorHari(tgl, bln, thn));

    susunMatriks(t, senin, matriks, pendapatan);
    tulisLaporan(stdout, t, senin, matriks, pendapatan);            /* ke layar */

    f = fopen(FILE_LAPORAN, "w");
    if (f == NULL) {
        printf("Gagal mengekspor laporan.\n");
        return;
    }
    tulisLaporan(f, t, senin, matriks, pendapatan);                 /* ke file */
    fclose(f);
    printf("\nLaporan diekspor ke %s\n", FILE_LAPORAN);
}
