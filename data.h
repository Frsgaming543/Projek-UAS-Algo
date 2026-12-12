#ifndef DATA_H
#define DATA_H

/* Konstanta dan struct yang dipakai semua modul */
#define MAX_BARANG   20
#define JUMLAH_HARI  7
#define BATAS_STOK   5
#define MAX_HARGA    100000000
#define MAX_STOK     100000
#define MAX_UANG     2000000000

#define FILE_BARANG    "barang.txt"
#define FILE_PENJUALAN "penjualan.txt"
#define FILE_RIWAYAT   "riwayat_transaksi.txt"
#define FILE_LAPORAN   "laporan_mingguan.txt"
#define FILE_OWNER     "akun_owner.txt"
#define FILE_KASIR     "akun_kasir.txt"
#define FILE_TANGGAL   "tanggal_transaksi.txt"
#define FILE_MINGGU    "minggu_aktif.txt"

#define MAX_KASIR       20
#define PANJANG_AKUN    20      /* username/password maksimal 19 karakter */
#define MIN_PASSWORD    4
#define OWNER_USER_AWAL "owner"
#define OWNER_PASS_AWAL "owner123"

#define TAHUN_MIN 1900
#define TAHUN_MAX 2100

/* Hasil fungsi login */
#define LOGIN_KELUAR 0
#define PERAN_OWNER  1
#define PERAN_KASIR  2
#define LOGIN_GAGAL  3

struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Akun {
    char username[PANJANG_AKUN];
    char password[PANJANG_AKUN];
};

struct Transaksi {
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari;               /* 1 sampai 7 */
};

#endif
