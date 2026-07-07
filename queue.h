#ifndef QUEUE_H
#define QUEUE_H

#include "transaksi.h"

void enqueueTransaksi(char *nama, int kode_buku, char *tgl_pinjam, char *tgl_kembali);
Transaksi* dequeueTransaksi(void);
void tampilkanAntrean(void);

#endif