#ifndef INPUT_H
#define INPUT_H

#include "data.h"

void bacaBaris(const char *pesan, char *hasil, int ukuran);
int bacaAngka(const char *pesan, int min, int max);
void bacaTeks(const char *pesan, char *hasil, int ukuran);
void bacaKode(char *kode);

int bacaYaTidak(const char *pesan);

#endif
