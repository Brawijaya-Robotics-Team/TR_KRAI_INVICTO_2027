# TR INVICTO · KRAI 2027

Firmware **Transporter Robot (TR)** Brawijaya Robotics Team untuk *The Pursuit of Mustika Nusantara*. Operator mengendalikan TR dengan stik PS3. ESP32 menerima input melalui Bluetooth dan mengirim perintah ke STM32F407VGT6 melalui UART.

## Audit kendali aktuator

**[Mulai dari ringkasan audit](docs/audit-tr/README.md)** untuk melihat pemetaan tombol dan urutan pemeriksaan awal.

Tim melaporkan stepper bergerak saat tombol L1 ditekan. Dalam kode yang diaudit, L1 memerintahkan PC0 ke LOW untuk pneumatic 1. Penyebab perbedaan ini masih perlu dikonfirmasi melalui pengukuran.

| Kebutuhan | Panduan |
|---|---|
| Menelusuri byte UART, konfigurasi clock, pin, dan hipotesis penyebab | [Temuan teknis](docs/audit-tr/temuan.md) |
| Merekam sinyal dan mencatat hasil tiap pengujian | [Lembar uji laboratorium](docs/audit-tr/uji-lab.md) |

Sebelum uji sinyal, topang beban, isolasi daya aktuator, dan lepaskan tekanan pneumatik tersimpan secara aman. Firmware yang diaudit belum memiliki batas waktu untuk menghentikan perintah gerak saat komunikasi terputus.

## Firmware

| Target | Kode dan konfigurasi | Peran |
|---|---|---|
| ESP32 | [code_PS3.ino](code_PS3.ino) | Membaca stik PS3 dan mengirim satu byte per perintah |
| STM32F407VGT6 | [platformio.ini](platformio.ini) · [src/main.c](src/main.c) · [include/](include/) | Mengendalikan roda mecanum, stepper, pneumatic, dan servo |

Kedua board diprogram terpisah. Upload target STM32 melalui PlatformIO tidak memperbarui sketch ESP32. Jalur ESP32 GPIO17 (TX) ke STM32 PA3 (RX) menggunakan 38400 baud, 8N1. Serial Monitor ESP32 menggunakan 115200 baud.
