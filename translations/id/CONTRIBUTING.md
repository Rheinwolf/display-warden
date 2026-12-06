<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Berkontribusi

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · **Bahasa Indonesia** · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../CONTRIBUTING.md) adalah acuan yang berlaku.

Terima kasih sudah mau membantu! Display Warden adalah proyek hobi kecil, jadi setiap laporan bug,
perbaikan terjemahan, dan ide sangat diterima.

Mohon patuhi [Kode Etik](CODE_OF_CONDUCT.md) di issue, diskusi, dan pull request.

## Melaporkan bug

Buka [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) dengan formulir
**Bug report** dan sertakan:

- versi Display Warden (di sebelah judul di jendela, atau arahkan kursor ke ikon di area pemberitahuan),
- apakah Anda memasangnya dengan setup atau memakai `DisplayWarden-<version>-portable.exe` secara terpisah,
- versi Windows dan kartu grafis Anda,
- layar Anda dan cara menyambungkannya (misalnya "monitor 4K lewat DisplayPort, TV lewat receiver AV dengan HDMI"),
- apa yang Anda lakukan, apa yang terjadi, dan apa yang Anda harapkan; tangkapan layar membantu bila ada yang tampak salah,
- baris-baris dari file log (**Buka file log** di jendela, atau klik kanan ikon → **Buka file log**).

Sesuatu yang sulit atau tidak mungkin digunakan, misalnya dengan papan ketik atau pembaca layar, masuk ke
formulir **Accessibility barrier** (laporan hambatan); lihat [ACCESSIBILITY.md](ACCESSIBILITY.md). Semua
formulir boleh diisi dalam bahasa Anda sendiri.

> [!NOTE]
> Log berisi nama layar Anda dan path perangkat kartu grafis Anda, tidak ada yang bersifat
> pribadi. Meski begitu, lihat dulu sebelum Anda mengirimkannya.

Masalah keamanan lewat jalur privat di [SECURITY.md](SECURITY.md), bukan lewat issue publik.

## Terjemahan

Program ini memakai bahasa Windows, dengan bahasa Inggris sebagai cadangan. Semua teksnya ada di
[`src/strings.c`](../../src/strings.c), satu blok per bahasa, dengan bahasa Inggris di awal sebagai acuan:

- Pertahankan setiap teks. Teks yang hilang kembali ke bahasa Inggris, dan pemeriksaan di bawah akan gagal.
- Pertahankan placeholder (`%s`) persis seperti aslinya, dengan urutan yang sama.
- Pertahankan `&` yang menandai huruf menu, dan pilih huruf yang unik di dalam menu.
- Tulis huruf di luar ASCII sebagai escape `\x` (`\x00e4` untuk ä), agar file tetap ASCII polos. Huruf
  atau angka tepat setelah sebuah escape harus memulai potongan string baru: `L"\x00e4" L"hle"`.
- Pakai kata-kata yang dipakai Windows sendiri di pengaturan tampilannya dalam bahasa Anda.

### Dokumentasi

README, file ini, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md), dan halaman wiki di [`wiki/`](../../wiki) diterjemahkan. Terjemahannya
dibuat dengan bantuan AI, dan bahasa Inggris tetap menjadi versi utama. Terjemahan dokumen ada di
[`translations/`](..), satu folder per bahasa, dengan nama file yang sama seperti dalam bahasa Inggris.
Halaman wiki suatu bahasa ada di `wiki/<code>/` dan berakhiran kode bahasanya, misalnya `FAQ-de.md`.

- Perbaiki terjemahan dengan pull request yang hanya mengubah file itu.
- Biarkan baris pertama (`<!-- translation: ... -->`), bilah bahasa, dan tautannya seperti adanya.
- Baris pertama berisi checksum dari teks Inggris yang menjadi dasar terjemahan. Saat teks Inggris
  berubah, pemeriksaan di bawah gagal sampai setiap terjemahan menyusul, sehingga terjemahan tidak bisa
  tertinggal. Jika Anda mengubah dokumen berbahasa Inggris, sebutkan di pull request Anda; Anda tidak
  perlu menerjemahkannya sendiri.
- Issue, diskusi, dan pull request boleh ditulis dalam bahasa Anda sendiri.

## Kode

Seluruh programnya adalah C polos dengan API Windows, tanpa framework dan tanpa pustaka lain. Jendelanya
digambar dengan GDI+, yang merupakan bagian dari Windows:

| File | Isinya |
|---|---|
| [`src/topology.c`](../../src/topology.c) | Tata letak sebagai data: membandingkan, mendeskripsikan, memeriksa layar mana yang ada, menyimpan ke file dan membacanya kembali, serta layar sebagai peta kecil untuk jendela. Tanpa panggilan Windows, sehingga bisa diuji di mana saja. |
| [`src/display.c`](../../src/display.c) | Berbicara dengan Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | Ikon di area pemberitahuan, menu, peristiwa (`WM_DISPLAYCHANGE`, monitor tersambung dan terlepas, bangun dari tidur, buka kunci), log, pengaturan. |
| [`src/window.c`](../../src/window.c) | Jendela Display Warden: menampilkan apa yang diberikan `main.c` dan memberi tahu `main.c` apa yang diklik. |
| [`src/setup.c`](../../src/setup.c) | Setup dan uninstaller (`DisplayWarden-setup.exe`, yang membawa `DisplayWarden.exe` di dalamnya, lihat [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | Tampilan yang dipakai bersama kedua jendela: warna, font, tombol dan sakelar gambar di atas kontrol Windows sungguhan, skala, kanan-ke-kiri. |
| [`src/strings.c`](../../src/strings.c) | Semua teks program dan setup, per bahasa. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Tes untuk `topology.c` dengan tata letak karangan. |
| [`tests/preview.c`](../../tests/preview.c) | Menggambar kedua jendela dalam semua statusnya sebagai gambar (`build/preview.exe <folder> [skala]`), tanpa memasang apa pun. |

Aturan yang penting:

- **Logika murni masuk ke `topology.c`**, agar bisa diuji tanpa layar sungguhan.
- **Tanpa akses jaringan, tanpa program baru, tanpa hak administrator.** Selain itu butuh alasan yang
  sangat kuat dan pembaruan bagian Privasi di README serta SECURITY.md.
- **Jangan pernah mengirim ke Windows tata letak yang tidak cocok dengan perangkat kerasnya.** Jika ragu,
  jangan lakukan apa pun dan tulis alasannya ke log.
- Komentar kode, baris log, pesan commit, dan dokumentasi ditulis dalam **bahasa Inggris**. File sumber adalah ASCII polos.

### Membangun

Dengan [MinGW-w64](https://www.mingw-w64.org/), di Linux (`sudo apt install gcc-mingw-w64-x86-64`) atau di
Windows dalam shell [MSYS2](https://www.msys2.org/) MinGW64 (`pacman -S mingw-w64-x86_64-gcc`) atau dengan
[WinLibs](https://winlibs.com/) (folder `bin`-nya di `PATH`, misalnya di Git Bash):

```sh
sh build.sh
```

Ini membangun `build/DisplayWarden.exe`, lalu `build/DisplayWarden-setup.exe` dengan program itu di dalamnya,
`build/test_topology.exe` dan `build/preview.exe`. Peringatan dihitung sebagai error. Rilis dibangun dengan
cara yang sama oleh GitHub Actions.

### Menguji

Semua pemeriksaan, di folder repositori:

```sh
python3 .github/check.py      # repositori, versi, teks, terjemahan
sh tests/run.sh               # tes logika dengan AddressSanitizer (Linux atau macOS)
build/test_topology.exe       # tes yang sama di Windows, setelah build.sh
build/preview.exe pictures    # kedua jendela dalam semua status sebagai file PNG, untuk melihat perubahan desain
build/preview.exe --live      # jendela sungguhan, digambar oleh Windows, harus tampak seperti gambar-gambar itu
```

`check.py` berakhir dengan "All good" atau menyebutkan apa yang gagal. `python3 .github/check.py --fix-bars`
menulis ulang bilah bahasa saat ada bahasa yang ditambahkan. GitHub menjalankan semuanya pada setiap push
dan pull request (lihat [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), tes Windows
di mesin Windows sungguhan. Di sana GitHub juga memasang setup secara senyap, memeriksa setiap file, nilai
registry, dan pintasan, mencopotnya lagi, membandingkan jendela sungguhan dengan gambar-gambarnya, dan menyimpan semua gambar selama
seminggu (artefak `pictures`).

Yang tidak bisa dilakukan tes otomatis adalah menyalakan dan mematikan layar sungguhan. Karena itu, untuk
perubahan di `display.c` atau `main.c`, sebutkan di pull request layar apa saja yang Anda pakai untuk mencobanya. Untuk perubahan pada jendela atau setup, lakukan
pemeriksaan di [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Versi

Setiap commit di `main` adalah versi baru, dan setiap versi mendapatkan semua ini secara otomatis dari
GitHub Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** pemeriksaan dijalankan, program dibangun, tag `vX.Y.Z` dan rilis dibuat dengan bagian versi
  itu dari `CHANGELOG.md` sebagai catatan, lengkap dengan
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe`, dan checksum SHA256 keduanya.
  Bagian changelog yang hilang membuat rilis gagal.
- **Package:** versi X.Y.Z dari paket npm `@rheinwolf/display-warden` di GitHub Packages, dengan
  sumber dari tag itu serta exe dan setup dari rilisnya. Versi yang belum ada di sana ditambahkan, tidak ada yang
  pernah dihapus.
- **Deployment:** proses rilis adalah deployment ke lingkungan `release`, ditautkan ke halaman
  rilis, sehingga daftar *Deployments* repositori menampilkan setiap versi.
- **Entri proyek:** pull request masuk ke proyek GitHub *Display Warden* lewat alur bawaan proyek
  *Auto-add to project*.

Dependabot menjaga GitHub Actions tetap mutakhir.

Setiap rilis mengubah versi di semua tempat ini, dan `check.py` memastikan semuanya cocok:

- `src/version.h` (empat baris)
- baris `**Version x.y.z**` di `README.md` dan di `translations/*/README.md`
- versi yang didukung di tabel `SECURITY.md` dan terjemahannya
- entri baru di bagian atas `CHANGELOG.md`

Karena setiap pull request yang digabungkan adalah sebuah rilis, pemeriksaan pull request gagal selama
versinya tidak lebih tinggi dari versi di `main`. Jika Anda tidak yakin nomor mana yang dipakai, biarkan:
maintainer yang menetapkannya sebelum penggabungan.

## Pull request

Buatlah kecil dan fokus pada satu hal, jelaskan apa yang berubah dan mengapa, dan isi daftar periksa di
templat.

Setiap perubahan, termasuk perubahan maintainer, masuk ke `main` lewat pull request sebagai tepat satu commit, dan
setiap pull request yang digabungkan menjadi rilis dengan nomor versinya sendiri.

Dengan berkontribusi, Anda setuju bahwa hasil kerja Anda diterbitkan di bawah [lisensi MIT](../../LICENSE)
proyek ini, dan Anda mematuhi [Kode Etik](CODE_OF_CONDUCT.md).
