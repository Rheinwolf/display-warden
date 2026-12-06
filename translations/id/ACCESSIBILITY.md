<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Aksesibilitas

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · **Bahasa Indonesia** · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Terjemahan ini dibuat dengan bantuan AI. [Versi asli bahasa Inggris](../../ACCESSIBILITY.md) adalah acuan yang berlaku.

Display Warden sebaiknya bisa dipakai oleh sebanyak mungkin orang. Halaman ini menjelaskan apa yang
didukungnya saat ini, apa saja batasannya yang sudah diketahui, dan cara melaporkan hambatan.

## Yang sudah didukung

- **Menu dan pemberitahuan bawaan Windows:** menu di area pemberitahuan dan pesannya adalah
  kontrol standar Windows, sehingga pembaca layar seperti Narator atau NVDA membacakannya, dan semuanya mengikuti
  ukuran teks Windows serta tema kontras. (Menu tetap terang di mode gelap, seperti banyak menu Windows
  klasik.)
- **Papan ketik:** setiap pilihan menu punya huruf bergaris bawah. Untuk menjangkau ikon tanpa mouse, tekan
  **Win + B**, pilih ikon dengan tombol panah (buka ikon yang tersembunyi dengan **Enter** jika perlu) dan
  tekan **Enter**, **Shift + F10** atau tombol menu.
- **Teks, bukan hanya simbol:** menu menyebutkan dengan kata-kata apa yang tersimpan ("Tersimpan: Monitor = TV
  (dicerminkan)"), dan tanda centang di samping pilihan juga dibacakan sebagai "dicentang".
- **Tanpa tekanan waktu:** tidak ada yang butuh reaksi cepat. Pesan menghilang sendiri, tetapi apa yang
  dilakukan Display Warden juga ditulis ke file log.
- **Lebih sedikit kejutan:** dengan **Tampilkan pemberitahuan** dimatikan, Display Warden bekerja diam-diam dan hanya
  bersuara jika ada yang salah.
- **Baris perintah:** `--save` dan `--restore` bisa dipasang pada pintasan, tombol pintas, atau tombol makro,
  sehingga ikon di area pemberitahuan tidak diperlukan sama sekali.
- **Bahasa:** program mengikuti bahasa tampilan Windows; `--lang` memilih bahasa lain.

## Batasan yang diketahui

- Ikon di area pemberitahuan itu sendiri kecil dan hanya menampilkan gambar; arahkan kursor ke atasnya untuk melihat nama dan statusnya.
- Memulihkan tata letak membuat layar menjadi hitam sesaat, seperti setiap perubahan di pengaturan
  tampilan. Ini tidak bisa dihindari; matikan **Pulihkan otomatis** jika mengganggu Anda dan gunakan
  **Pulihkan tata letak sekarang** saat waktunya cocok.

## Melaporkan hambatan

Jika ada yang sulit atau tidak mungkin Anda gunakan, silakan buka
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) dan jelaskan apa yang Anda coba serta
teknologi bantu apa yang Anda pakai. Laporan aksesibilitas ditangani seperti bug.
