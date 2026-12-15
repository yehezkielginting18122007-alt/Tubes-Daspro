# Mari Photo Studio - Sistem Booking Studio Foto, Video, Desain, dan Live Streaming

Program aplikasi konsol (terminal) berbahasa C untuk mengelola booking layanan **Mari Photo Studio**.

## 1. Anggota Kelompok

| No | Nama | NIM | Peran |
|----|------|-----|-------|
| 1 | Yehezkiel Ginting | 261402122 | Ketua, `main.c`, `data.c` |
| 2 | Teko Yikwa | 261402079 | `menu.c`, `README` |
| 3 | Muhammad Azhar Fasciana Daristan | 261402091 | `layanan.c` |
| 4 | Naurah Dzakiyah Wijaya | 261402066 | `penyimpanan.c`, `data.h` |
| 5 | Giftsan Samekh Pasaribu | 261402103 | `laporan.c` |
| 6 | Albani Muhammad Abror Harahap | 261402041 | `transaksi.c`, `studio.h` |

---

## 2. Deskripsi & Skenario Program

### Masalah yang diselesaikan
Studio kreatif yang melayani banyak jenis jasa (foto, video, desain, live streaming) sering mencatat booking secara manual. Akibatnya:
- Jadwal **bentrok** (dua klien memesan sesi atau tim yang sama di waktu yang sama).
- **Perhitungan harga dan diskon** salah atau lambat.
- Data booking **hilang** dan rekap pendapatan harus dihitung ulang dengan tangan.

### Cara kerja umum
Program ini mencatat booking klien, mengecek bentrok jadwal secara otomatis, menghitung diskon, menyimpan data ke file, dan menampilkan rekap pendapatan.

- **29 layanan** dalam 5 kategori: Fotografi (8), Videografi (6), Desain Grafis (6), Live Streaming (4), dan Spesial Natal (5).
- **Aturan jadwal** berbeda per tipe layanan:
  - **Foto** (tipe 1): per sesi. Ada 4 sesi per hari (08.00-11.00, 11.00-14.00, 14.00-17.00, 18.00-21.00). Bentrok jika tanggal dan sesinya sama.
  - **Video** (tipe 2) dan **Live** (tipe 4): tim dipakai seharian. Bentrok jika tanggalnya sama.
  - **Desain** (tipe 3): memakai tanggal deadline dari klien, sehingga tidak pernah bentrok.
- **Diskon**:
  - Harga >= Rp1.000.000: diskon 5%.
  - Harga >= Rp2.000.000: diskon 10%.
  - Promo Natal: tambahan diskon 10% untuk jadwal di bulan Desember.
  - Paket Spesial Natal hanya bisa dipesan untuk tanggal di bulan Desember.
- Data disimpan otomatis ke file `data_booking.dat`, sehingga tetap ada saat program dibuka lagi.

---

## 3. Alur Program

```mermaid
flowchart TD
    A([Mulai]) --> B[bacaData: ambil data dari file]
    B --> C[Tampilkan sapaan dan jumlah data]
    C --> D[Tampilkan menu]
    D --> E{Pilihan menu}
    E -->|1| F[Daftar Layanan]
    E -->|2| G[Booking Baru]
    E -->|3| H[Cek Jadwal]
    E -->|4| I[Daftar Booking]
    E -->|5| J[Cari Booking]
    E -->|6| K[Ubah Status]
    E -->|7| L[Rekap Pendapatan]
    E -->|0| M[simpanData]
    F --> D
    G --> D
    H --> D
    I --> D
    J --> D
    K --> D
    L --> D
    M --> N([Selesai])
```

### Langkah-langkah
1. Program dimulai dan `bacaData()` memuat data booking lama dari `data_booking.dat` (jika ada).
2. Menu utama ditampilkan, pengguna memilih 0-7.
3. `switch-case` di `main()` memanggil fungsi sesuai pilihan.
4. Setelah satu fitur selesai, program kembali ke menu (perulangan `do-while`).
5. Pilihan **0** menjalankan `simpanData()` lalu program berhenti.

### Alur fitur Booking Baru
1. Input nama klien (tidak boleh kosong).
2. Pilih layanan (1-29), lalu program menampilkan jadwal yang sudah terisi untuk tipe layanan itu.
3. Input tanggal. Ulangi jika tanggal tidak ada di kalender, paket Natal dipesan di luar Desember, atau jadwal bentrok.
4. Khusus foto: pilih sesi (1-4).
5. Hitung harga akhir: `harga - diskon - diskon Natal`.
6. Input uang pembayaran sampai mencukupi.
7. Simpan booking ke array dan file, lalu cetak bukti booking beserta kembalian.

---

## 4. Struktur Data & Variabel Utama

### Konstanta (`data.h`)

| Konstanta | Nilai | Kegunaan |
|-----------|-------|----------|
| `MAKS_BOOKING` | 100 | Kapasitas maksimum data booking |
| `JUMLAH_LAYANAN` | 29 | Jumlah layanan yang tersedia |
| `NAMA_FILE` | `"data_booking.dat"` | Nama file penyimpanan |

### `struct Booking` (data.h)

| Atribut | Tipe | Keterangan |
|---------|------|------------|
| `nama` | `char[50]` | Nama klien |
| `layanan` | `int` | Indeks layanan di `daftarLayanan` (0-28) |
| `tanggal`, `bulan`, `tahun` | `int` | Jadwal acara atau deadline |
| `sesi` | `int` | 1-4 untuk layanan foto, 0 untuk lainnya |
| `total` | `int` | Total yang harus dibayar setelah diskon |
| `bayar` | `int` | Uang yang dibayarkan klien |
| `status` | `int` | 0 = Aktif, 1 = Selesai, 2 = Batal |

### `struct Layanan` (data.h)

| Atribut | Tipe | Keterangan |
|---------|------|------------|
| `nama` | `char[35]` | Nama layanan |
| `kategori` | `int` | 1 Foto, 2 Video, 3 Desain, 4 Live, 5 Natal |
| `tipe` | `int` | 1 Sesi, 2 Hari, 3 Deadline, 4 Hari |
| `harga` | `int` | Harga dasar (Rp) |

### Variabel global (`data.c`, dideklarasikan `extern` di `studio.h`)

| Variabel | Tipe | Kegunaan |
|----------|------|----------|
| `booking` | `struct Booking[MAKS_BOOKING]` | Array penyimpan semua booking |
| `jumlahBooking` | `int` | Jumlah booking yang sudah tersimpan |
| `daftarLayanan` | `struct Layanan[JUMLAH_LAYANAN]` | Daftar 29 layanan beserta harga |
| `namaKategori` | `char[6][20]` | Nama kategori (indeks 1-5) |
| `namaTipe` | `char[5][25]` | Nama jenis jadwal (studio, tim video, tim desain, tim live) |
| `labelTipe` | `char[5][10]` | Label singkat: Per Sesi, Per Hari, Deadline |
| `namaSesi` | `char[5][15]` | Jam tiap sesi foto (indeks 1-4) |
| `namaStatus` | `char[3][10]` | Aktif, Selesai, Batal |

### Makro warna dan garis (`studio.h`)
`RESET`, `MERAH`, `HIJAU`, `KUNING`, `UNGU`, `CYAN` (kode warna ANSI) dan `GARIS` (garis pemisah tampilan).

---

## 5. Daftar Fungsi & Prosedur

### Pengelompokan file

| File | Jenis | Isi |
|------|-------|-----|
| `data.h` | Header | Konstanta, `struct Booking`, `struct Layanan` |
| `studio.h` | Header | `#include`, makro warna, deklarasi `extern`, prototype semua fungsi |
| `main.c` | Source | Program utama |
| `data.c` | Source | Definisi variabel global dan data layanan |
| `menu.c` | Source | Tampilan menu dan daftar booking |
| `layanan.c` | Source | Input, validasi, dan daftar layanan |
| `transaksi.c` | Source | Cek jadwal dan booking baru |
| `laporan.c` | Source | Ubah status, pencarian, rekap pendapatan |
| `penyimpanan.c` | Source | File handling dan perhitungan diskon |

### `main.c`

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `main` | - | Memuat data, menampilkan menu dalam perulangan, memanggil fungsi sesuai pilihan |

### `menu.c`

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `tampilkanMenu` | - | Menampilkan menu utama dan info promo Natal |
| `tipeBooking` | `int i` | Mengembalikan tipe layanan dari booking ke-`i` |
| `cetakWaktu` | `int i` | Mencetak sesi, "Deadline", atau "Seharian" sesuai tipe booking |
| `tampilkanSatuBooking` | `int i` | Menampilkan detail satu booking |
| `daftarBooking` | - | Menampilkan semua booking |

### `layanan.c`

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `judul` | `char warna[]`, `char teks[]` | Mencetak judul berwarna dengan garis pemisah |
| `inputAngka` | `char pesan[]` | Membaca bilangan bulat, mengulang jika input bukan angka |
| `inputRentang` | `char pesan[]`, `int min`, `int max` | Membaca angka dan mengulang sampai berada di rentang `min`-`max` |
| `inputNama` | `char nama[]` | Membaca satu baris teks (boleh memuat spasi), maksimal 49 karakter |
| `tanggalValid` | `int d`, `int m`, `int y` | Mengecek tanggal valid, termasuk tahun kabisat. Mengembalikan 1 atau 0 |
| `tampilkanLayanan` | - | Menampilkan daftar layanan per kategori beserta info diskon |

### `penyimpanan.c`

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `simpanData` | - | Menulis `jumlahBooking` dan array `booking` ke file biner |
| `bacaData` | - | Membaca data dari file saat program mulai |
| `hitungDiskon` | `int harga` | Mengembalikan diskon 5% atau 10% berdasarkan harga |
| `hitungDiskonNatal` | `int harga`, `int bulan` | Mengembalikan diskon 10% jika bulan = 12, selain itu 0 |

### `transaksi.c`

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `tanggalSama` | `int i`, `int d`, `int m`, `int y` | Mengecek apakah booking ke-`i` (yang tidak batal) berada di tanggal tersebut |
| `cekBentrok` | `int d`, `int m`, `int y`, `int tipe`, `int sesi` | Mengembalikan 1 jika jadwal bentrok dengan booking lain |
| `tampilkanJadwalTipe` | `int tipe` | Menampilkan booking aktif untuk satu jenis jadwal |
| `tampilkanJadwalTanggal` | `int d`, `int m`, `int y` | Menampilkan ketersediaan studio, tim video, tim live, dan deadline desain pada satu tanggal |
| `cekJadwal` | - | Menu cek jadwal, bisa mengecek tanggal berkali-kali |
| `bookingBaru` | - | Proses booking lengkap: input, validasi, diskon, pembayaran, bukti |

### `laporan.c`

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `ubahStatus` | `struct Booking *b`, `int statusBaru` | Mengubah status sebuah booking lewat pointer |
| `menuUbahStatus` | - | Menu untuk menandai booking Selesai atau Batal |
| `cariBooking` | - | Mencari booking berdasarkan sebagian nama klien |
| `hitungPendapatan` | `int index` | Menjumlahkan total booking (kecuali yang batal) secara rekursif |
| `rekapitulasi` | - | Menampilkan total, rata-rata, dan pendapatan per kategori |

---

## 6. Implementasi Teknis Tambahan

| Konsep | Lokasi | Penjelasan |
|--------|--------|------------|
| **File Handling** | `penyimpanan.c` (`simpanData`, `bacaData`) | Memakai `fopen`, `fwrite`, `fread`, `fclose` pada file biner `data_booking.dat`. `bacaData()` dipanggil di awal `main()`, `simpanData()` dipanggil saat keluar, setelah booking baru, dan setelah ubah status. |
| **Pointer** | `laporan.c` (`ubahStatus`) | Fungsi menerima `struct Booking *b`. Pemanggilan di `menuUbahStatus` memakai `&booking[id - 1]`, lalu status diubah dengan `b->status`. Pointer juga dipakai pada `FILE *fp` dan parameter array `char[]`. |
| **Nested Loop** | `laporan.c` (`rekapitulasi`) | Perulangan luar per kategori (1-5), perulangan dalam per booking, untuk menghitung jumlah dan pendapatan tiap kategori. |
| | `transaksi.c` (`tampilkanJadwalTanggal`) | Perulangan sesi (1-4) berisi perulangan booking, dan perulangan tipe berisi perulangan booking. |
| **Rekursi** | `laporan.c` (`hitungPendapatan`) | Fungsi memanggil dirinya sendiri dengan `index + 1`. Basis rekursi: `index == jumlahBooking`. |
| **Array of Struct** | `data.c` | `booking[]` dan `daftarLayanan[]`. |
| **Float & Type Casting** | `laporan.c` (`rekapitulasi`) | `rataRata = (float) hitungPendapatan(0) / aktif;` |
| **String (`strstr`)** | `laporan.c` (`cariBooking`) | Pencarian sebagian nama klien. |
| **Validasi tahun kabisat** | `layanan.c` (`tanggalValid`) | Operator `%`, `&&`, dan `||`. |

---

## 7. Cara Menjalankan Program

Program dipecah menjadi beberapa file `.c` dan `.h`, jadi **semua file `.c` harus dikompilasi bersamaan**. File `.h` tidak perlu ditulis di perintah karena sudah di-`#include`.

### Kompilasi (GCC)
Buka terminal di folder program, lalu jalankan:

```bash
gcc main.c data.c layanan.c menu.c transaksi.c laporan.c penyimpanan.c -o MariPhotoStudio
```

### Menjalankan
- Windows:
  ```
  MariPhotoStudio.exe
  ```
- Linux / macOS:
  ```bash
  ./MariPhotoStudio
  ```

### Catatan
- Jangan hanya meng-compile `main.c`, karena fungsi dan data ada di file lain.
- Warna teks memakai kode ANSI. Terminal modern umumnya mendukung (di Windows disarankan Windows Terminal atau terminal VS Code).
- File `data_booking.dat` dibuat otomatis di folder tempat program dijalankan. Hapus file ini untuk mengosongkan semua data.
