<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · **Bahasa Indonesia** · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](FAQ) adalah acuan yang berlaku.

## Mengapa Display Warden tidak bisa mencegah Windows menata ulang sejak awal?

Karena layar sendiri yang memberi tahu Windows bahwa ia sudah tidak ada. Layar yang dimatikan menghentikan sinyal
*hot-plug*-nya (pada HDMI itu satu pin saja, pin 19), dan bagi Windows itu terlihat persis seperti kabel yang
dicabut. Tidak ada pengaturan Windows atau kunci registry untuk mengabaikannya. Yang membantu adalah menjaga
sinyal tetap hidup: matikan *Deep Sleep* atau yang serupa di menu bawaan layar, atau pakai emulator EDID. Lihat
bagian "Tanpa perangkat lunak apa pun" di README.

## Salah satu layar saya bisa dimatikan tanpa masalah, yang lain tidak. Mengapa?

Layar berbeda-beda dalam seberapa "mati" sebenarnya. Sebagian menjaga elektroniknya tetap hidup dan tetap
terlihat oleh Windows, sebagian lagi menghilang sepenuhnya. Monitor di balik receiver AV bahkan bisa tetap
terlihat saat monitor itu mati, karena receiver yang menjawab untuknya.

## Apakah tata letak saya diubah saat sebuah layar mati?

Tidak. Selama ada layar dari tata letak yang tersimpan yang hilang, Display Warden menunggu dan tidak mengubah apa pun.
Susunan bawaan Windows tetap sampai layar itu kembali.

## Saya sengaja mengubah tata letak dan Display Warden mengembalikannya.

Memang itulah gunanya: program ini tidak bisa tahu apakah Anda atau Windows yang mengubahnya. Namun, program
ini memberi tahu Anda lewat pemberitahuan. Klik pemberitahuan itu, lalu **Pertahankan perubahan saya** memasang
lagi perubahan Anda dan menyimpannya. Untuk beberapa perubahan berturut-turut, pilih **Jeda**, atur semuanya,
lalu **Simpan tata letak baru**. Anda juga bisa menyimpan tata letak yang baru lewat menu (klik kanan →
**Simpan tata letak saat ini**), atau matikan **Pulihkan otomatis** untuk sementara.
Tawaran yang sama muncul saat Display Warden mulai dan menemukan tata letak yang Anda ubah ketika ia tidak
berjalan.

## Bisakah saya punya beberapa tata letak, misalnya satu untuk bermain di TV?

Belum; itu ide bagus untuk versi mendatang. Sementara itu: `DisplayWarden.exe --save` dan
`--restore` pada pintasan, atau alat kedua seperti DisplayMagician untuk profil per game.

## Apakah butuh hak administrator atau internet?

Tidak dan tidak.

## Apakah bisa dipakai dengan grafis AMD dan Intel, bukan hanya NVIDIA?

Program ini hanya memakai fungsi tampilan bawaan Windows, yang bekerja sama untuk setiap kartu grafis. Sejauh ini
program ini baru banyak dicoba dengan NVIDIA.

## Apakah memperlambat PC atau game saya?

Tidak. Program ini tidur sampai Windows melaporkan perubahan tampilan, dan melihat tata letak sekali setiap
15 detik sebagai jaring pengaman, yang memakan sepersekian milidetik.
