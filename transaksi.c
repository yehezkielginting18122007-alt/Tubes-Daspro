/* BAGIAN TRANSAKSI: CEK JADWAL DAN BOOKING BARU */
#include "studio.h"

int tanggalSama(int i, int d, int m, int y) {
    if (booking[i].status == 2) return 0;

    return booking[i].tanggal == d &&
           booking[i].bulan == m &&
           booking[i].tahun == y;
}

int cekBentrok(int d, int m, int y, int tipe, int sesi) {
    int i;

    // Desain memakai deadline, jadi tidak memakai jadwal tim.
    if (tipe == 3) return 0;

    for (i = 0; i < jumlahBooking; i++) {
        if (tanggalSama(i, d, m, y) && tipeBooking(i) == tipe) {

            // Video dan live memakai tim seharian.
            if (tipe != 1) return 1;

            // Foto bentrok jika tanggal DAN sesinya sama.
            if (booking[i].sesi == sesi) return 1;
        }
    }

    return 0;
}

void tampilkanJadwalTipe(int tipe) {
    int i, ada = 0;

    printf(UNGU "\n>> %s\n" RESET, namaTipe[tipe]);

    for (i = 0; i < jumlahBooking; i++) {
        if (booking[i].status == 0 && tipeBooking(i) == tipe) {
            printf("   %02d/%02d/%d  ", booking[i].tanggal,
                   booking[i].bulan, booking[i].tahun);
            cetakWaktu(i);
            printf(" %-28s %s\n",
                   daftarLayanan[booking[i].layanan].nama, booking[i].nama);
            ada = 1;
        }
    }

    if (!ada) printf(HIJAU "   Belum ada jadwal yang dibooking\n" RESET);
}

void tampilkanJadwalTanggal(int d, int m, int y) {
    int i, sesi, tipe, ada;

    printf("\nKetersediaan tanggal %02d/%02d/%d:\n", d, m, y);
    printf(GARIS);

    // Cek empat sesi studio foto.
    printf(UNGU "Studio Foto\n" RESET);
    for (sesi = 1; sesi <= 4; sesi++) {
        ada = 0;
        for (i = 0; i < jumlahBooking; i++) {
            if (tanggalSama(i, d, m, y) && tipeBooking(i) == 1 &&
                booking[i].sesi == sesi) {
                printf(MERAH "   %s : TERISI - %s\n" RESET,
                       namaSesi[sesi], booking[i].nama);
                ada = 1;
            }
        }
        if (!ada) printf(HIJAU "   %s : KOSONG\n" RESET, namaSesi[sesi]);
    }

    // Cek tim video (tipe 2) dan tim live (tipe 4).
    for (tipe = 2; tipe <= 4; tipe += 2) {
        printf(UNGU "%s\n" RESET, namaTipe[tipe]);
        ada = 0;

        for (i = 0; i < jumlahBooking; i++) {
            if (tanggalSama(i, d, m, y) && tipeBooking(i) == tipe) {
                printf(MERAH "   TERISI - %s (%s)\n" RESET,
                       booking[i].nama,
                       daftarLayanan[booking[i].layanan].nama);
                ada = 1;
            }
        }
        if (!ada) printf(HIJAU "   KOSONG\n" RESET);
    }

    // Desain hanya ditampilkan sebagai informasi deadline.
    printf(UNGU "Deadline Desain\n" RESET);
    ada = 0;
    for (i = 0; i < jumlahBooking; i++) {
        if (tanggalSama(i, d, m, y) && tipeBooking(i) == 3) {
            printf(KUNING "   %s (%s)\n" RESET,
                   daftarLayanan[booking[i].layanan].nama, booking[i].nama);
            ada = 1;
        }
    }
    if (!ada) printf("   Tidak ada deadline\n");

    printf(GARIS);
}

void cekJadwal() {
    int tipe, d, m, y, lagi;

    judul(CYAN, "                     JADWAL YANG SUDAH DIBOOKING");

    // Tahap 1: tampilkan booking berdasarkan jenis jadwal.
    for (tipe = 1; tipe <= 4; tipe++) {
        tampilkanJadwalTipe(tipe);
    }

    // Tahap 2: pengguna boleh mengecek tanggal beberapa kali.
    do {
        printf("\nCek tanggal yang diinginkan\n");
        d = inputRentang("Tanggal (1-31)   : ", 1, 31);
        m = inputRentang("Bulan (1-12)     : ", 1, 12);
        y = inputRentang("Tahun (2025-2030): ", 2025, 2030);

        if (!tanggalValid(d, m, y)) {
            printf(MERAH "Tanggal tidak ada di kalender!\n" RESET);
        } else {
            tampilkanJadwalTanggal(d, m, y);
        }

        lagi = inputRentang("Cek tanggal lain? (1 = Ya, 0 = Tidak): ", 0, 1);
    } while (lagi == 1);
}

void bookingBaru() {
    struct Booking b;
    int pilih, tipe, harga, diskon, diskonNatal, valid;

    // Pastikan array booking belum penuh.
    if (jumlahBooking >= MAKS_BOOKING) {
        printf(MERAH "\nData booking penuh!\n" RESET);
        return;
    }

    judul(UNGU, "                              BOOKING BARU");

    // 1. Minta nama klien.
    do {
        printf("Nama Klien: ");
        inputNama(b.nama);
        if (b.nama[0] == '\0')
            printf(MERAH "Nama tidak boleh kosong!\n" RESET);
    } while (b.nama[0] == '\0');

    // 2. Pilih layanan. Pilihan dikurangi 1 karena indeks array mulai dari 0.
    tampilkanLayanan();
    pilih = inputRentang("\nPilih layanan (1-29): ", 1, JUMLAH_LAYANAN);
    b.layanan = pilih - 1;
    tipe = daftarLayanan[b.layanan].tipe;

    printf(CYAN "\nLayanan dipilih: %s (%s)\n" RESET,
           daftarLayanan[b.layanan].nama, labelTipe[tipe]);

    // 3. Tampilkan jadwal yang sudah terisi untuk jenis layanan tersebut.
    judul(CYAN, "                     JADWAL YANG SUDAH DIBOOKING");
    tampilkanJadwalTipe(tipe);
    printf(GARIS);

    // 4. Minta tanggal dan ulangi jika tanggal atau jadwal tidak valid.
    do {
        valid = 1;
        b.sesi = 0;

        if (tipe == 3)
            printf("\nMasukkan tanggal DEADLINE dari klien\n");
        else
            printf("\nMasukkan tanggal acara\n");

        b.tanggal = inputRentang("Tanggal (1-31)   : ", 1, 31);
        b.bulan = inputRentang("Bulan (1-12)     : ", 1, 12);
        b.tahun = inputRentang("Tahun (2025-2030): ", 2025, 2030);

        if (!tanggalValid(b.tanggal, b.bulan, b.tahun)) {
            printf(MERAH "Tanggal tidak ada di kalender!\n" RESET);
            valid = 0;
        } else if (daftarLayanan[b.layanan].kategori == 5 && b.bulan != 12) {
            printf(MERAH "Paket Spesial Natal hanya untuk bulan Desember!\n" RESET);
            valid = 0;
        } else {
            // Hanya fotografi yang perlu memilih sesi.
            if (tipe == 1) {
                printf("\nSesi:\n");
                for (pilih = 1; pilih <= 4; pilih++)
                    printf("%d. %s\n", pilih, namaSesi[pilih]);
                b.sesi = inputRentang("Pilih sesi (1-4): ", 1, 4);
            }

            if (cekBentrok(b.tanggal, b.bulan, b.tahun, tipe, b.sesi)) {
                printf(MERAH "Jadwal bentrok! Pilih tanggal atau sesi lain.\n" RESET);
                valid = 0;
            }
        }
    } while (!valid);

    // 5. Hitung harga akhir setelah diskon biasa dan diskon Natal.
    harga = daftarLayanan[b.layanan].harga;
    diskon = hitungDiskon(harga);
    diskonNatal = hitungDiskonNatal(harga, b.bulan);
    b.total = harga - diskon - diskonNatal;

    judul(CYAN, "                           RINCIAN PEMBAYARAN");
    printf("Layanan      : %s\n", daftarLayanan[b.layanan].nama);
    printf("Harga        : Rp%d\n", harga);
    printf("Diskon       : Rp%d\n", diskon);
    if (diskonNatal > 0)
        printf(KUNING "Diskon Natal : Rp%d\n" RESET, diskonNatal);
    printf(KUNING "Total Bayar  : Rp%d\n" RESET, b.total);

    // 6. Terima pembayaran sampai uang mencukupi.
    do {
        b.bayar = inputAngka("\nMasukkan uang pembayaran: ");
        if (b.bayar < b.total)
            printf(MERAH "Uang pembayaran tidak mencukupi!\n" RESET);
    } while (b.bayar < b.total);

    // 7. Simpan booking ke array dan file.
    b.status = 0; // 0 berarti booking Aktif.
    booking[jumlahBooking] = b;
    jumlahBooking++;
    simpanData();

    // 8. Tampilkan bukti booking.
    judul(HIJAU, "                             BUKTI BOOKING");
    printf("ID Booking   : %d\n", jumlahBooking);
    printf("Nama Klien   : %s\n", b.nama);
    printf("Layanan      : %s (%s)\n",
           daftarLayanan[b.layanan].nama,
           namaKategori[daftarLayanan[b.layanan].kategori]);
    printf("Jadwal       : %02d/%02d/%d, ", b.tanggal, b.bulan, b.tahun);
    cetakWaktu(jumlahBooking - 1);
    printf("\n");
    printf(KUNING "Total Bayar  : Rp%d\n" RESET, b.total);
    printf("Uang Bayar   : Rp%d\n", b.bayar);
    printf("Kembalian    : Rp%d\n", b.bayar - b.total);

    if (b.bulan == 12)
        printf(HIJAU GARIS "                  SELAMAT NATAL & TERIMA KASIH TELAH BOOKING!\n" GARIS RESET);
    else
        printf(HIJAU GARIS "                       TERIMA KASIH TELAH BOOKING!\n" GARIS RESET);
}
