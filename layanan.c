/* BAGIAN LAYANAN: warna, input, validasi tanggal, dan daftar layanan */
#include "studio.h"

void judul(char warna[], char teks[]) {
    printf("\n%s" GARIS "%s\n" GARIS RESET, warna, teks);
}

int inputAngka(char pesan[]) {
    int angka, hasil;
    char c;

    do {
        printf("%s", pesan);
        hasil = scanf("%d", &angka);
        if (hasil != 1) {
            printf(MERAH "Input harus berupa angka!\n" RESET);
        }
        do {
            scanf("%c", &c);
        } while (c != '\n');
    } while (hasil != 1);

    return angka;
}

int inputRentang(char pesan[], int min, int max) {
    int n;

    do {
        n = inputAngka(pesan);
        if (n < min || n > max) {
            printf(MERAH "Input harus %d-%d!\n" RESET, min, max);
        }
    } while (n < min || n > max);

    return n;
}

void inputNama(char nama[]) {
    char c;
    int n = 0;

    do {
        scanf("%c", &c);
        if (c != '\n' && n < 49) {
            nama[n] = c;
            n++;
        }
    } while (c != '\n');

    nama[n] = '\0';
}

int tanggalValid(int d, int m, int y) {
    int hariBulan[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // OPERATOR: modulus (%) dan logika (&&, ||)
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
        hariBulan[2] = 29;
    }
    if (d < 1 || d > hariBulan[m]) {
        return 0;
    }
    return 1;
}

void tampilkanLayanan() {
    int k, i;

    judul(CYAN, "                             DAFTAR LAYANAN");

    for (k = 1; k <= 5; k++) {
        if (k == 5) {
            printf(KUNING "\n>> %s (khusus tanggal di bulan Desember)\n" RESET, namaKategori[k]);
        } else {
            printf(UNGU "\n>> %s\n" RESET, namaKategori[k]);
        }
        for (i = 0; i < JUMLAH_LAYANAN; i++) {
            if (daftarLayanan[i].kategori == k) {
                printf("%2d. %-28s %-9s Rp%d\n", i + 1, daftarLayanan[i].nama,
                       labelTipe[daftarLayanan[i].tipe], daftarLayanan[i].harga);
            }
        }
    }
    printf(GARIS);
    printf("Diskon     : 5%% (harga >= Rp1.000.000), 10%% (harga >= Rp2.000.000)\n");
    printf(KUNING "Promo Natal: tambahan diskon 10%% untuk jadwal di bulan Desember\n" RESET);
}
