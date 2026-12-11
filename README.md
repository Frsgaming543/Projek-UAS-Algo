# Aplikasi Inventori dan Kasir Toko Sederhana

Aplikasi konsol berbahasa C untuk mengelola stok barang, mencatat transaksi penjualan, dan membuat laporan penjualan mingguan pada toko kelontong.

Project Ujian Akhir Semester mata kuliah **Algoritma dan Pemrograman**, D4 Teknik Rekayasa Perangkat Lunak, Semester Ganjil 2026/2027.
Dosen pengampu: I Nyoman Saputra Wahyu Wijaya, S.Kom., M.Cs.

## Fitur

- **Manajemen barang:** tambah, tampilkan, cari, serta ubah harga atau stok.
- **Transaksi penjualan:** beberapa barang per transaksi, pengecekan stok, struk, dan kembalian.
- **Laporan mingguan:** matriks penjualan (barang × hari), total per baris dan kolom, pendapatan, barang terlaris, peringatan stok di bawah 5, dan ekspor ke `laporan_mingguan.txt`.
- **Penyimpanan file:** data dimuat saat program dibuka dan disimpan saat program ditutup.

## Cara Menjalankan

Dibutuhkan compiler C, misalnya GCC. Perintah berikut mengasumsikan kode sumber bernama `main.c`.

```bash
gcc main.c -o toko
./toko        # Linux / macOS
toko.exe      # Windows
```

## Menu Utama

```
===== TOKO SEJAHTERA =====
1. Kelola Barang (tambah, tampil, cari, ubah)
2. Transaksi Penjualan
3. Laporan Mingguan
4. Simpan Data
0. Keluar (simpan otomatis)
```

## Struktur Data

```c
#define MAX_BARANG 20

struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Transaksi {
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari;   /* 1 sampai 7 */
};
```

Matriks `penjualan[MAX_BARANG][7]` menyimpan jumlah unit terjual. Baris menyatakan barang (indeks sama dengan array `Barang`), kolom menyatakan hari ke-1 sampai ke-7.

## Format File Data

| File | Isi |
|---|---|
| `barang.txt` | Baris pertama jumlah barang, lalu `kode;nama;harga;stok` |
| `penjualan.txt` | Baris pertama jumlah barang, lalu 7 angka per barang |
| `riwayat_transaksi.txt` | `idTransaksi;kodeBarang;jumlah;total;hari` |

## Tim Pengembang

| Nama | Tanggung jawab |
|---|---|
| Sampe | Modul A: manajemen barang |
| Farez | Modul B: transaksi dan struk |
| Yohanes | Modul C: laporan mingguan |
| Satya | Modul D: penyimpanan file dan data contoh |
| Diah | Menu utama, validasi input, integrasi, dan pengujian |

## Ketentuan Teknis

- Seluruh kode ditulis dalam bahasa C.
- Library yang digunakan terbatas pada `stdio.h`, `string.h`, `stdlib.h`, dan `ctype.h`.
- Program dipecah menjadi minimal 10 fungsi.
- Array struct dan matriks tidak dijadikan variabel global.
- Setiap pemanggilan `fopen` diperiksa hasilnya.
- Input angka divalidasi.
