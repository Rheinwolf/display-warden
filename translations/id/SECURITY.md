<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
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
| 0.2.x | ya |
| lebih lama | tidak, mohon perbarui |

## Melaporkan masalah

Mohon laporkan masalah keamanan secara **privat**, bukan di issue publik: gunakan
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) di tab
Security. Anda akan mendapat jawaban secepat mungkin; ini proyek hobi, jadi mungkin butuh beberapa hari.

## Apa yang dilakukan Display Warden di PC Anda

Program ini hanya satu exe yang berjalan dengan hak pengguna biasa milik Anda. Program ini tidak pernah meminta hak administrator, begitu pula setup-nya.

- Program ini membaca dan mengatur tata letak layar dengan fungsi Windows `QueryDisplayConfig`,
  `SetDisplayConfig` dan `DisplayConfigGetDeviceInfo`, fungsi yang sama dengan yang dipakai pengaturan tampilan Windows.
- Program ini menulis dua file ke `%APPDATA%\DisplayWarden`: `layout.dat` (tata letak yang tersimpan) dan
  `log.txt` (paling besar 1 MB, lalu program memulai yang baru dan menyimpan yang terakhir sebagai `log.txt.old`).
- Program ini menyimpan pengaturannya di `HKEY_CURRENT_USER\Software\DisplayWarden` dan, hanya jika Anda
  mengaktifkannya, entri autostart di `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Program ini **tidak membuat koneksi jaringan** dan tidak menjalankan program lain, kecuali bahwa
  **Buka file log** dan **Buka folder data** meminta Windows membuka file atau folder itu dengan program
  yang biasa Anda pakai, dan tautan di jendela membuka halaman proyek ini di browser Anda.

## Apa yang dilakukan setup

`DisplayWarden-<version>-setup.exe` membawa programnya di dalam dan memasangnya hanya untuk akun Windows Anda:

- Setup menyalin `DisplayWarden.exe` dan dirinya sendiri sebagai `uninstall.exe` ke
  `%LOCALAPPDATA%\Programs\Display Warden` atau folder yang Anda pilih (folder di drive berhuruf; path
  jaringan, `..`, dan karakter aneh ditolak). Display Warden yang sedang berjalan ditutup lebih dulu, dan
  program baru ditulis di samping yang lama lalu mengambil namanya, sehingga pembaruan yang gagal tidak
  pernah meninggalkan setengah program.
- Setup menulis entri untuk **Pengaturan → Aplikasi** di
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, entri autostart
  jika Anda mau, dan pintasan yang Anda pilih. Tidak ada apa pun di luar folder pengguna dan registry Anda sendiri.
- Uninstaller hanya menghapus file yang ditaruh setup di sana, dan entri autostart hanya jika menunjuk ke
  folder instalasi. Dengan **Hapus juga tata letak tersimpan dan file log** ia juga menghapus
  `%APPDATA%\DisplayWarden` dan pengaturan. Karena program yang sedang berjalan tidak bisa menghapus dirinya
  sendiri, `cmd.exe` tersembunyi menghapus `uninstall.exe` dan folder kosongnya dua detik kemudian.
- Setup tidak membuat koneksi jaringan dan tidak mengunduh apa pun.

## Cara program melindungi dirinya

- **Tanpa penanaman DLL:** DLL Windows hanya dimuat dari `System32`, tidak pernah dari folder tempat exe
  diunduh. Program-program ini hanya mengimpor DLL yang selalu diambil Windows dari `System32` ("known
  DLL") dan common controls, yang diambil manifest dari penyimpanan side-by-side Windows; setiap DLL lain
  dimuat belakangan dan hanya dari `System32`. GitHub memeriksa daftar impor kedua program pada setiap push.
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
- **Instalasi yang diuji:** pada setiap push GitHub memasang setup secara senyap di mesin Windows sungguhan,
  memeriksa setiap file, nilai registry, dan pintasan, mencopotnya, lalu memeriksa bahwa tidak ada yang tersisa.
- **Build yang diperkeras:** kedua program dibangun dengan ASLR (juga high entropy), DEP, perlindungan stack, dan
  `_FORTIFY_SOURCE`, peringatan dihitung sebagai error, dan GitHub Actions dipatok ke commit penuh.

## Program ini tidak ditandatangani kode

Penandatanganan kode memakan biaya setiap tahun, jadi baik setup maupun exe tidak ditandatangani dan Windows
SmartScreen mungkin memperingatkan Anda. Setiap rilis mencantumkan checksum SHA256 dari setup dan exe portabel,
yang dibangun oleh GitHub Actions dari kode di repositori ini. Untuk memeriksa unduhan Anda, di PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

Hasilnya harus sama dengan baris untuk `DisplayWarden-<version>-setup.exe` di rilis (untuk exe saja:
`DisplayWarden-<version>-portable.exe`).

## Apa isi log

Waktu, nama layar Anda (seperti yang dilaporkan layar itu sendiri), path perangkat kartu grafis Anda, dan
tata letak dalam bentuk angka. Tanpa nama pengguna, tanpa path folder, tanpa apa pun tentang file atau jendela Anda.
