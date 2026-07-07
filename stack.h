#ifndef STACK_H
#define STACK_H

#include "transaksi.h"

void pushRiwayat(Transaksi *t);
Transaksi* popRiwayat(void);
void tampilkanRiwayat(void);

#endif