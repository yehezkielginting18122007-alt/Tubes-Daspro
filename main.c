/* PROGRAM UTAMA MARI PHOTO STUDIO */
#include "studio.h"

int main() {
    int menu;

    bacaData();   // FILE HANDLING: ambil data lama

    printf(HIJAU "\nHalo Guys! Selamat datang di Mari Photo Studio\n" RESET);
    printf("Data booking tersimpan: %d\n", jumlahBooking);

    do {
        tampilkanMenu();
        menu = inputAngka("Pilih menu: ");

        switch (menu) {
            case 1:
                tampilkanLayanan();
                break;
            case 2:
                bookingBaru();
                break;
            case 3:
                cekJadwal();
                break;
            case 4:
                daftarBooking();
                break;
            case 5:
                cariBooking();
                break;
            case 6:
                menuUbahStatus();
                break;
            case 7:
                rekapitulasi();
                break;
            case 0:
                simpanData();
                printf(HIJAU "\nTerima kasih telah menggunakan Mari Photo Studio!\n" RESET);
                break;
            default:
                printf(MERAH "\nMenu tidak tersedia!\n" RESET);
        }
    } while (menu != 0);

    return 0;
}
