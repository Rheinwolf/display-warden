<!-- translation: SECURITY.md 81516e1f855e91f8 -->
# Kebijakan keamanan

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · **Bahasa Indonesia** · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../SECURITY.md) adalah acuan yang berlaku.

## Versi yang didukung

Hanya rilis terbaru yang mendapat perbaikan.

| Versi | Didukung |
|---|---|
| 0.0.x | ya |
| lebih lama | tidak, mohon perbarui |

## Melaporkan masalah

Mohon laporkan masalah keamanan secara **privat**, bukan di issue publik: gunakan
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) di tab
Security. Anda akan mendapat jawaban secepat mungkin; ini proyek hobi, jadi mungkin butuh beberapa hari.

## Apa yang dilakukan Display Warden di PC Anda

Program ini hanya satu exe yang berjalan dengan hak pengguna biasa milik Anda. Program ini tidak pernah meminta hak administrator.

- Program ini membaca dan mengatur tata letak layar dengan fungsi Windows `QueryDisplayConfig`,
  `SetDisplayConfig` dan `DisplayConfigGetDeviceInfo`, fungsi yang sama dengan yang dipakai pengaturan tampilan Windows.
- Program ini menulis dua file ke `%APPDATA%\DisplayWarden`: `layout.dat` (tata letak yang tersimpan) dan
  `log.txt` (paling besar 1 MB, lalu program memulai yang baru dan menyimpan yang terakhir sebagai `log.txt.old`).
- Program ini menyimpan pengaturannya di `HKEY_CURRENT_USER\Software\DisplayWarden` dan, hanya jika Anda
  mengaktifkannya, entri autostart di `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Program ini **tidak membuat koneksi jaringan** dan tidak menjalankan program lain, kecuali bahwa
  **Buka file log** dan **Buka folder data** meminta Windows membuka file atau folder itu dengan program
  yang biasa Anda pakai.

## Cara program melindungi dirinya

- **Tanpa penanaman DLL:** DLL Windows hanya dimuat dari `System32`, tidak pernah dari folder tempat exe
  diunduh.
- **Tata letak yang tersimpan diperiksa sebelum dipakai:** `layout.dat` hanya dibaca jika ukuran, versi, dan
  ukuran strukturnya tepat benar, setiap rujukan di dalamnya menunjuk ke tempat yang sah, dan setiap nama
  punya akhir. File yang rusak atau disusupkan diabaikan, tidak pernah dipakai setengah-setengah. Tes di
  `tests/` sengaja memberinya file rusak.
- **Tidak ada tata letak yang salah untuk perangkat keras Anda:** tata letak hanya dikirim ke Windows jika setiap
  kartu grafis di dalamnya ditemukan kembali lewat path perangkatnya. Jika tidak, Display Warden tidak
  melakukan apa pun dan menulis alasannya ke log.
- **Tanpa putaran berkedip:** tata letak yang tidak bertahan dicoba paling banyak 3 kali, lalu Display Warden
  menunggu sampai layar yang tersambung berubah.
- **Penyimpanan aman:** tata letak baru ditulis ke file baru yang kemudian mengambil alih namanya, sehingga
  kerusakan saat menyimpan tidak pernah meninggalkan tata letak yang setengah tertulis.
- **Build yang diperkeras:** exe dibangun dengan ASLR (juga high entropy), DEP, perlindungan stack, dan
  `_FORTIFY_SOURCE`, peringatan dihitung sebagai error, dan GitHub Actions dipatok ke commit penuh.

## Exe ini tidak ditandatangani kode

Penandatanganan kode memakan biaya setiap tahun, jadi exe tidak ditandatangani dan Windows SmartScreen
mungkin memperingatkan Anda. Setiap rilis mencantumkan checksum SHA256 dari exe dan zip, yang dibangun oleh
GitHub Actions dari kode di repositori ini. Untuk memeriksa unduhan Anda, di PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

Hasilnya harus sama dengan baris untuk `DisplayWarden.exe` di rilis.

## Apa isi log

Waktu, nama layar Anda (seperti yang dilaporkan layar itu sendiri), path perangkat kartu grafis Anda, dan
tata letak dalam bentuk angka. Tanpa nama pengguna, tanpa path folder, tanpa apa pun tentang file atau jendela Anda.
