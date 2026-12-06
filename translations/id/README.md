<!-- translation: README.md b92deb6755f372ac -->
<img src="../../res/app.ico" width="64" alt="Ikon Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · **Bahasa Indonesia** · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../README.md) adalah acuan yang berlaku.

**Version 0.0.3** · Lisensi MIT · [Changelog](../../CHANGELOG.md) · [Keamanan](SECURITY.md) · [Berkontribusi](CONTRIBUTING.md) · [Aksesibilitas](ACCESSIBILITY.md) · [Wiki](../../wiki/id/Home-id.md)

Program kecil di area pemberitahuan Windows yang mengingat tata letak layar Anda, termasuk pencerminan,
dan mengembalikannya saat monitor atau TV yang tadi dimatikan menyala lagi.

> [!NOTE]
> **Versi awal.** Logikanya sudah diuji secara otomatis, tetapi sejauh ini baru dicoba pada beberapa
> perangkat sungguhan. Jika ada yang tidak berfungsi di perangkat Anda, silakan [buka issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> beserta baris-baris dari file log.

## Masalahnya

Anda punya monitor yang dicerminkan ke TV, dan mungkin monitor kedua di sebelahnya. Anda mematikan
monitor untuk bermain di TV, atau mematikan TV untuk bekerja di meja. Begitu sebuah layar mati, layar itu
menghentikan sinyal *hot-plug*-nya, Windows mengira layar itu dicabut dan menata ulang desktop: pencerminan
mati, layar utama berganti, jendela berpindah. Saat layar dinyalakan lagi, tata letaknya tetap berantakan.

Tidak ada program yang bisa mencegah Windows bereaksi, karena layarnya sendiri yang bilang "Saya sudah
tidak ada". Display Warden merapikannya sesudahnya: begitu semua layar dari tata letak yang tersimpan sudah
kembali, program ini memasang lagi tata letak yang tersimpan itu. Kalau Anda ingin Windows tidak menyadarinya
sama sekali, lihat [Tanpa perangkat lunak apa pun](#tanpa-perangkat-lunak-apa-pun).

## Cara memakainya

1. Unduh `DisplayWarden.exe` dari [rilis terbaru](https://github.com/Rheinwolf/display-warden/releases/latest)
   dan taruh di folder yang tidak akan berpindah, misalnya `C:\Tools`. Tanpa instalasi, tanpa .NET,
   tanpa hak administrator.
2. Jalankan. Windows SmartScreen mungkin memperingatkan Anda karena exe ini tidak ditandatangani kode:
   pilih **Info selengkapnya → Tetap jalankan**. Rilis mencantumkan checksum SHA256 dari exe, sehingga Anda
   bisa memeriksa bahwa unduhan Anda memang yang dibuat dari repositori ini (lihat [SECURITY.md](SECURITY.md)).
3. Sebuah ikon dengan dua layar muncul di area pemberitahuan di kanan bawah (mungkin di balik **^**).
4. Nyalakan semua layar dan atur sesuai keinginan Anda di pengaturan tampilan Windows.
5. Klik kanan ikon → **Simpan tata letak saat ini**.
6. Klik kanan → **Mulai bersama Windows**, jika Anda mau.

Mulai saat itu:

- Sebuah layar mati: Display Warden menunggu dan tidak mengubah apa pun selama ada layar dari tata letak yang tersimpan yang hilang.
- Layar menyala lagi: sekitar 3 detik kemudian tata letak yang tersimpan dipasang lagi. Berkedip sebentar itu normal.
- Ada hal lain yang berbeda saat semua layar ada (misalnya sebuah game mengubah tata letak): itu juga dikembalikan.

## Menu

| Pilihan | Fungsinya |
|---|---|
| **Simpan tata letak saat ini** | Mengingat tata letak seperti sekarang dan menggantikan yang lama. |
| **Pulihkan tata letak sekarang** | Langsung memasang tata letak yang tersimpan. Klik dua kali pada ikon melakukan hal yang sama. |
| **Pulihkan otomatis** | Mati = dijeda. Berguna jika Anda ingin tata letak lain untuk sementara. |
| **Tampilkan pemberitahuan** | Pesan kecil "Tata letak layar dipulihkan" aktif atau mati. Kesalahan selalu ditampilkan. |
| **Mulai bersama Windows** | Menjalankan Display Warden saat Anda masuk (hanya untuk pengguna Anda). |
| **Buka file log** | Apa yang dilihat dan dilakukan Display Warden, lengkap dengan waktu. Mohon sertakan pada laporan bug. |
| **Buka folder data** | `%APPDATA%\DisplayWarden`, berisi tata letak yang tersimpan dan log. |

Selama pemulihan otomatis aktif dan semua layar ada, **setiap** perubahan pada tata letak dibatalkan,
termasuk perubahan Anda sendiri. Untuk mempertahankan perubahan: lakukan perubahannya, lalu
**Simpan tata letak saat ini** lagi.

## Apa yang disimpan dan dipulihkan

Layar mana yang menyala, layar mana yang mencerminkan layar mana, posisi tiap layar, resolusi, kecepatan
refresh, rotasi, dan layar utama. Program ini **tidak** menyentuh HDR, pengaturan warna, penskalaan (DPI),
atau posisi jendela Anda.

Layar dikenali dari kartu grafis dan port tempat layar itu dicolokkan, bukan dari namanya. Layar yang
dipindah ke port lain dianggap layar yang berbeda: simpan tata letak lagi setelah mengubah sambungan kabel.

## Baris perintah

| Perintah | Fungsinya |
|---|---|
| `DisplayWarden.exe --save` | Menyimpan tata letak saat ini lalu keluar. |
| `DisplayWarden.exe --restore` | Memasang tata letak yang tersimpan satu kali lalu keluar (kode keluar 0 = selesai). |
| `DisplayWarden.exe --lang de` | Memulai dalam bahasa lain selain bahasa Windows. |

## Tanpa perangkat lunak apa pun

Windows tidak bisa disuruh mengabaikan layar yang mati, tetapi layar itu sendiri atau adaptor kecil bisa
menjaga sinyal hot-plug tetap hidup:

- **Menu bawaan layar:** banyak monitor punya opsi seperti *Deep Sleep*, *Auto standby* atau
  *DP/HDMI power saving*. **Mematikannya** sering membuat layar tetap terlihat oleh Windows saat layar itu mati.
- **Emulator EDID** (disebut juga *HDMI dummy* atau *hot-plug blocker*): adaptor kecil di antara PC dan
  layar yang selalu memberi tahu PC "ada layar di sini". Dengan begitu Windows tidak pernah menata ulang apa pun.

Display Warden dan kedua cara ini bisa dipakai bersama dengan baik.

## Alat serupa

| Alat | Memulihkan sendiri | Pencerminan |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | ya | tidak |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | tidak, lewat pintasan | ya |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | tidak, lewat klik | tidak disebutkan |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | tidak, lewat perintah | tidak |
| [DisplayFusion](https://www.displayfusion.com/) (berbayar) | dengan pemicu | ya |

Display Warden dibuat karena tidak satu pun dari alat itu bisa melakukan keduanya untuk pengaturan yang
menjadi alasan program ini ditulis.

## Privasi

Display Warden tidak mengirim apa pun ke mana pun dan tidak membuat koneksi jaringan. Program ini membaca tata
letak layar dari Windows dan menulis dua file ke `%APPDATA%\DisplayWarden`: tata letak yang tersimpan dan sebuah
log. Pengaturannya ada di registry pada `HKEY_CURRENT_USER\Software\DisplayWarden`, entri autostart pada
`...\CurrentVersion\Run`.

## Menghapusnya

Klik kanan → matikan **Mulai bersama Windows** → **Keluar**. Lalu hapus exe dan folder
`%APPDATA%\DisplayWarden`. Satu-satunya yang tersisa adalah kunci pengaturan yang disebut di atas, yang bisa
Anda hapus dengan Registry Editor.

## Statistik proyek

Seberapa besar Display Warden sekarang, ada di [README bahasa Inggris](../../README.md#project-statistics)
(angkanya diperbarui otomatis di sana).

## Membangunnya sendiri

Lihat [CONTRIBUTING.md](CONTRIBUTING.md#membangun). Singkatnya: `sh build.sh` dengan MinGW-w64.
