/* BAGIAN PENYIMPANAN FILE DAN PERHITUNGAN DISKON */
#include "studio.h"

void simpanData() {
    FILE *fp = fopen(NAMA_FILE, "wb");

    if (fp == NULL) {
        printf(MERAH "Gagal menyimpan data!\n" RESET);
        return;
    }
    fwrite(&jumlahBooking, sizeof(int), 1, fp);
    fwrite(booking, sizeof(struct Booking), jumlahBooking, fp);
    fclose(fp);
}

void bacaData() {
    FILE *fp = fopen(NAMA_FILE, "rb");

    if (fp == NULL) {
        return;   // file belum ada (program baru pertama kali dijalankan)
    }
    fread(&jumlahBooking, sizeof(int), 1, fp);
    if (jumlahBooking < 0 || jumlahBooking > MAKS_BOOKING) {
        jumlahBooking = 0;   // file rusak / versi lama
    }
    fread(booking, sizeof(struct Booking), jumlahBooking, fp);
    fclose(fp);
}

int hitungDiskon(int harga) {
    if (harga >= 2000000) {
        return harga * 10 / 100;
    } else if (harga >= 1000000) {
        return harga * 5 / 100;
    } else {
        return 0;
    }
}

int hitungDiskonNatal(int harga, int bulan) {
    if (bulan == 12) {
        return harga * 10 / 100;
    }
    return 0;
}
