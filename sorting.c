#include <ctype.h>
#include <string.h>
#include "sorting.h"

static int bandingkanTeks(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb)
            return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static int bandingkan(const Barang *a, const Barang *b, KriteriaUrut k)
{
    switch (k) {
    case URUT_KODE:     return strcmp(a->kode, b->kode);
    case URUT_NAMA:     return bandingkanTeks(a->nama, b->nama);
    case URUT_KATEGORI: return bandingkanTeks(a->kategori, b->kategori);
    case URUT_STOK:     return (a->stok > b->stok) - (a->stok < b->stok);
    case URUT_HARGA:    return (a->harga > b->harga) - (a->harga < b->harga);
    }
    return 0;
}

void bubbleSort(Barang data[], int n, KriteriaUrut kriteria,
                ArahUrut arah, StatistikSort *stat)
{
    stat->putaran = 0;
    stat->perbandingan = 0;
    stat->pertukaran = 0;

    for (int i = 0; i < n - 1; i++) {
        int adaTukar = 0;
        stat->putaran++;

        for (int j = 0; j < n - 1 - i; j++) {
            stat->perbandingan++;
            int hasil = bandingkan(&data[j], &data[j + 1], kriteria);
            int tukar = (arah == NAIK) ? (hasil > 0) : (hasil < 0);

            if (tukar) {
                Barang temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
                stat->pertukaran++;
                adaTukar = 1;
            }
        }
        if (!adaTukar)
            break;
    }
}
