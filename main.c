/* main.c : menu utama, login, dan pengelolaan akun kasir */
#include <stdio.h>
#include <string.h>
#include "toko.h"

/* ---------- Akun kasir (hanya bisa diatur owner) ---------- */

static int cariKasir(const struct Toko *t, const char *username)
{
    int i;

    for (i = 0; i < t->jumlahKasir; i++)
        if (strcmp(t->kasir[i].username, username) == 0)
            return i;
    return -1;
}

/* Membaca teks tanpa spasi dengan panjang minimal tertentu */
static void bacaAkunBaru(const char *pesan, char *hasil, int minPanjang)
{
    while (1) {
        bacaTeks(pesan, hasil, PANJANG_AKUN);
        if (strchr(hasil, ' ') != NULL)
            printf("  Tidak boleh ada spasi.\n");
        else if ((int)strlen(hasil) < minPanjang)
            printf("  Minimal %d karakter.\n", minPanjang);
        else
            return;
    }
}

static void tambahKasir(struct Toko *t)
{
    struct Akun baru;
    char ulang[PANJANG_AKUN];

    if (t->jumlahKasir >= MAX_KASIR) {
        printf("Akun kasir sudah penuh (maksimal %d).\n", MAX_KASIR);
        return;
    }
    bacaAkunBaru("Username kasir  : ", baru.username, 1);
    if (strcmp(baru.username, t->owner.username) == 0 || cariKasir(t, baru.username) != -1) {
        printf("Username sudah dipakai.\n");
        return;
    }
    bacaAkunBaru("Password        : ", baru.password, MIN_PASSWORD);
    bacaAkunBaru("Ulangi password : ", ulang, 1);
    if (strcmp(baru.password, ulang) != 0) {
        printf("Password tidak sama. Akun tidak dibuat.\n");
        return;
    }
    t->kasir[t->jumlahKasir] = baru;
    t->jumlahKasir++;
    if (simpanData(t))
        printf("Akun kasir %s berhasil dibuat.\n", baru.username);
}

static void tampilKasir(const struct Toko *t)
{
    int i;

    if (t->jumlahKasir == 0)
        printf("Belum ada akun kasir.\n");
    for (i = 0; i < t->jumlahKasir; i++)
        printf("%2d. %s\n", i + 1, t->kasir[i].username);
}

static void hapusKasir(struct Toko *t)
{
    char username[PANJANG_AKUN];
    int i, idx;

    bacaTeks("Username kasir yang dihapus : ", username, sizeof(username));
    idx = cariKasir(t, username);
    if (idx == -1) {
        printf("Akun tidak ditemukan.\n");
        return;
    }
    if (!bacaYaTidak("Yakin dihapus? (y/n): "))
        return;
    for (i = idx; i < t->jumlahKasir - 1; i++)      /* geser akun di belakangnya ke depan */
        t->kasir[i] = t->kasir[i + 1];
    t->jumlahKasir--;
    if (simpanData(t))
        printf("Akun dihapus.\n");
}

static void menuAkun(struct Toko *t)
{
    int pilihan;

    do {
        printf("\n--- KELOLA AKUN KASIR ---\n");
        printf("1. Buat akun kasir\n2. Daftar akun kasir\n3. Hapus akun kasir\n0. Kembali\n");
        pilihan = bacaAngka("Pilih: ", 0, 3);
        switch (pilihan) {
        case 1: tambahKasir(t); break;
        case 2: tampilKasir(t); break;
        case 3: hapusKasir(t); break;
        }
    } while (pilihan != 0);
}

/* ---------- Login ---------- */

/* Mengembalikan PERAN_OWNER, PERAN_KASIR, LOGIN_GAGAL, atau LOGIN_KELUAR.
 * Username yang berhasil masuk disalin ke 'pengguna'. */
static int login(const struct Toko *t, char *pengguna)
{
    char user[PANJANG_AKUN], pass[PANJANG_AKUN];
    int percobaan, i;

    printf("\n===== TOKO SEJAHTERA =====\n1. Login\n0. Keluar\n");
    if (bacaAngka("Pilih: ", 0, 1) == 0)
        return LOGIN_KELUAR;

    for (percobaan = 1; percobaan <= 3; percobaan++) {
        bacaBaris("Username : ", user, sizeof(user));
        bacaBaris("Password : ", pass, sizeof(pass));

        if (strcmp(user, t->owner.username) == 0 && strcmp(pass, t->owner.password) == 0) {
            strcpy(pengguna, user);
            return PERAN_OWNER;
        }
        i = cariKasir(t, user);
        if (i != -1 && strcmp(pass, t->kasir[i].password) == 0) {
            strcpy(pengguna, user);
            return PERAN_KASIR;
        }
        printf("Username atau password salah (%d dari 3).\n", percobaan);
    }
    printf("Terlalu banyak percobaan gagal.\n");
    return LOGIN_GAGAL;
}

/* ---------- Menu sesuai peran ---------- */

static void menuOwner(struct Toko *t, const char *pengguna)
{
    int pilihan;

    do {
        printf("\n===== MENU OWNER (%s) =====\n", pengguna);
        printf("1. Kelola Barang\n2. Kelola Akun Kasir\n3. Laporan Mingguan\n");
        printf("4. Simpan Data\n0. Logout\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 4);
        switch (pilihan) {
        case 1: menuBarang(t); simpanData(t); break;
        case 2: menuAkun(t); break;
        case 3: laporanMingguan(t); break;
        case 4:
            if (simpanData(t))
                printf("Data tersimpan.\n");
            break;
        }
    } while (pilihan != 0);
}

static void menuKasir(struct Toko *t, const char *pengguna)
{
    int pilihan;

    do {
        printf("\n===== MENU KASIR (%s) =====\n", pengguna);
        printf("1. Transaksi Penjualan\n2. Lihat Semua Barang\n3. Cari Barang\n0. Logout\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 3);
        switch (pilihan) {
        case 1: transaksiPenjualan(t, pengguna); break;
        case 2: tampilBarang(t, 0, t->jumlahBarang); break;
        case 3: cariBarang(t); break;
        }
    } while (pilihan != 0);
}

int main(void)
{
    struct Toko toko;                               /* seluruh data program */
    char pengguna[PANJANG_AKUN];
    int peran;

    if (!muatData(&toko)) {
        printf("File data rusak. Periksa file .txt di folder program.\n");
        return 1;
    }

    do {
        peran = login(&toko, pengguna);
        if (peran == PERAN_OWNER)
            menuOwner(&toko, pengguna);
        else if (peran == PERAN_KASIR)
            menuKasir(&toko, pengguna);
        if (peran == PERAN_OWNER || peran == PERAN_KASIR)
            simpanData(&toko);                      /* simpan otomatis saat logout */
    } while (peran != LOGIN_KELUAR);

    printf("Terima kasih.\n");
    return 0;
}
