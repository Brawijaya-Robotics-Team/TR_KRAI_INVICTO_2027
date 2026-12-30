# Audit kendali TR INVICTO · KRAI 2027

**Status — Audit kode selesai. Penyebab gerakan stepper belum terbukti di hardware.**

Operator melaporkan hanya tombol L1 yang menghasilkan gerakan. Stepper bergerak, padahal operator mengharapkan pneumatic. Perubahan baud rate dan clock belum menyelesaikan keluhan.

Pada [firmware TR yang diaudit](https://github.com/Brawijaya-Robotics-Team/TR_KRAI_INVICTO_2027/tree/9c11e77d0388bd8059f70292d27d793a56e65577), tombol L1 mengirim byte `0x06`. STM32 menjalankan `pneu1_Off()` dan menarik PC0 ke LOW. **Case 6 tidak memanggil stepper.** Jika PC0 sudah LOW sejak boot, menekan L1 saja tidak mengubah pin. Ini menjelaskan mengapa pneumatic bisa tampak diam, tetapi belum menjelaskan gerakan stepper.

## Mulai dari satu rekaman

Dengan daya aktuator terisolasi, beban ditopang, dan tekanan tersimpan dilepas secara aman, rekam GPIO17, PA3, PC0, dan PC15 bersamaan. Uji **idle → R1 → idle → L1 → idle → Bawah → idle → Kiri → idle**. Jangan ubah mapping atau clock selama pengambilan data awal.

| Tujuan | Dokumen |
|---|---|
| Menguji di meja dan mencatat hasil | [Lembar uji laboratorium](uji-lab.md) |
| Menelusuri kode, clock, pin, dan hipotesis | [Bukti teknis dan risiko](temuan.md) |

## Peta perintah aktif

| Tombol | Byte mentah | Keluaran yang diminta firmware |
|---|---|---|
| Idle terhubung | `00` | STEP LOW dan PWM roda nol. Relay mempertahankan keadaan |
| Atas | `01` | Mecanum maju |
| Kanan | `02` | Mecanum mundur |
| Bawah | `03` | Stepper 1, DIR HIGH |
| Kiri | `04` | Stepper 1, DIR LOW |
| R1 | `05` | PC0 HIGH |
| L1 | `06` | PC0 LOW |

Sumber — [pemilihan tombol ESP32](../../code_PS3.ino#L85-L130) dan [switch aktif STM32](../../src/main.c#L148-L171). HIGH dan LOW menunjukkan level GPIO. Pastikan polaritas relay, katup, dan fungsi mekanisme sebelum menyimpulkan gerak silinder.

## Sebelum menyalakan aktuator

- [ ] Cocokkan versi firmware **kedua board** dengan sumber yang diuji.
- [ ] Pastikan tidak ada pulsa STEP baru pada perintah relay dan roda berhenti sesuai kebijakan kendali.
- [ ] Periksa beban listrik PC13/PC15, driver, dan kondisi boot.
- [ ] Tentukan serta uji kondisi aman untuk tiap mekanisme ketika Bluetooth atau UART hilang. Firmware yang diaudit belum memiliki timeout perintah.

Audit ini tidak mencakup build, flash, atau pengukuran hardware. Semua nilai pada lembar uji adalah prediksi sampai kolom aktual diisi.
