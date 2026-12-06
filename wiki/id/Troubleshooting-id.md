<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Pemecahan masalah

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · **Bahasa Indonesia** · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](Troubleshooting) adalah acuan yang berlaku.

Sebagian besar jawaban ada di log: klik kanan ikon di area pemberitahuan → **Buka file log**. Setiap baris
diawali dengan waktu, jadi cari saat kejadiannya.

## Tidak terjadi apa-apa saat layar menyala lagi

- Apakah ikonnya ada dan menampilkan *Memantau* saat Anda mengarahkan kursor ke atasnya? *Dijeda* berarti
  **Pulihkan otomatis** mati.
- Apakah log menampilkan `Event: display changed` pada waktu itu? Jika tidak, Windows tidak melaporkan perubahan.
  Coba **Pulihkan tata letak sekarang**.
- Log menampilkan `Layout differs (attempt 3)` lalu tidak ada apa-apa lagi: tiga percobaan tidak bertahan, jadi
  Display Warden menunggu perubahan layar tersambung berikutnya. Baris `is:` dan `should be:` menunjukkan apa
  yang berbeda, dan `SetDisplayConfig:` menunjukkan jawaban Windows.

## “Tidak semua layar terdeteksi”

Sebuah layar dari tata letak yang tersimpan tidak terlihat oleh Windows. Jika ada receiver AV di antaranya,
receiver mungkin butuh beberapa detik lebih lama daripada TV. Jika layar benar-benar menyala dan tetap hilang,
simpan tata letak lagi: mungkin layar itu dicolokkan ke port yang berbeda dari sebelumnya.

## “Pemulihan gagal”

Cari baris `SetDisplayConfig:` di log. Jawaban yang umum:

| Angka | Artinya | Yang perlu dilakukan |
|---|---|---|
| 87 | Windows tidak menerima tata letak apa adanya | Simpan tata letak lagi dengan semua layar menyala |
| 31 | Driver grafis menolaknya | Perbarui driver, lalu simpan lagi |
| 5 | Akses ditolak | Terjadi di layar kunci atau dalam sesi desktop jarak jauh; dicoba lagi saat Anda kembali |

`A graphics card of the saved layout is not there` berarti kartu grafis diganti atau dipindah ke slot
lain: simpan tata letak lagi.

## Layar berkedip saat tata letak dipulihkan

Itu normal, hal yang sama terjadi saat Anda mengubah tata letak di pengaturan Windows. Terjadi sekali per
pemulihan, paling banyak 3 kali berturut-turut.

## Windows SmartScreen atau antivirus saya memperingatkan tentang exe

Exe ini tidak ditandatangani kode, jadi Windows belum mengenalnya. Periksa checksum SHA256 dengan
rilis (lihat SECURITY.md) lalu pilih **Info selengkapnya → Tetap jalankan**.

## Masih buntu?

Buka [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) dengan formulir laporan bug
dan tempelkan baris log.
