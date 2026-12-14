# Sistem Inventaris Gudang (C) — Bubble Sort & Linear Search

Program terminal untuk mengelola stok barang gudang (kode, nama, kategori,
stok, harga) dengan fitur **pengurutan (Bubble Sort)** dan
**pencarian (Linear Search)**.

## Struktur File

| File              | Keterangan                                        |
|-------------------|---------------------------------------------------|
| `main.c`          | Menu utama, input/output, manajemen stok          |
| `sorting.c/h`     | Bubble Sort (kode / nama / kategori / stok / harga) |
| `searching.c/h`   | Linear Search (kode / nama / kategori / stok menipis) |
| `barang.h`        | Struct `Barang` dan konstanta                     |
| `Makefile`        | Build otomatis                                    |

## Kompilasi & Menjalankan

```bash
make
./inventaris_gudang
```

Tanpa `make` (termasuk Windows + MinGW):

```bash
gcc -Wall -std=c99 -o inventaris_gudang main.c sorting.c searching.c
./inventaris_gudang        # Windows PowerShell: .\inventaris_gudang.exe
```

## Fitur

1. **Tambah barang** — kode unik (otomatis huruf besar), validasi panjang teks, stok, dan harga.
2. **Tampilkan barang** — tabel dengan harga berformat Rupiah.
3. **Urutkan (Bubble Sort)** — 5 kriteria, naik/turun, plus statistik proses.
4. **Cari (Linear Search)** — kode (persis), nama, kategori, atau **stok menipis**.
5. **Barang masuk/keluar** — menambah/mengurangi stok dengan pengecekan kecukupan.
6. **Hapus barang** — dengan konfirmasi.
7. **Ringkasan inventori** — total jenis, total unit, nilai inventori, jumlah stok habis.
8. **Muat data contoh** — 10 barang untuk uji coba cepat.

## Kompleksitas

| Algoritma     | Terbaik | Rata-rata / Terburuk |
|---------------|---------|----------------------|
| Bubble Sort*  | O(n)    | O(n²)                |
| Linear Search | O(1)    | O(n)                 |

\* Dengan optimasi *early exit*.
