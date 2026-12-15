/* Data global Mari Photo Studio */
#include "studio.h"

struct Booking booking[MAKS_BOOKING];
int jumlahBooking = 0;

struct Layanan daftarLayanan[JUMLAH_LAYANAN] = {
    // FOTOGRAFI (per sesi di studio)
    {"Foto Studio Personal",        1, 1,  150000},
    {"Foto Couple",                 1, 1,  250000},
    {"Foto Keluarga",               1, 1,  300000},
    {"Foto Wisuda",                 1, 1,  250000},
    {"Foto Produk",                 1, 1,  400000},
    {"Foto Maternity",              1, 1,  350000},
    {"Foto Baby / Newborn",         1, 1,  400000},
    {"Pas Foto & Foto CV",          1, 1,   50000},
    // VIDEOGRAFI (per hari)
    {"Video Prewedding",            2, 2, 1500000},
    {"Video Wedding Cinematic",     2, 2, 3500000},
    {"Video Company Profile",       2, 2, 2500000},
    {"Video Reels / TikTok",        2, 2,  500000},
    {"Video Klip Musik",            2, 2, 3000000},
    {"Video Dokumentasi Acara",     2, 2, 1200000},
    // DESAIN GRAFIS (deadline dari klien)
    {"Desain Logo",                 3, 3,  400000},
    {"Desain Poster",               3, 3,  150000},
    {"Desain Undangan Digital",     3, 3,  200000},
    {"Desain Feed Instagram",       3, 3,  300000},
    {"Desain Banner / Spanduk",     3, 3,  200000},
    {"Desain Kemasan Produk",       3, 3,  500000},
    // LIVE STREAMING (per hari)
    {"Live Streaming Event",        4, 4, 1000000},
    {"Live Podcast",                4, 4,  600000},
    {"Live Jualan Online",          4, 4,  350000},
    {"Live Konser / Ibadah",        4, 4, 1500000},
    // SPESIAL NATAL (khusus bulan Desember)
    {"Foto Keluarga Natal",         5, 1,  250000},
    {"Foto Couple Natal",           5, 1,  200000},
    {"Video Ucapan Natal",          5, 2,  750000},
    {"Desain Kartu Natal",          5, 3,  100000},
    {"Live Ibadah Natal",           5, 4, 1200000}
};

char namaKategori[6][20] = {"", "Fotografi", "Videografi", "Desain Grafis",
                            "Live Streaming", "Spesial Natal"};
char namaTipe[5][25] = {"", "Studio Foto (per sesi)", "Tim Video (per hari)",
                        "Tim Desain (deadline)", "Tim Live (per hari)"};
char labelTipe[5][10] = {"", "Per Sesi", "Per Hari", "Deadline", "Per Hari"};
char namaSesi[5][15] = {"", "08.00-11.00", "11.00-14.00", "14.00-17.00", "18.00-21.00"};
char namaStatus[3][10] = {"Aktif", "Selesai", "Batal"};
