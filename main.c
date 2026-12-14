/*
 * Sistem Inventaris Gudang
 * Fitur : Sorting (Bubble Sort) dan Searching (Linear Search)
 * Bahasa: C (C99) - dijalankan di terminal
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "barang.h"
#include "sorting.h"
#include "searching.h"

static Barang gudang[MAX_BARANG];
static int jumlah = 0;

/* ------------------------------------------------------------------ */
/*  Utilitas input                                                     */
/* ------------------------------------------------------------------ */

static void pangkas(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';

    size_t awal = 0;
    while (s[awal] && isspace((unsigned char)s[awal]))
        awal++;
    if (awal > 0)
        memmove(s, s + awal, strlen(s + awal) + 1);
}

static void keHurufBesar(char *s)
{
    for (; *s; s++)
        *s = (char)toupper((unsigned char)*s);
}

/* Membaca satu baris non-kosong. */
static void bacaBaris(const char *prompt, char *buf, size_t ukuran)
{
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, (int)ukuran, stdin) == NULL) {
            printf("\nInput berakhir. Program dihentikan.\n");
            exit(0);
        }

        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }

        pangkas(buf);
        if (buf[0] != '\0')
            return;
        printf("  [!] Input tidak boleh kosong.\n");
    }
}

static long bacaAngka(const char *prompt, long min, long max)
{
    char buf[64];
    for (;;) {
        bacaBaris(prompt, buf, sizeof buf);
        char *akhir;
        long v = strtol(buf, &akhir, 10);
        if (*akhir == '\0' && v >= min && v <= max)
            return v;
        printf("  [!] Masukkan angka bulat antara %ld dan %ld.\n", min, max);
    }
}

static void tekanEnter(void)
{
    char buf[16];
    printf("\nTekan Enter untuk kembali ke menu...");
    if (fgets(buf, sizeof buf, stdin) == NULL)
        exit(0);
}

/* ------------------------------------------------------------------ */
/*  Tampilan                                                           */
/* ------------------------------------------------------------------ */

/* Contoh: 1500000 -> "Rp 1.500.000" (tanpa %lld agar portabel) */
static void formatRupiah(long long v, char *out, size_t ukuran)
{
    char digit[24], tmp[28];
    int n = 0, pos = 0;

    if (v <= 0)
        digit[n++] = '0';
    while (v > 0) {
        digit[n++] = (char)('0' + (int)(v % 10));
        v /= 10;
    }
    for (int i = n - 1; i >= 0; i--) {
        tmp[pos++] = digit[i];
        if (i > 0 && i % 3 == 0)
            tmp[pos++] = '.';
    }
    tmp[pos] = '\0';
    snprintf(out, ukuran, "Rp %s", tmp);
}

static void garis(void)
{
    printf("+-----+------------+--------------------------------+"
           "-----------------+--------+-----------------+\n");
}

static void tampilTabel(const Barang *d, int n)
{
    char harga[32];

    garis();
    printf("| %-3s | %-10s | %-30s | %-15s | %6s | %15s |\n",
           "No", "Kode", "Nama Barang", "Kategori", "Stok", "Harga");
    garis();
    for (int i = 0; i < n; i++) {
        formatRupiah(d[i].harga, harga, sizeof harga);
        printf("| %-3d | %-10s | %-30s | %-15s | %6d | %15s |\n",
               i + 1, d[i].kode, d[i].nama, d[i].kategori, d[i].stok, harga);
    }
    garis();
}

static void tampilMenu(void)
{
    printf("\n==================================================\n");
    printf("        SISTEM INVENTARIS GUDANG (%d/%d item)\n",
           jumlah, MAX_BARANG);
    printf("==================================================\n");
    printf(" 1. Tambah barang baru\n");
    printf(" 2. Tampilkan semua barang\n");
    printf(" 3. Urutkan barang          (Bubble Sort)\n");
    printf(" 4. Cari barang             (Linear Search)\n");
    printf(" 5. Barang masuk / keluar   (ubah stok)\n");
    printf(" 6. Hapus barang\n");
    printf(" 7. Ringkasan inventori\n");
    printf(" 8. Muat data contoh\n");
    printf(" 0. Keluar\n");
    printf("--------------------------------------------------\n");
}

/* ------------------------------------------------------------------ */
/*  Fitur                                                              */
/* ------------------------------------------------------------------ */

static void tambahBarang(void)
{
    if (jumlah >= MAX_BARANG) {
        printf("\n[!] Gudang penuh (maksimum %d jenis barang).\n", MAX_BARANG);
        return;
    }

    char tmp[128];
    Barang b;

    printf("\n--- Tambah Barang Baru ---\n");

    for (;;) {
        bacaBaris("Kode barang : ", tmp, sizeof tmp);
        keHurufBesar(tmp);
        if (strlen(tmp) >= MAX_KODE)
            printf("  [!] Kode maksimal %d karakter.\n", MAX_KODE - 1);
        else if (strchr(tmp, ' '))
            printf("  [!] Kode tidak boleh mengandung spasi.\n");
        else if (linearSearchKode(gudang, jumlah, tmp, NULL) != -1)
            printf("  [!] Kode sudah terdaftar.\n");
        else
            break;
    }
    strcpy(b.kode, tmp);

    for (;;) {
        bacaBaris("Nama barang : ", tmp, sizeof tmp);
        if (strlen(tmp) >= MAX_NAMA)
            printf("  [!] Nama maksimal %d karakter.\n", MAX_NAMA - 1);
        else
            break;
    }
    strcpy(b.nama, tmp);

    for (;;) {
        bacaBaris("Kategori    : ", tmp, sizeof tmp);
        if (strlen(tmp) >= MAX_KATEGORI)
            printf("  [!] Kategori maksimal %d karakter.\n", MAX_KATEGORI - 1);
        else
            break;
    }
    strcpy(b.kategori, tmp);

    b.stok  = (int)bacaAngka("Stok awal   : ", 0, STOK_MAKS);
    b.harga = bacaAngka("Harga (Rp)  : ", 1, HARGA_MAKS);

    gudang[jumlah++] = b;
    printf("\n[OK] Barang \"%s\" berhasil ditambahkan.\n", b.nama);
}

static void tampilSemua(void)
{
    printf("\n--- Daftar Barang ---\n");
    if (jumlah == 0) {
        printf("[!] Gudang masih kosong.\n");
        return;
    }
    tampilTabel(gudang, jumlah);
    printf("Total: %d jenis barang\n", jumlah);
}

static void menuUrutkan(void)
{
    printf("\n--- Urutkan Barang (Bubble Sort) ---\n");
    if (jumlah < 2) {
        printf("[!] Minimal harus ada 2 barang untuk diurutkan.\n");
        return;
    }

    printf("Urutkan berdasarkan:\n"
           " 1. Kode\n 2. Nama\n 3. Kategori\n 4. Stok\n 5. Harga\n");
    int k = (int)bacaAngka("Pilihan (1-5): ", 1, 5);

    printf("\nArah pengurutan:\n 1. Naik  (Ascending)\n 2. Turun (Descending)\n");
    int a = (int)bacaAngka("Pilihan (1-2): ", 1, 2);

    StatistikSort st;
    bubbleSort(gudang, jumlah, (KriteriaUrut)(k - 1), (ArahUrut)(a - 1), &st);

    printf("\n[OK] Barang berhasil diurutkan.\n\n");
    tampilTabel(gudang, jumlah);
    printf("Statistik: %d putaran, %d perbandingan, %d pertukaran\n",
           st.putaran, st.perbandingan, st.pertukaran);
}

static void tampilHasilCari(const int indeks[], int n, int perbandingan,
                            const char *pesanKosong)
{
    if (n == 0) {
        printf("\n[!] %s\n", pesanKosong);
    } else {
        Barang hasil[MAX_BARANG];
        for (int i = 0; i < n; i++)
            hasil[i] = gudang[indeks[i]];
        printf("\n[OK] Ditemukan %d barang.\n\n", n);
        tampilTabel(hasil, n);
    }
    printf("Jumlah perbandingan: %d\n", perbandingan);
}

static void menuCari(void)
{
    printf("\n--- Cari Barang (Linear Search) ---\n");
    if (jumlah == 0) {
        printf("[!] Gudang masih kosong.\n");
        return;
    }

    printf("Cari berdasarkan:\n"
           " 1. Kode      (persis)\n"
           " 2. Nama      (mengandung kata kunci)\n"
           " 3. Kategori  (mengandung kata kunci)\n"
           " 4. Stok menipis (stok <= batas)\n");
    int pilih = (int)bacaAngka("Pilihan (1-4): ", 1, 4);

    char kunci[128];
    char pesan[200];
    int indeks[MAX_BARANG];
    int perbandingan = 0, n = 0;

    switch (pilih) {
    case 1: {
        bacaBaris("Masukkan kode: ", kunci, sizeof kunci);
        keHurufBesar(kunci);
        int idx = linearSearchKode(gudang, jumlah, kunci, &perbandingan);
        if (idx >= 0) {
            indeks[0] = idx;
            n = 1;
        }
        snprintf(pesan, sizeof pesan, "Kode \"%s\" tidak ditemukan.", kunci);
        break;
    }
    case 2:
        bacaBaris("Masukkan nama / kata kunci: ", kunci, sizeof kunci);
        n = linearSearchTeks(gudang, jumlah, CARI_NAMA, kunci, indeks,
                             &perbandingan);
        snprintf(pesan, sizeof pesan,
                 "Tidak ada nama barang yang mengandung \"%s\".", kunci);
        break;
    case 3:
        bacaBaris("Masukkan kategori / kata kunci: ", kunci, sizeof kunci);
        n = linearSearchTeks(gudang, jumlah, CARI_KATEGORI, kunci, indeks,
                             &perbandingan);
        snprintf(pesan, sizeof pesan,
                 "Tidak ada kategori yang mengandung \"%s\".", kunci);
        break;
    default: {
        int batas = (int)bacaAngka("Batas stok: ", 0, STOK_MAKS);
        n = linearSearchStokMenipis(gudang, jumlah, batas, indeks,
                                    &perbandingan);
        snprintf(pesan, sizeof pesan,
                 "Tidak ada barang dengan stok <= %d.", batas);
        break;
    }
    }

    tampilHasilCari(indeks, n, perbandingan, pesan);
}

static void ubahStok(void)
{
    printf("\n--- Barang Masuk / Keluar ---\n");
    if (jumlah == 0) {
        printf("[!] Gudang masih kosong.\n");
        return;
    }

    char kode[128];
    bacaBaris("Kode barang: ", kode, sizeof kode);
    keHurufBesar(kode);

    int idx = linearSearchKode(gudang, jumlah, kode, NULL);
    if (idx == -1) {
        printf("\n[!] Kode \"%s\" tidak ditemukan.\n", kode);
        return;
    }

    Barang *b = &gudang[idx];
    printf("Barang: %s | Stok saat ini: %d\n\n", b->nama, b->stok);
    printf(" 1. Barang masuk  (stok bertambah)\n");
    printf(" 2. Barang keluar (stok berkurang)\n");
    int jenis = (int)bacaAngka("Pilihan (1-2): ", 1, 2);
    int qty   = (int)bacaAngka("Jumlah: ", 1, STOK_MAKS);

    if (jenis == 1) {
        if ((long long)b->stok + qty > STOK_MAKS) {
            printf("\n[!] Stok melebihi batas maksimum (%d).\n", STOK_MAKS);
            return;
        }
        b->stok += qty;
    } else {
        if (qty > b->stok) {
            printf("\n[!] Stok tidak cukup. Stok tersedia: %d\n", b->stok);
            return;
        }
        b->stok -= qty;
    }
    printf("\n[OK] Stok \"%s\" sekarang: %d\n", b->nama, b->stok);
}

static void hapusBarang(void)
{
    printf("\n--- Hapus Barang ---\n");
    if (jumlah == 0) {
        printf("[!] Gudang masih kosong.\n");
        return;
    }

    char kode[128], konfirmasi[16];
    bacaBaris("Kode barang: ", kode, sizeof kode);
    keHurufBesar(kode);

    int idx = linearSearchKode(gudang, jumlah, kode, NULL);
    if (idx == -1) {
        printf("\n[!] Kode \"%s\" tidak ditemukan.\n", kode);
        return;
    }

    printf("\n");
    tampilTabel(&gudang[idx], 1);
    bacaBaris("Yakin hapus barang ini? (y/n): ", konfirmasi, sizeof konfirmasi);

    if (tolower((unsigned char)konfirmasi[0]) != 'y') {
        printf("\n[!] Penghapusan dibatalkan.\n");
        return;
    }

    for (int i = idx; i < jumlah - 1; i++)
        gudang[i] = gudang[i + 1];
    jumlah--;
    printf("\n[OK] Barang berhasil dihapus.\n");
}

static void ringkasan(void)
{
    printf("\n--- Ringkasan Inventori ---\n");
    if (jumlah == 0) {
        printf("[!] Gudang masih kosong.\n");
        return;
    }

    long totalUnit = 0;
    long long totalNilai = 0;
    int habis = 0;
    char nilai[32];

    for (int i = 0; i < jumlah; i++) {
        totalUnit  += gudang[i].stok;
        totalNilai += (long long)gudang[i].stok * gudang[i].harga;
        if (gudang[i].stok == 0)
            habis++;
    }

    formatRupiah(totalNilai, nilai, sizeof nilai);
    printf("Jenis barang      : %d\n", jumlah);
    printf("Total unit stok   : %ld\n", totalUnit);
    printf("Nilai inventori   : %s\n", nilai);
    printf("Barang stok habis : %d\n", habis);
}

static void muatDataContoh(void)
{
    static const Barang contoh[] = {
        {"ATK-001", "Pulpen Gel Hitam",        "ATK",        120,     3500},
        {"ELK-014", "Kabel USB-C 1m",          "Elektronik",   8,    45000},
        {"MKN-007", "Mie Instan Goreng",       "Makanan",    300,     3200},
        {"ELK-003", "Mouse Wireless",          "Elektronik",  15,   125000},
        {"ATK-010", "Kertas A4 80gsm (rim)",   "ATK",         40,    52000},
        {"PRT-002", "Sabun Cuci Piring 800ml", "Perabot",      0,    18500},
        {"MKN-021", "Kopi Bubuk 200g",         "Makanan",      6,    28000},
        {"ELK-020", "Power Bank 10000mAh",     "Elektronik",  25,   189000},
        {"PRT-011", "Ember Plastik 10L",       "Perabot",     12,    21000},
        {"ATK-004", "Spidol Whiteboard",       "ATK",         75,     9000},
    };
    int total = (int)(sizeof contoh / sizeof contoh[0]);
    int ditambah = 0;

    for (int i = 0; i < total && jumlah < MAX_BARANG; i++) {
        if (linearSearchKode(gudang, jumlah, contoh[i].kode, NULL) == -1) {
            gudang[jumlah++] = contoh[i];
            ditambah++;
        }
    }
    printf("\n[OK] %d data contoh dimuat.\n", ditambah);
}

/* ------------------------------------------------------------------ */

int main(void)
{
    int pilihan;

    do {
        tampilMenu();
        pilihan = (int)bacaAngka("Pilih menu (0-8): ", 0, 8);

        switch (pilihan) {
        case 1: tambahBarang();   tekanEnter(); break;
        case 2: tampilSemua();    tekanEnter(); break;
        case 3: menuUrutkan();    tekanEnter(); break;
        case 4: menuCari();       tekanEnter(); break;
        case 5: ubahStok();       tekanEnter(); break;
        case 6: hapusBarang();    tekanEnter(); break;
        case 7: ringkasan();      tekanEnter(); break;
        case 8: muatDataContoh(); tekanEnter(); break;
        case 0: printf("\nTerima kasih. Program selesai.\n"); break;
        }
    } while (pilihan != 0);

    return 0;
}
