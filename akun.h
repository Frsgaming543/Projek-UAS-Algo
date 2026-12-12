#ifndef AKUN_H
#define AKUN_H

#include "data.h"

int muatAkun(struct Akun *owner, struct Akun kasir[], int *nKasir);
int simpanKasir(const struct Akun kasir[], int n);
int cariAkun(const struct Akun akun[], int n, const char *username);
int login(const struct Akun *owner, const struct Akun kasir[], int nKasir,
          char *pengguna);
void menuAkun(const struct Akun *owner, struct Akun kasir[], int *nKasir);

#endif
