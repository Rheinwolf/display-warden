<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# Aksesibilitas

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · **Bahasa Indonesia** · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../ACCESSIBILITY.md) adalah acuan yang berlaku.

Display Warden sebaiknya bisa dipakai oleh sebanyak mungkin orang. Halaman ini menjelaskan apa yang
didukungnya saat ini, apa saja batasannya yang sudah diketahui, dan cara melaporkan hambatan.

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
- **Memasang tanpa jendela:** `DisplayWarden-setup.exe --quiet` memasang dengan pengaturan bawaan,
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

Jika ada yang sulit atau tidak mungkin Anda gunakan, silakan buka
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) dan jelaskan apa yang Anda coba serta
teknologi bantu apa yang Anda pakai. Laporan aksesibilitas ditangani seperti bug.
