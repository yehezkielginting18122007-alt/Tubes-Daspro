MARI PHOTO STUDIO - SOURCE CODE TERPISAH

DAFTAR FILE:
- main.c        : program utama dan pilihan menu
- menu.c        : tampilan menu dan daftar booking
- layanan.c     : data layanan, warna teks, input, validasi tanggal
- transaksi.c   : pengecekan jadwal dan proses booking baru
- laporan.c     : ubah status, cari booking, rekap pendapatan
- penyimpanan.c : baca/simpan file dan perhitungan diskon
- data.c        : data global dan daftar layanan
- studio.h      : deklarasi fungsi, variabel global, dan warna teks
- data.h        : struct dan konstanta

CARA COMPILE (GCC):
Buka terminal pada folder ini, lalu jalankan:

gcc main.c data.c layanan.c menu.c transaksi.c laporan.c penyimpanan.c -o MariPhotoStudio

Jalankan di Windows:
MariPhotoStudio.exe

Jalankan di Linux/macOS:
./MariPhotoStudio

PENTING:
Semua file .c harus ikut dikompilasi bersama-sama. Jangan hanya membuka/compile main.c saja.
Warna teks menggunakan kode ANSI. Terminal modern umumnya mendukung warna ini.
File data_booking.dat akan dibuat otomatis di folder program dijalankan.
