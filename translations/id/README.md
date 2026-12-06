<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Ikon Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · **Bahasa Indonesia** · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../README.md) adalah acuan yang berlaku.

**Version 0.2.2** · Lisensi MIT · [Changelog](../../CHANGELOG.md) · [Keamanan](SECURITY.md) · [Berkontribusi](CONTRIBUTING.md) · [Aksesibilitas](ACCESSIBILITY.md) · [Wiki](../../wiki/id/Home-id.md)

Program kecil di area pemberitahuan Windows yang mengingat tata letak layar Anda, termasuk pencerminan,
dan mengembalikannya saat monitor atau TV yang tadi dimatikan menyala lagi.

<img src="../../docs/window.png" width="480" alt="Jendela Display Warden: tata letak yang tersimpan sebagai peta kecil layar, statusnya, tiga sakelar, dan tombol Simpan ulang serta Pulihkan sekarang">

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

1. Unduh `DisplayWarden-<version>-setup.exe` dari [rilis terbaru](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen mungkin memperingatkan Anda karena program ini tidak ditandatangani kode:
   pilih **Info selengkapnya → Tetap jalankan**. Rilis mencantumkan checksum SHA256, sehingga Anda
   bisa memeriksa bahwa unduhan Anda memang yang dibuat dari repositori ini (lihat [SECURITY.md](SECURITY.md)).
2. Setup menunjukkan di mana program akan dipasang (hanya untuk akun Windows Anda: tanpa hak administrator,
   tanpa .NET, tanpa internet) dan tiga sakelar: **Mulai bersama Windows**, **Entri menu Start** dan
   **Pintasan di desktop**. Klik **Instal**, lalu **Jalankan Display Warden**.
3. Jendela Display Warden terbuka, dan sebuah ikon dengan dua layar muncul di area pemberitahuan di kanan
   bawah (mungkin di balik **^**).
4. Nyalakan semua layar dan atur sesuai keinginan Anda di pengaturan tampilan Windows.
5. Klik **Simpan tata letak** di jendela.

<img src="../../docs/setup.png" width="480" alt="Setup: folder instalasi, sakelar Mulai bersama Windows, Entri menu Start dan Pintasan di desktop, serta tombol Instal">

Anda juga bisa melewati setup: `DisplayWarden-<version>-portable.exe` dari rilis yang sama adalah programnya saja. Taruh di
folder yang tidak akan berpindah, misalnya `C:\Tools`, lalu jalankan; **Mulai bersama Windows** kemudian
menjadi sakelar di jendela.

Mulai saat itu:

- Sebuah layar mati: Display Warden menunggu dan tidak mengubah apa pun selama ada layar dari tata letak yang tersimpan yang hilang.
- Layar menyala lagi: sekitar 3 detik kemudian tata letak yang tersimpan dipasang lagi. Berkedip sebentar itu normal.
- Anda sendiri mengubah tata letak saat semua layar menyala (memutar layar, resolusi lain, Win+P): itu juga
  dikembalikan, dan sebuah pemberitahuan memberi tahu Anda. Klik pemberitahuan itu untuk mempertahankan
  perubahan Anda dengan satu klik, atau untuk menjeda Display Warden selagi Anda mengubah lagi.
- Anda mengubah tata letak saat Display Warden tidak berjalan: saat mulai berikutnya, tata letak yang tersimpan
  dipasang lagi, dan notifikasinya juga menawarkan untuk mempertahankan tata letak Anda.
- Sebuah game dalam layar penuh eksklusif mengubah resolusi: Display Warden membiarkannya sampai game selesai.

## Jendela

Klik pada ikon atau pada salah satu pemberitahuannya membuka jendela; menjalankan Display Warden untuk kedua
kalinya melakukan hal yang sama. Jendela itu menampilkan:

- **Tata letak yang tersimpan** sebagai peta kecil layar, dengan kapan disimpan dan **Simpan ulang**.
- **Status:** semuanya sesuai yang tersimpan, menunggu layar, ada yang berbeda, dijeda, atau error. Pesan
  seperti "Tata letak layar dipulihkan" muncul di sini selama jendela terbuka.
- **Tiga sakelar:** pulihkan otomatis, tampilkan pemberitahuan, mulai bersama Windows.
- **Buka file log**, **Pulihkan sekarang**, menu bahasa (diingat untuk lain kali) dan tautan ke halaman ini.
- Setelah perubahan Anda dibatalkan: **Pertahankan perubahan saya** memasangnya lagi dan menyimpannya;
  **Jeda** berhenti mengawasi selagi Anda mengubah lagi, lalu **Simpan tata letak baru** menyimpannya dan
  pengawasan dimulai lagi, atau **Batal** mengembalikan tata letak yang tersimpan.

Menutup jendela (**×**, Esc atau Alt+F4) hanya menyembunyikannya: Display Warden terus mengawasi di area
pemberitahuan. Untuk keluar, klik kanan ikon → **Keluar**.

## Menu

Klik kanan ikon (atau pilih dengan papan ketik lalu tekan Shift+F10 atau tombol menu).

| Pilihan | Fungsinya |
|---|---|
| **Buka Display Warden** | Membuka jendela. Klik pada ikon melakukan hal yang sama. |
| **Simpan tata letak saat ini** | Mengingat tata letak seperti sekarang dan menggantikan yang lama. |
| **Pulihkan tata letak sekarang** | Langsung memasang tata letak yang tersimpan. Klik dua kali pada ikon melakukan hal yang sama. |
| **Pulihkan otomatis** | Mati = dijeda. Berguna jika Anda ingin tata letak lain untuk sementara. |
| **Tampilkan pemberitahuan** | Pesan kecil "Tata letak layar dipulihkan" aktif atau mati. Kesalahan selalu ditampilkan. |
| **Mulai bersama Windows** | Menjalankan Display Warden saat Anda masuk (hanya untuk pengguna Anda). |
| **Buka file log** | Apa yang dilihat dan dilakukan Display Warden, lengkap dengan waktu. Mohon sertakan pada laporan bug. |
| **Buka folder data** | `%APPDATA%\DisplayWarden`, berisi tata letak yang tersimpan dan log. |

Selama pemulihan otomatis aktif dan semua layar ada, **setiap** perubahan pada tata letak dibatalkan,
termasuk perubahan Anda sendiri: Display Warden tidak bisa tahu siapa yang membuatnya. Namun, program ini
memberi tahu Anda lewat pemberitahuan; klik pemberitahuan itu dan pilih **Pertahankan perubahan saya**. Atau
lakukan perubahannya, lalu **Simpan tata letak saat ini** lagi.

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
| `DisplayWarden.exe --lang de` | Memulai dalam bahasa lain selain bahasa Windows (atau yang dipilih di jendela). |
| `DisplayWarden.exe --autostart` | Memulai di area pemberitahuan tanpa membuka jendela. **Mulai bersama Windows** memakai ini. |
| `DisplayWarden-<version>-setup.exe --quiet` | Memasang tanpa jendela (kode keluar 0 = selesai). Tambahkan `--dir <folder>`, `--no-startup`, `--no-menu`, `--desktop` atau `--lang <kode>` sesuai kebutuhan. |
| `uninstall.exe --uninstall --quiet` | Di folder instalasi: menghapus Display Warden tanpa jendela. Tambahkan `--purge` untuk ikut menghapus tata letak yang tersimpan dan log. |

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

Display Warden tidak mengirim apa pun ke mana pun dan tidak membuat koneksi jaringan, begitu pula setup-nya.
Program ini membaca tata letak layar dari Windows dan menulis dua file ke `%APPDATA%\DisplayWarden`: tata
letak yang tersimpan dan sebuah log. Pengaturannya, termasuk bahasa yang dipilih di jendela, ada di registry
pada `HKEY_CURRENT_USER\Software\DisplayWarden`, entri autostart pada `...\CurrentVersion\Run`.

Setup menaruh program dan `uninstall.exe` di `%LOCALAPPDATA%\Programs\Display Warden` (atau folder yang Anda
pilih), pintasan yang Anda pilih di menu Start dan di desktop, serta entri untuk **Pengaturan → Aplikasi**
di `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Semuanya hanya milik akun Windows Anda.

## Menghapusnya

**Dipasang dengan setup:** Pengaturan → Aplikasi → Aplikasi terinstal → Display Warden → **Copot pemasangan**.
Uninstaller menghapus program, pintasannya, dan entri autostart-nya; centang
**Hapus juga tata letak tersimpan dan file log** agar tidak ada yang tertinggal.

**Hanya exe:** klik kanan → matikan **Mulai bersama Windows** → **Keluar**. Lalu hapus exe dan folder
`%APPDATA%\DisplayWarden`. Satu-satunya yang tersisa adalah kunci pengaturan yang disebut di atas, yang bisa
Anda hapus dengan Registry Editor.

## Statistik proyek

Seberapa besar Display Warden sekarang, ada di [README bahasa Inggris](../../README.md#project-statistics)
(angkanya diperbarui otomatis di sana).

## Membangunnya sendiri

Lihat [CONTRIBUTING.md](CONTRIBUTING.md#membangun). Singkatnya: `sh build.sh` dengan MinGW-w64.
