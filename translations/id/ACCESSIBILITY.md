<!-- translation: ACCESSIBILITY.md 612d6b4b7deaa52f -->
# Aksesibilitas

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · **Bahasa Indonesia** · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../ACCESSIBILITY.md) adalah acuan yang berlaku.

Display Warden sebaiknya bisa dipakai oleh semua orang, juga hanya dengan papan ketik, dengan pembaca layar,
pada skala tinggi, atau dalam bahasa kanan-ke-kiri. Halaman ini menjelaskan apa yang didukungnya saat ini,
di mana batasannya, cara melaporkan hambatan, dan apa yang terjadi sesudahnya.

## Komitmen kami

- Semua yang dilakukan Display Warden bisa dilakukan hanya dengan papan ketik, dan Anda selalu melihat posisi
  Anda.
- Setiap tombol, sakelar, dan teks punya nama yang bisa dibaca pembaca layar, dan setiap status dikatakan
  dengan kata-kata, tidak pernah hanya dengan warna.
- Hambatan adalah bug. Hambatan yang menghalangi Anda memakai Display Warden diperbaiki sebelum fitur baru.
- Siapa pun yang melaporkan hambatan tidak perlu menjelaskan diagnosis atau hal pribadi apa pun.

Sebagai pedoman kami memakai WCAG 2.2 Level AA sejauh berlaku untuk program desktop. Itu tujuan kami, bukan
klaim kesesuaian yang sudah diperiksa.

## Lingkungan yang didukung

- **Windows 10 dan Windows 11**, 64-bit. Display Warden dikembangkan dan diuji di Windows 11.
- **Skala** dari 100 % hingga 300 % dan lebih, per monitor.
- **Pembaca layar:** Narator dan NVDA seharusnya berfungsi, karena semua kontrol adalah kontrol standar
  Windows di bawah gambarnya. Belum diuji secara rutin; JAWS tidak diuji. Laporan sangat membantu.
- **Bahasa:** semua 16 bahasa program; Arab dan Urdu kanan-ke-kiri.

## Yang sudah didukung

- **Jendela dan setup bisa dipakai dengan papan ketik:** **Tab** dan **Shift + Tab** menelusuri setiap
  tombol, sakelar, dan tautan dalam urutan tetap, **Spasi** atau **Enter** menekan atau mengalihkan,
  **Alt** plus huruf bergaris bawah bekerja seperti di dialog Windows mana pun, dan **Esc** menutup. Bingkai
  kuningan menunjukkan posisi Anda begitu Anda memakai papan ketik.
- **Pembaca layar:** tombol, sakelar, dan teks di jendela dan setup adalah kontrol Windows sungguhan di
  bawah gambarnya, sehingga Narator atau NVDA membacakan namanya, apakah sebuah sakelar hidup atau mati,
  dan teks statusnya.
- **Menu dan pemberitahuan bawaan Windows:** menu di area pemberitahuan dan pesannya adalah
  kontrol standar Windows, sehingga pembaca layar membacakannya, dan semuanya mengikuti ukuran teks Windows
  serta tema kontras. (Menu ikon tetap terang di mode gelap, seperti banyak menu Windows klasik.)
- **Menjangkau ikon:** tekan **Win + B**, pilih ikon dengan tombol panah (buka ikon yang tersembunyi dengan
  **Enter** jika perlu), lalu **Enter** membuka jendela, **Shift + F10** atau tombol menu membuka menu.
  Setiap pilihan menu punya huruf bergaris bawah.
- **Teks, bukan hanya warna:** status di jendela selalu punya judul berupa kata-kata ("Menunggu layar"),
  warna lencananya hanya mengulanginya. Menu menyebutkan dengan kata-kata apa yang tersimpan ("Tersimpan:
  Monitor = TV (dicerminkan)"), dan tanda centang juga dibacakan sebagai "dicentang".
- **Tajam di setiap ukuran:** jendela dan setup mengikuti skala setiap monitor (100 % hingga 300 % dan
  lebih) dan tetap tajam saat dipindahkan ke monitor dengan skala lain.
- **Kanan-ke-kiri:** dalam bahasa Arab dan Urdu, jendela dan setup dicerminkan, seperti yang dilakukan Windows.
- **Tanpa gerakan jika Anda tidak mau:** dengan **Efek animasi** dimatikan di pengaturan Windows
  (Aksesibilitas → Efek visual), jendela muncul tanpa memudar.
- **Tanpa tekanan waktu:** tidak ada yang butuh reaksi cepat. Pesan menghilang sendiri, tetapi apa yang
  dilakukan Display Warden juga ditulis ke file log.
- **Lebih sedikit kejutan:** dengan **Tampilkan pemberitahuan** dimatikan, Display Warden bekerja diam-diam dan hanya
  bersuara jika ada yang salah.
- **Baris perintah:** `--save` dan `--restore` bisa dipasang pada pintasan, tombol pintas, atau tombol makro,
  sehingga ikon di area pemberitahuan tidak diperlukan sama sekali.
- **Bahasa:** program mengikuti bahasa tampilan Windows; menu bahasa di jendela atau `--lang` memilih
  bahasa lain.
- **Memasang tanpa jendela:** `DisplayWarden-<version>-setup.exe --quiet` memasang dengan pengaturan bawaan,
  `uninstall.exe --uninstall --quiet` menghapusnya (lihat README).

## Batasan yang diketahui

- Jendela dan setup punya warna gelapnya sendiri: keduanya **tidak** beralih ke tema kontras Windows, dan
  teksnya membesar mengikuti skala monitor tetapi tidak mengikuti pengaturan **Ukuran teks** Windows yang
  terpisah. Menu di area pemberitahuan dan pesannya mengikuti keduanya, dan semua yang bisa dilakukan jendela
  juga bisa dilakukan di sana, kecuali memilih bahasa (untuk itu ada `--lang`).
- Ikon di area pemberitahuan itu sendiri kecil dan hanya menampilkan gambar; arahkan kursor ke atasnya untuk melihat nama dan statusnya.
- Memulihkan tata letak membuat layar menjadi hitam sesaat, seperti setiap perubahan di pengaturan
  tampilan. Ini tidak bisa dihindari; matikan **Pulihkan otomatis** jika mengganggu Anda dan gunakan
  **Pulihkan tata letak sekarang** saat waktunya cocok.

## Melaporkan hambatan

Jika ada yang sulit atau tidak mungkin Anda gunakan, silakan buka issue dengan formulir
**[Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)**
(laporan hambatan). Anda boleh menulis dalam bahasa Anda sendiri. Jika bisa, ceritakan:

- apa yang ingin Anda lakukan, apa yang Anda coba, dan apa yang terjadi,
- bagian mana: ikon di area pemberitahuan dan menunya, jendela, setup, atau uninstaller,
- versi Windows Anda, skala Anda, dan teknologi bantu Anda beserta versinya,
- seberapa serius bagi Anda:
  - **Kritis:** Anda tidak bisa memakai Display Warden untuk tugas utamanya (menyimpan atau memulihkan tata
    letak, memasang atau menghapusnya).
  - **Serius:** berfungsi, tetapi hanya dengan usaha besar atau solusi sementara.
  - **Sedang:** mengganggu atau berfungsi berbeda di tempat yang berbeda.
  - **Ringan:** pengaruhnya kecil.

## Apa yang terjadi kemudian

- Anda mendapat jawaban dalam beberapa hari. Display Warden adalah proyek hobi, jadi tidak bisa dalam
  hitungan jam.
- Hambatan kritis dan serius diperbaiki sebelum fitur baru, biasanya di versi berikutnya. Jika itu tidak
  mungkin, Anda mendapat alasannya dan solusi sementara (sering lewat menu di area pemberitahuan atau baris
  perintah).
- Anda mungkin diminta mencoba perbaikannya sebelum issue ditutup.
- Anda diberi ucapan terima kasih, bukan diinterogasi: laporan tentang hambatan adalah keahlian, bukan
  keluhan.

## Untuk kontributor

Sebelum perubahan pada jendela atau setup digabungkan:

- satu putaran hanya dengan papan ketik: setiap kontrol bisa dijangkau dengan **Tab** dalam urutan yang masuk
  akal, bingkai fokus terlihat, **Esc** menutup;
- setiap kontrol punya teks yang menyebutkan fungsinya, dalam semua bahasa di
  [`src/strings.c`](../../src/strings.c);
- tidak ada status yang ditunjukkan hanya dengan warna;
- gambarnya tampak benar pada 100 % dan 200 % (`build/preview.exe build\preview 2`), dan jendela sungguhan
  tampak seperti gambarnya (`build/preview.exe --live`, juga dijalankan GitHub pada setiap push).
