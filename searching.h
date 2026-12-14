#ifndef SEARCHING_H
#define SEARCHING_H

#include "barang.h"

typedef enum { CARI_NAMA = 0, CARI_KATEGORI } BidangCari;

/* Cari berdasarkan kode (persis). Mengembalikan indeks atau -1. */
int linearSearchKode(const Barang data[], int n, const char *kode,
                     int *perbandingan);

/*
 * Cari berdasarkan nama atau kategori (mengandung kata kunci, tidak
 * membedakan huruf besar/kecil). Mengembalikan jumlah data cocok;
 * indeksnya disimpan di hasil[].
 */
int linearSearchTeks(const Barang data[], int n, BidangCari bidang,
                     const char *kunci, int hasil[], int *perbandingan);

/* Cari semua barang dengan stok <= batas. */
int linearSearchStokMenipis(const Barang data[], int n, int batas,
                            int hasil[], int *perbandingan);

#endif
