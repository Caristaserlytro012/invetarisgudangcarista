#ifndef BARANG_H
#define BARANG_H

#define MAX_BARANG   200
#define MAX_KODE     11   /* 10 karakter + '\0' */
#define MAX_NAMA     31   /* 30 karakter + '\0' */
#define MAX_KATEGORI 16   /* 15 karakter + '\0' */

#define STOK_MAKS    999999
#define HARGA_MAKS   999999999L

typedef struct {
    char kode[MAX_KODE];
    char nama[MAX_NAMA];
    char kategori[MAX_KATEGORI];
    int  stok;
    long long harga;   /* dalam Rupiah */
} Barang;

#endif
