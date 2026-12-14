#ifndef SORTING_H
#define SORTING_H

#include "barang.h"

typedef enum {
    URUT_KODE = 0,
    URUT_NAMA,
    URUT_KATEGORI,
    URUT_STOK,
    URUT_HARGA
} KriteriaUrut;

typedef enum { NAIK = 0, TURUN } ArahUrut;

typedef struct {
    int putaran;
    int perbandingan;
    int pertukaran;
} StatistikSort;

/*
 * Bubble Sort (stabil, dengan optimasi early-exit).
 * O(n^2) rata-rata/terburuk, O(n) terbaik.
 */
void bubbleSort(Barang data[], int n, KriteriaUrut kriteria,
                ArahUrut arah, StatistikSort *stat);

#endif
