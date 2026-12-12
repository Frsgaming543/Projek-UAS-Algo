#include <stdio.h>
#include <string.h>
#include "data.h"
#include "akun.h"
#include "input.h"

/* ================= MODUL AKUN: LOGIN DAN KASIR =================
 * akun_owner.txt : satu baris  username;password
 * akun_kasir.txt : satu baris per kasir, format sama
 * Catatan: password disimpan sebagai teks biasa (cukup untuk tugas kuliah,
 * tidak aman untuk sistem sungguhan).
 */

static void potongBaris(char *s)
{
    s[strcspn(s, "\r\n")] = '\0';
}

/* 19 pada format = PANJANG_AKUN - 1 */
static int bacaAkunDariBaris(const char *baris, struct Akun *a)
{
    return sscanf(baris, "%19[^;];%19[^;]", a->username, a->password) == 2;
}

/* Jika akun_owner.txt belum ada, dibuat dengan akun owner bawaan */
int muatAkun(struct Akun *owner, struct Akun kasir[], int *nKasir)
{
    FILE *f;
    char baris[100];

    *nKasir = 0;
    f = fopen(FILE_OWNER, "r");
    if (f == NULL) {
        strcpy(owner->username, OWNER_USER_AWAL);
        strcpy(owner->password, OWNER_PASS_AWAL);
        f = fopen(FILE_OWNER, "w");
        if (f == NULL) {
            printf("Gagal membuat %s\n", FILE_OWNER);
            return 0;
        }
        fprintf(f, "%s;%s\n", owner->username, owner->password);
        fclose(f);
        printf("File %s dibuat. Login owner: %s / %s\n",
               FILE_OWNER, owner->username, owner->password);
    } else {
        if (fgets(baris, sizeof(baris), f) == NULL) {
            fclose(f);
            return 0;
        }
        fclose(f);
        potongBaris(baris);
        if (!bacaAkunDariBaris(baris, owner))
            return 0;
    }

    f = fopen(FILE_KASIR, "r");
    if (f == NULL)
        return 1;
    while (fgets(baris, sizeof(baris), f) != NULL) {
        potongBaris(baris);
        if (baris[0] == '\0')
            continue;
        if (*nKasir >= MAX_KASIR || !bacaAkunDariBaris(baris, &kasir[*nKasir])) {
            fclose(f);
            return 0;
        }
        (*nKasir)++;
    }
    fclose(f);
    return 1;
}

int simpanKasir(const struct Akun kasir[], int n)
{
    FILE *f;
    int i;

    f = fopen(FILE_KASIR, "w");
    if (f == NULL) {
        printf("Gagal menyimpan %s\n", FILE_KASIR);
        return 0;
    }
    for (i = 0; i < n; i++)
        fprintf(f, "%s;%s\n", kasir[i].username, kasir[i].password);
    fclose(f);
    return 1;
}

int cariAkun(const struct Akun akun[], int n, const char *username)
{
    int i;

    for (i = 0; i < n; i++)
        if (strcmp(akun[i].username, username) == 0)
            return i;
    return -1;
}

/* Login dengan maksimal 3 percobaan. Mengembalikan PERAN_OWNER, PERAN_KASIR,
 * LOGIN_GAGAL, atau LOGIN_KELUAR. Username yang berhasil masuk disalin ke pengguna. */
int login(const struct Akun *owner, const struct Akun kasir[], int nKasir,
          char *pengguna)
{
    char user[PANJANG_AKUN], pass[PANJANG_AKUN];
    int percobaan, i;

    printf("\n===== TOKO SEJAHTERA =====\n1. Login\n0. Keluar\n");
    if (bacaAngka("Pilih: ", 0, 1) == 0)
        return LOGIN_KELUAR;

    for (percobaan = 1; percobaan <= 3; percobaan++) {
        bacaBaris("Username : ", user, sizeof(user));
        bacaBaris("Password : ", pass, sizeof(pass));
        if (strcmp(user, owner->username) == 0 &&
            strcmp(pass, owner->password) == 0) {
            strcpy(pengguna, user);
            return PERAN_OWNER;
        }
        i = cariAkun(kasir, nKasir, user);
        if (i != -1 && strcmp(pass, kasir[i].password) == 0) {
            strcpy(pengguna, user);
            return PERAN_KASIR;
        }
        printf("Username atau password salah (%d dari 3).\n", percobaan);
    }
    printf("Terlalu banyak percobaan gagal.\n");
    return LOGIN_GAGAL;
}

/* Teks tanpa spasi dengan panjang minimal tertentu */
static void bacaToken(const char *pesan, char *hasil, int ukuran, int minPanjang)
{
    while (1) {
        bacaTeks(pesan, hasil, ukuran);
        if (strchr(hasil, ' ') != NULL)
            printf("  Tidak boleh mengandung spasi.\n");
        else if ((int)strlen(hasil) < minPanjang)
            printf("  Minimal %d karakter.\n", minPanjang);
        else
            return;
    }
}

static void tambahKasir(const struct Akun *owner, struct Akun kasir[], int *n)
{
    struct Akun baru;
    char ulang[PANJANG_AKUN];

    if (*n >= MAX_KASIR) {
        printf("Akun kasir sudah penuh (maksimal %d).\n", MAX_KASIR);
        return;
    }
    bacaToken("Username kasir  : ", baru.username, sizeof(baru.username), 1);
    if (strcmp(baru.username, owner->username) == 0 ||
        cariAkun(kasir, *n, baru.username) != -1) {
        printf("Username sudah dipakai.\n");
        return;
    }
    bacaToken("Password        : ", baru.password, sizeof(baru.password), MIN_PASSWORD);
    bacaToken("Ulangi password : ", ulang, sizeof(ulang), 1);
    if (strcmp(baru.password, ulang) != 0) {
        printf("Password tidak sama. Akun tidak dibuat.\n");
        return;
    }

    kasir[*n] = baru;
    (*n)++;
    if (simpanKasir(kasir, *n)) {
        printf("Akun kasir %s berhasil dibuat.\n", baru.username);
    } else {
        (*n)--;
        printf("Akun dibatalkan karena gagal disimpan.\n");
    }
}

static void tampilKasir(const struct Akun kasir[], int n)
{
    int i;

    if (n == 0) {
        printf("Belum ada akun kasir.\n");
        return;
    }
    printf("\nDaftar akun kasir\n");
    for (i = 0; i < n; i++)
        printf("%2d. %s\n", i + 1, kasir[i].username);
}

static void hapusKasir(struct Akun kasir[], int *n)
{
    char username[PANJANG_AKUN];
    struct Akun cadangan;
    int i, idx;

    bacaTeks("Username kasir yang dihapus : ", username, sizeof(username));
    idx = cariAkun(kasir, *n, username);
    if (idx == -1) {
        printf("Akun tidak ditemukan.\n");
        return;
    }
    printf("Hapus akun %s? ", username);
    if (!bacaYaTidak("(y/n): "))
        return;

    cadangan = kasir[idx];
    for (i = idx; i < *n - 1; i++)
        kasir[i] = kasir[i + 1];
    (*n)--;
    if (simpanKasir(kasir, *n)) {
        printf("Akun dihapus.\n");
    } else {
        for (i = *n; i > idx; i--)
            kasir[i] = kasir[i - 1];
        kasir[idx] = cadangan;
        (*n)++;
        printf("Gagal menyimpan, akun tidak jadi dihapus.\n");
    }
}

void menuAkun(const struct Akun *owner, struct Akun kasir[], int *nKasir)
{
    int pilihan;

    do {
        printf("\n--- KELOLA AKUN KASIR ---\n");
        printf("1. Buat akun kasir\n2. Daftar akun kasir\n3. Hapus akun kasir\n0. Kembali\n");
        pilihan = bacaAngka("Pilih: ", 0, 3);
        switch (pilihan) {
        case 1: tambahKasir(owner, kasir, nKasir); break;
        case 2: tampilKasir(kasir, *nKasir); break;
        case 3: hapusKasir(kasir, nKasir); break;
        }
    } while (pilihan != 0);
}
