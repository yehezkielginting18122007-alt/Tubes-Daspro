#ifndef STUDIO_H
#define STUDIO_H

#include <stdio.h>
#include <string.h>
#include "data.h"

/* Warna teks terminal */
#define RESET  "\033[0m"
#define MERAH  "\033[31m"
#define HIJAU  "\033[32m"
#define KUNING "\033[33m"
#define UNGU   "\033[35m"
#define CYAN   "\033[36m"
#define GARIS  "==========================================================================\n"

/* Data yang digunakan bersama oleh beberapa file .c */
extern struct Booking booking[MAKS_BOOKING];
extern int jumlahBooking;
extern struct Layanan daftarLayanan[JUMLAH_LAYANAN];
extern char namaKategori[6][20];
extern char namaTipe[5][25];
extern char labelTipe[5][10];
extern char namaSesi[5][15];
extern char namaStatus[3][10];

/* layanan.c */
void judul(char warna[], char teks[]);
int inputAngka(char pesan[]);
int inputRentang(char pesan[], int min, int max);
void inputNama(char nama[]);
int tanggalValid(int d, int m, int y);
void tampilkanLayanan(void);

/* menu.c */
void tampilkanMenu(void);
int tipeBooking(int i);
void cetakWaktu(int i);
void tampilkanSatuBooking(int i);
void daftarBooking(void);

/* penyimpanan.c */
void simpanData(void);
void bacaData(void);
int hitungDiskon(int harga);
int hitungDiskonNatal(int harga, int bulan);

/* transaksi.c */
int tanggalSama(int i, int d, int m, int y);
int cekBentrok(int d, int m, int y, int tipe, int sesi);
void tampilkanJadwalTipe(int tipe);
void tampilkanJadwalTanggal(int d, int m, int y);
void cekJadwal(void);
void bookingBaru(void);

/* laporan.c */
void ubahStatus(struct Booking *b, int statusBaru);
void menuUbahStatus(void);
void cariBooking(void);
int hitungPendapatan(int index);
void rekapitulasi(void);

#endif
 