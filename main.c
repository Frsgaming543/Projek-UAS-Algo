#include <stdio.h>
#include "data.h"
#include "input.h"
<<<<<<< HEAD
#include "akun.h"
=======
>>>>>>> 2b48054262498abf94792444eb2cb2d9b89c5bd9
#include "barang.h"
#include "penyimpanan.h"
#include "transaksi.h"
#include "laporan.h"

/* ====================== PROGRAM UTAMA ====================== */
<<<<<<< HEAD

static void menuOwner(const char *pengguna, struct Barang barang[],
                      int penjualan[][JUMLAH_HARI], int *n, int mingguAktif,
                      const struct Akun *owner, struct Akun kasir[], int *nKasir)
{
    int pilihan;

    do {
        printf("\n===== MENU OWNER (%s) =====\n", pengguna);
        printf("1. Kelola Barang\n");
        printf("2. Kelola Akun Kasir\n");
        printf("3. Laporan Mingguan\n");
        printf("4. Simpan Data\n");
        printf("0. Logout\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 4);

        switch (pilihan) {
        case 1:
            menuBarang(barang, penjualan, n);
            simpanData(barang, penjualan, *n, mingguAktif);
            break;
        case 2: menuAkun(owner, kasir, nKasir); break;
        case 3: laporanMingguan(barang, *n); break;
        case 4:
            if (simpanData(barang, penjualan, *n, mingguAktif))
                printf("Data tersimpan.\n");
            break;
        }
    } while (pilihan != 0);
}

static void menuKasir(const char *pengguna, struct Barang barang[],
                      int penjualan[][JUMLAH_HARI], int n, int *mingguAktif)
{
    int pilihan;

    do {
        printf("\n===== MENU KASIR (%s) =====\n", pengguna);
        printf("1. Transaksi Penjualan\n");
        printf("2. Lihat Semua Barang\n");
        printf("3. Cari Barang\n");
        printf("0. Logout\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 3);

        switch (pilihan) {
        case 1: transaksiPenjualan(barang, penjualan, n, mingguAktif, pengguna); break;
        case 2: tampilBarang(barang, n); break;
        case 3: cariBarang(barang, n); break;
        }
    } while (pilihan != 0);
}

int main(void)
{
    struct Barang barang[MAX_BARANG];
    struct Akun owner, kasir[MAX_KASIR];
    int penjualan[MAX_BARANG][JUMLAH_HARI] = {{0}};
    char pengguna[PANJANG_AKUN];
    int n = 0, nKasir = 0, mingguAktif = 0, peran;

    if (!muatBarang(barang, &n) || !muatPenjualan(penjualan, n) ||
        !muatMingguAktif(&mingguAktif) || !muatAkun(&owner, kasir, &nKasir)) {
        printf("File data rusak. Periksa file .txt di folder program.\n");
        return 1;
    }

    do {
        peran = login(&owner, kasir, nKasir, pengguna);
        if (peran == PERAN_OWNER)
            menuOwner(pengguna, barang, penjualan, &n, mingguAktif,
                      &owner, kasir, &nKasir);
        else if (peran == PERAN_KASIR)
            menuKasir(pengguna, barang, penjualan, n, &mingguAktif);

        /* simpan otomatis setiap logout dan sebelum keluar */
        if (peran == PERAN_OWNER || peran == PERAN_KASIR)
            simpanData(barang, penjualan, n, mingguAktif);
    } while (peran != LOGIN_KELUAR);

    printf("Terima kasih.\n");
    return 0;
}
=======
>>>>>>> 2b48054262498abf94792444eb2cb2d9b89c5bd9
