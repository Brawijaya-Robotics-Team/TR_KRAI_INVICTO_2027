[Ringkasan](README.md) · [Bukti teknis](temuan.md)

# Lembar uji kendali TR

Salin lembar ini untuk setiap sesi. Catat hasil yang belum tersedia sebagai **belum diukur**. Simpan rekaman asli sebelum mengganti konfigurasi.

| Identitas | Isian |
|---|---|
| Tanggal, teknisi, ID rekaman | |
| Board ESP32, versi sketch, bukti upload | |
| Board STM32, versi firmware, bukti upload | |
| HSE fisik, SystemCoreClock, BRR | |
| Stepper yang bergerak, sentakan atau kontinu | |
| Polaritas relay, fungsi PC0, jenis katup | |

## 1. Rekaman awal

- [ ] Topang beban, isolasi daya aktuator dan suplai udara, lepaskan tekanan tersimpan dengan aman. Pertahankan hanya daya logika yang dibutuhkan.
- [ ] Periksa kompatibilitas level sinyal serta ground referensi. Hubungkan CH0 ke GPIO17, CH1 ke PA3, CH2 ke PC0 dan CH3 ke PC15. Jika stepper lain yang bergerak, ukur juga PB13 atau PD6.
- [ ] Atur logic analyzer ke 10 MHz bila tersedia. Decode UART 38400 8N1, idle HIGH, tampilan HEX. Serial Monitor ESP32 memakai 115200.
- [ ] Mulai dari idle. Tahan masing-masing tombol sekitar satu detik dan lepaskan sampai idle terlihat. Ulangi L1 dari kondisi awal dan setelah R1.

| Peristiwa | Target TX/RX | Target PC0 | Target STEP1 | Waktu | TX/PA3 aktual | Callback/case aktual | PC0/pulsa aktual |
|---|---|---|---|---|---|---|---|
| Boot lalu idle terhubung | 00 | LOW | 0 | | | | |
| L1 dari awal | 06 | LOW | 0 | | | | |
| Lepas | 00 | LOW | 0 | | | | |
| R1 | 05 | HIGH | 0 | | | | |
| Lepas | 00 | HIGH | 0 | | | | |
| L1 | 06 | LOW | 0 | | | | |
| Lepas | 00 | LOW | 0 | | | | |
| Bawah | 03 | LOW | ≈2,5 kHz | | | | |
| Lepas | 00 | LOW | 0 | | | | |
| Kiri | 04 | LOW | ≈2,5 kHz | | | | |
| Lepas | 00 | LOW | 0 | | | | |
| Atas | 01 | LOW | 0 | | | | |
| Lepas | 00 | LOW | 0 | | | | |
| Kanan | 02 | LOW | 0 | | | | |
| Lepas | 00 | LOW | 0 | | | | |

## 2. Cari penyimpangan pertama

| Hasil pengamatan | Tindakan berikutnya |
|---|---|
| TX salah | Bandingkan nama tombol di Serial Monitor dengan event PS3, prioritas tombol dan sketch terpasang |
| TX benar, PA3 berbeda | Periksa sambungan, ground, level tegangan dan gangguan |
| PA3 benar, callback salah atau diam | Periksa BRR, HSE, IRQ, status HAL dan error UART |
| Callback benar, case berbeda | Cocokkan urutan waktu, byte tertimpa, versi binary dan nilai saat switch membaca |
| Case 6 stabil, PC0 tidak LOW | Periksa mode GPIO, register output, beban dan konektor |
| Case 6 stabil, STEP baru tetap muncul | Identifikasi pin yang berpulsa, sumber lain dan firmware yang benar-benar berjalan |
| STEP diam di MCU tetapi motor bergerak | Ukur masukan driver dengan alat yang sesuai, telusuri wiring dan identitas motor |

Dengan ST-Link dan simbol yang cocok, perhatikan uartRxByte, receiveESP[0], huart2.ErrorCode dan huart2.RxState. Hindari menghentikan CPU saat aliran UART aktif. Nilai terakhir saja tidak membuktikan riwayat case.

Jika instrumentasi disetujui, rekam timestamp, byte callback, nilai snapshot switch, jumlah RX per byte, error ORE/FE/NE, status re-arm dan hitungan dispatch pada buffer terbatas. Jangan gunakan printf blocking dalam ISR. Hitungan iterasi switch tidak harus sama dengan jumlah RX.

## 3. Uji pembeda lanjutan

Pertahankan isolasi daya. Gunakan satu pengirim saja saat injeksi. Setiap byte gerak dapat bertahan hingga command berikutnya.

| Uji | Alat dan langkah | Ekspektasi atau risiko yang diuji | Aktual |
|---|---|---|---|
| Injeksi tanpa ESP32 | Lepas TX ESP32. USB-TTL 3,3 V ke PA3, ground bersama, kirim HEX 00 05 00 06 00 03 00 04 00 01 00 02 00 secara bertahap | Cocokkan dengan tabel. 06 berbeda dari ASCII 36. Jika lulus, fokus ke pengirim dan sambungan awal | |
| Dispatch tanpa UART | Hanya setelah disetujui, isolasi RX dan masukkan 0–6 lewat harness diagnostik satu per satu | Jika gagal, telusuri switch dan keluaran lokal | |
| 03 → 06 langsung | Analyzer PC15 dan PC0 | Pulsa berjalan boleh selesai, tidak ada pulsa baru setelah case 6 stabil | |
| 01 → 06 → 00 | Analyzer PWM roda | Catat apakah PWM bertahan saat 06. Saat 00 PWM harus nol | |
| Tombol bersamaan | R1 + L1, lalu L1 + Bawah | 05, lalu 06 | |
| Hilang koneksi | Putus Bluetooth dan UART secara terpisah saat command aktif, lalu sambungkan kembali | Catat waktu respons, perintah yang tertahan dan apakah gerak dimulai ulang | |
| Boot/reset | Amati PWM servo, STEP, PC0 dan PWM roda | Cocokkan dengan kondisi aman tiap mekanisme | |

## 4. Keputusan tim

- [ ] Semua command aktif cocok dari TX sampai case dan output, termasuk pelepasan tombol.
- [ ] Tidak ada STEP tak diperintahkan. R1 lalu L1 menghasilkan HIGH lalu LOW pada PC0.
- [ ] PWM roda sesuai perintah. Transisi langsung, boot, disconnect dan reconnect memenuhi batas aman yang telah ditentukan tim.
- [ ] Setelah pengujian fisik disetujui, uji objek tiruan di Transfer Area. Tunda pelepasan bila objek belum stabil ditopang BR, posisi tidak terlihat jelas atau area kontak keluar batas. Jangan memakai waktu tunggu sebagai bukti dukungan.

**Keputusan dan bukti pendukung** ______________________________

**Tindak lanjut dan penanggung jawab** __________________________
