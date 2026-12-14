#include <ctype.h>
#include <string.h>
#include "searching.h"

static int mengandungTeks(const char *teks, const char *kunci)
{
    size_t panjang = strlen(kunci);
    if (panjang == 0)
        return 1;

    for (; *teks; teks++) {
        size_t i = 0;
        while (i < panjang && teks[i] &&
               tolower((unsigned char)teks[i]) ==
               tolower((unsigned char)kunci[i]))
            i++;
        if (i == panjang)
            return 1;
    }
    return 0;
}

int linearSearchKode(const Barang data[], int n, const char *kode,
                     int *perbandingan)
{
    int hitung = 0, posisi = -1;

    for (int i = 0; i < n; i++) {
        hitung++;
        if (strcmp(data[i].kode, kode) == 0) {
            posisi = i;
            break;
        }
    }
    if (perbandingan)
        *perbandingan = hitung;
    return posisi;
}

int linearSearchTeks(const Barang data[], int n, BidangCari bidang,
                     const char *kunci, int hasil[], int *perbandingan)
{
    int hitung = 0, ditemukan = 0;

    for (int i = 0; i < n; i++) {
        hitung++;
        const char *teks = (bidang == CARI_NAMA) ? data[i].nama
                                                 : data[i].kategori;
        if (mengandungTeks(teks, kunci))
            hasil[ditemukan++] = i;
    }
    if (perbandingan)
        *perbandingan = hitung;
    return ditemukan;
}

int linearSearchStokMenipis(const Barang data[], int n, int batas,
                            int hasil[], int *perbandingan)
{
    int hitung = 0, ditemukan = 0;

    for (int i = 0; i < n; i++) {
        hitung++;
        if (data[i].stok <= batas)
            hasil[ditemukan++] = i;
    }
    if (perbandingan)
        *perbandingan = hitung;
    return ditemukan;
}
