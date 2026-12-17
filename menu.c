/* BAGIAN MENU DAN TAMPILAN DATA BOOKING */
#include "studio.h"

void tampilkanMenu() {
    judul(CYAN, "                 MARI PHOTO STUDIO - FOTO | VIDEO | DESAIN | LIVE");
    printf(KUNING "   *** PROMO NATAL: diskon 10%% untuk semua booking di bulan Desember! ***\n" RESET);
    printf("1. Daftar Layanan\n");
    printf("2. Booking Baru\n");
    printf("3. Cek Jadwal\n");
    printf("4. Daftar Booking\n");
    printf("5. Cari Booking\n");
    printf("6. Ubah Status Booking\n");
    printf("7. Rekap Pendapatan\n");
    printf("0. Keluar\n");
    printf(CYAN GARIS RESET);
}

int tipeBooking(int i) {
    return daftarLayanan[booking[i].layanan].tipe;
}

void cetakWaktu(int i) {
    int tipe = tipeBooking(i);

    if (tipe == 1) {
        printf("%-12s", namaSesi[booking[i].sesi]);
    } else if (tipe == 3) {
        printf("%-12s", "Deadline");
    } else {
        printf("%-12s", "Seharian");
    }
}

void tampilkanSatuBooking(int i) {
    printf("\nID Booking  : %d\n", i + 1);
    printf("Nama Klien  : %s\n", booking[i].nama);
    printf("Layanan     : %s\n", daftarLayanan[booking[i].layanan].nama);
    printf("Jadwal      : %02d/%02d/%d, ", booking[i].tanggal, booking[i].bulan, booking[i].tahun);
    cetakWaktu(i);
    printf("\n");
    printf("Total Bayar : Rp%d\n", booking[i].total);
    printf("Status      : %s\n", namaStatus[booking[i].status]);
    printf("-----------------------------------------------\n");
}

void daftarBooking() {
    int i = 0;

    judul(CYAN, "                             DAFTAR BOOKING");

    if (jumlahBooking == 0) {
        printf(MERAH "Belum ada booking!\n" RESET);
        return;
    }
    while (i < jumlahBooking) {
        tampilkanSatuBooking(i);
        i++;
    }
}
