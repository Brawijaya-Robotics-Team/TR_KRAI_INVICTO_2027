[Ringkasan](README.md) · [Lembar uji](uji-lab.md)

# Bukti teknis dan risiko kendali TR

Acuan TR adalah commit [9c11e77](https://github.com/Brawijaya-Robotics-Team/TR_KRAI_INVICTO_2027/commit/9c11e77d0388bd8059f70292d27d793a56e65577) pada main. Working tree bersih saat audit. Binary yang sedang berjalan di ESP32 dan STM32 belum diketahui.

## Jalur tombol L1

```text
PS3 → Bluetooth → ESP32 notify() → loop() → Serial2.write(6)
  → GPIO17 TX → PA3 RX → USART2_IRQHandler → HAL_UART_IRQHandler
  → HAL_UART_RxCpltCallback → receiveESP[0] → case 6
  → pneu1_Off() → PNEU1_OFF → PC0 LOW
```

1. [Sketch ESP32](../../code_PS3.ino#L17-L130) mengirim satu byte biner. Serial Monitor 115200 menampilkan nama tombol. Jalur ke STM32 memakai Serial2 38400 8N1. Log nama belum membuktikan byte di kabel.
2. Urutan prioritas adalah R1, L1, Atas, Kanan, Bawah, Kiri. L2/R2, L3/R3, empat tombol bentuk, Select, dan Start dibaca tetapi tidak memiliki cabang kirim tersendiri. Jika ditekan sendirian, hasilnya idle.
3. [MSP](../../src/stm32f4xx_hal_msp.c#L121-L152) mengaktifkan USART2, AF7, dan NVIC. [IRQ](../../src/stm32f4xx_it.c#L202-L207) meneruskan interrupt ke HAL. [Callback](../../src/main.c#L406-L421) menyalin satu byte lalu mengaktifkan penerimaan berikutnya.
4. [Case 6](../../src/main.c#L148-L171) memanggil [fungsi pneumatic](../../src/pneumatic.c#L36-L37) yang memakai [makro PC0](../../include/pneumatic.h#L27-L38). Hanya case 3 dan 4 memanggil [pulsa stepper 1](../../src/stepper.c#L80-L95). Switch panjang di bawahnya dikomentari.

## Hipotesis menurut urutan pemeriksaan

| Urutan | Dugaan dan bukti | Batas bukti | Uji pembeda |
|---|---|---|---|
| 1 | Versi board berbeda. [Commit 38f4a46](https://github.com/Brawijaya-Robotics-Team/TR_KRAI_INVICTO_2027/commit/38f4a46) mengganti USART2 115200 ke 38400. Sketch ESP32 terpisah dari [target PlatformIO STM32](../../platformio.ini) | Riwayat Git tidak menyatakan versi yang terpasang | Cocokkan log upload dan identitas binary kedua board |
| 2 | Byte salah sejak ESP32, di kabel, atau saat decode USART | Kedua konfigurasi sumber sepakat pada 38400. Kemiripan biner 6 dan 3 tidak membuktikan bit bergeser | Bandingkan TX, RX dan callback pada rekaman yang sama |
| 3 | Wiring tertukar, noise, atau stepper yang diamati berbeda | PC0 dan PC15 tidak berimpit dalam definisi pin | Telusuri konektor dan ukur STEP di MCU serta masukan driver |
| 4 | Command tertimpa atau tertahan | Hanya byte terakhir disimpan. Ini belum menjelaskan perubahan 6 menjadi 3 secara konsisten | Bandingkan urutan byte callback dengan nilai yang dipakai switch |
| 5 | Relay sudah LOW, polaritas berbeda, atau motor belum mampu bergerak pada duty awal | Dapat menjelaskan keluaran yang tampak diam, tetapi tidak menghasilkan STEP | Uji R1 lalu L1 dan ukur PWM sebelum menilai beban |

## Clock dan keluaran yang diprediksi

Asumsi perhitungan adalah kristal fisik 8 MHz. Periksa penandaan dan skematik board. Nilai HSE di build flag hanya menyatakan asumsi software.

| Jalur | Perhitungan |
|---|---|
| HSE → PLL → SYSCLK | 8 MHz ÷ 4 × 168 ÷ 2 = 168 MHz. PLLQ 7 menghasilkan 48 MHz |
| HCLK, PCLK1, PCLK2 | 168, 42, 84 MHz |
| USART2, oversampling 16 | BRR 0x0446, 42.000.000 ÷ 1094 ≈ 38.391,2 baud, galat −0,023% |
| Bit dan frame 8N1 nominal | 26,04 µs per bit, 260,42 µs per byte |
| TIM2/4/12 | 84 MHz ÷ 84 ÷ 1000 = 1 kHz. Vx ±2000 menghasilkan CCR sekitar 276 atau 27,6% |
| TIM9/10 | 168 MHz ÷ 168 ÷ 20.000 = 50 Hz. Pulsa awal 500 µs |
| Stepper 1 | Dua delay DWT masing-masing 200 µs, sekitar 2,5 kHz sebelum overhead |

Rujukan — [PLL](../../src/main.c#L364-L403), [USART2](../../src/usart.c#L41-L49), [timer](../../src/tim.c), [kinematika](../../src/invicto_motor.c#L86-L102), [delay DWT](../../src/utils.c), [parameter stepper](../../include/stepper.h#L26), [RM0090](https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf).

## Pin dan inisialisasi

[main.c](../../src/main.c#L78-L119) menjalankan HAL, clock, GPIO, TIM2/4/12, USART2, start PWM roda, Stepper_Init, Pneumatic_Init, Servo_Init, perintah roda nol, lalu RX interrupt.

| Pemilik | Pin sesuai urutan fungsi | Mode |
|---|---|---|
| USART2 TX/RX | PA2 / PA3 | AF7 pull-up |
| Motor 1 RPWM/LPWM | PB3 / PA15 | TIM2 CH2/1 AF1 |
| Motor 2 RPWM/LPWM | PB7 / PB6 | TIM4 CH2/1 AF2 |
| Motor 3 RPWM/LPWM | PB10 / PB11 | TIM2 CH3/4 AF1 |
| Motor 4 RPWM/LPWM | PB15 / PB14 | TIM12 CH2/1 AF9 |
| STEP/DIR 1, 2, 3 | PC15/PC13, PB13/PC5, PD6/PD4 | Output push-pull |
| Relay 1–4 | PC0–PC3 | Output push-pull |
| Servo 1–3 | PE5, PE6, PB8 | TIM9 CH1/2, TIM10 CH1 AF3 |
| SWDIO/SWCLK | PA13 / PA14 | Debug |

[GPIO](../../src/gpio.c#L42-L85) dan modul stepper/pneumatic menginisialisasi ulang pin yang sama secara konsisten. Periksa fungsi JTAG/SWO pada PA15/PB3 dan kemungkinan rangkaian LSE di PC15. Lihat [PWM motor](../../src/tim.c#L244-L320) dan [servo](../../src/servo.c#L23-L86).

**Perhatian PC13/PC15.** [Stepper_Init](../../src/stepper.c#L21-L54) memakai VERY_HIGH. [Datasheet ST](https://www.st.com/resource/en/datasheet/stm32f407ie.pdf#page=118) membatasi kelompok pin ini hingga 2 MHz pada beban maksimum 30 pF dan membatasi penggunaan sebagai sumber arus. Periksa beban optocoupler, buffer, serta waktu setup DIR terhadap STEP. Frekuensi pulsa 2,5 kHz saja tidak membuktikan antarmuka listrik sesuai.

## Risiko yang perlu ditangani terpisah

- **Putus koneksi.** ESP32 keluar dari loop tanpa mengirim idle. STM32 tidak memeriksa umur command. Tentukan respons aman per mekanisme, termasuk kondisi saat membawa beban dan saat tersambung kembali.
- **Gerak tersisa.** Pada 01 → 06 langsung, PWM roda dapat bertahan. Pada 03 → 06, satu pulsa yang sedang diproses dapat selesai. Setelah case 6 mulai berjalan stabil, tidak ada instruksi pulsa baru.
- **Penerimaan.** [receiveESP](../../src/main.c#L50-L51) belum volatile. RX satu byte dapat ditimpa sebelum dibaca. Status HAL saat re-arm dan ORE/FE/NE belum dicatat. Volatile saja tidak membuat antrean. ESP32 mengirim tanpa interval eksplisit, laju aktual belum diukur.
- **Boot.** Servo langsung menerima PWM. PC0 LOW belum tentu berarti katup aman. Konfirmasi fungsi setiap aktuator sebelum memilih kondisi gagal aman.

## Serah terima dengan Builder Robot

Pada [BR master f56443d](https://github.com/Brawijaya-Robotics-Team/ROS2BRnew/blob/f56443da868754ab795a559e7a79be01c6b4d245/src/br2_gazebo/src/real_br_node.cpp#L400-L437), gripper depan dipilih untuk Earth Block dan belakang untuk Sky Block atau Mustika. [Logika tunggu](https://github.com/Brawijaya-Robotics-Team/ROS2BRnew/blob/f56443da868754ab795a559e7a79be01c6b4d245/src/br2_gazebo/src/real_br_node.cpp#L696-L730) dapat mencatat pengambilan setelah waktu tunggu tanpa konfirmasi sensor. Perilaku fisik belum diuji. Risiko ini terpisah dari anomali tombol L1.

Appendix V1.1 hlm. 3–6 menetapkan balok 350 dan 200 mm, Mustika sekitar Ø210 mm dan Transfer Area 1.000 × 1.000 mm. Menurut [Rulebook V1.1 pasal 3.4, 3.6, 4.4–4.5 dan 11.11](https://aburobocon2027.id/wp-content/uploads/2026/10/ABU_Robocon_2027_Rulebook_V1.1.pdf), TR membawa maksimal tiga blok. Mustika diambil setelah Sanctuary Mandate terpenuhi dan diserahkan langsung tanpa membawa blok lain. Pastikan BR menopangnya sebelum TR melepas. Hindari komunikasi atau sinyal berkode antarrobot. Aturan nasional dan revisi setelah V1.1 belum diperiksa.
