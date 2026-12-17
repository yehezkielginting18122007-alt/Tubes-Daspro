/* BAGIAN LAPORAN: STATUS, PENCARIAN, DAN REKAP PENDAPATAN */
#include "studio.h"

void ubahStatus(struct Booking *b, int statusBaru) {
    b->status = statusBaru;
}

void menuUbahStatus() {
    int id, pilih;

    judul(KUNING, "                          UBAH STATUS BOOKING");

    if (jumlahBooking == 0) {
        printf(MERAH "Belum ada booking!\n" RESET);
        return;
    }
    id = inputRentang("Masukkan ID booking: ", 1, jumlahBooking);
    tampilkanSatuBooking(id - 1);

    if (booking[id - 1].status != 0) {
        printf(MERAH "Booking ini sudah %s, tidak bisa diubah.\n" RESET,
               namaStatus[booking[id - 1].status]);
        return;
    }

    printf("1. Tandai Selesai\n2. Batalkan Booking\n");
    pilih = inputRentang("Pilih: ", 1, 2);

    // POINTER: kirim alamat booking ke fungsi ubahStatus
    ubahStatus(&booking[id - 1], pilih);
    simpanData();
    printf(HIJAU "Status booking ID %d sekarang: %s\n" RESET, id, namaStatus[pilih]);
}

void cariBooking() {
    char cari[50];
    int i, ketemu = 0;

    judul(CYAN, "                              CARI BOOKING");
    printf("Masukkan nama klien: ");
    inputNama(cari);

    for (i = 0; i < jumlahBooking; i++) {
        if (strstr(booking[i].nama, cari) != NULL) {
            tampilkanSatuBooking(i);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        printf(MERAH "Booking atas nama \"%s\" tidak ditemukan!\n" RESET, cari);
    }
}

int hitungPendapatan(int index) {
    if (index == jumlahBooking) {
        return 0;
    }
    if (booking[index].status == 2) {
        return hitungPendapatan(index + 1);
    }
    return booking[index].total + hitungPendapatan(index + 1);
}

void rekapitulasi() {
    int k, i, jumlah, uang, aktif = 0;
    float rataRata;   // TIPE DATA FLOAT (bilangan desimal)

    judul(UNGU, "                           REKAP PENDAPATAN");

    if (jumlahBooking == 0) {
        printf(MERAH "Belum ada booking!\n" RESET);
        return;
    }

    printf("Jumlah Booking   : %d\n", jumlahBooking);
    printf(HIJAU "Total Pendapatan : Rp%d\n" RESET, hitungPendapatan(0));

    for (i = 0; i < jumlahBooking; i++) {
        if (booking[i].status != 2) {
            aktif++;
        }
    }
    if (aktif > 0) {
        rataRata = (float) hitungPendapatan(0) / aktif;   // type casting
        printf("Rata-rata/Booking: Rp%.2f\n", rataRata);
    }

    // NESTED LOOP: luar = kategori, dalam = semua booking
    judul(CYAN, "                        PENDAPATAN PER KATEGORI");
    for (k = 1; k <= 5; k++) {
        jumlah = 0;
        uang = 0;
        for (i = 0; i < jumlahBooking; i++) {
            if (daftarLayanan[booking[i].layanan].kategori == k && booking[i].status != 2) {
                jumlah++;
                uang += booking[i].total;
            }
        }
        printf("%-15s : %2d booking, Rp%d\n", namaKategori[k], jumlah, uang);
    }
    printf(GARIS);
}
