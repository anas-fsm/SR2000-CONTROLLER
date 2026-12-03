# Controller SR2000

Kontroler berbasis **ESP32 WT32-ETH01** untuk mengirim perintah ke scanner **Keyence SR-2000** melalui TCP/Ethernet. Perangkat menyediakan UI di **LCD 20x4 I2C**, navigasi dengan **4 tombol fisik**, serta input alternatif lewat **Serial terminal (WASD/Arrow/Enter/Esc)**.

> Dokumen ini disusun dari implementasi kode saat ini. `README.md` dan `PROJECT_CONTEXT.md` sebelumnya kosong, jadi bagian PRD/perilaku adalah inferensi dari kode.

## Fitur

- Boot sequence dengan status di LCD.
- Load/save konfigurasi jaringan ke NVS (ESP32 Preferences).
- Inisialisasi Ethernet LAN8720 dengan static IP.
- Menu utama LCD:
  1. `LON` - kirim command menyalakan laser/trigger scanner.
  2. `LOFF` - kirim command mematikan laser/trigger scanner.
  3. `Controller IP` - edit IP controller.
  4. `Scanner IP` - edit IP scanner.
  5. `Ethernet Status` - lihat link/IP/state Ethernet.
  6. `Scanner Status` - lihat IP/port/state TCP scanner.
- Editor IP berbasis oktet dengan konfirmasi simpan.
- Layar error untuk kegagalan Ethernet/TCP/timeout/response scanner.
- Auto-timeout saat boot: jika tidak ada input selama **30 detik**, sistem otomatis menjalankan `LON`.

## Hardware

- Board: **WT32-ETH01** (ESP32 + LAN8720 Ethernet)
- Display: **LCD 20x4 I2C**
- Tombol: 4 push button, aktif LOW (`INPUT_PULLUP`)
- Scanner target: **Keyence SR-2000** via TCP

## Pinout

| Fungsi | Pin |
|---|---|
| ETH PHY ADDR | 1 |
| ETH PHY POWER | 16 |
| ETH PHY MDC | 23 |
| ETH PHY MDIO | 18 |
| ETH CLK MODE | `ETH_CLOCK_GPIO0_IN` (GPIO0) |
| I2C SDA | 14 |
| I2C SCL | 15 |
| BTN UP | 32 |
| BTN DOWN | 33 |
| BTN OK | 35 |
| BTN BACK | 39 |

Catatan: GPIO 35 dan 39 adalah pin input-only pada ESP32 klasik dan tidak memiliki pull-up internal. Jika tombol OK/BACK tidak stabil, gunakan pull-up eksternal.

## Konfigurasi Default

Didefinisikan di `src/config/config.h`:

| Parameter | Default |
|---|---|
| Controller IP | `192.168.137.50` |
| Subnet | `255.255.255.0` |
| Gateway | `192.168.137.1` |
| DNS | `8.8.8.8` |
| Scanner IP | `192.168.5.194` |
| Scanner Port | `9000` |

Konfigurasi disimpan di NVS namespace `ctrl_cfg`. Jika belum ada config valid, sistem memakai default.

## Kontrol

### Tombol Fisik

- **UP/DOWN**: navigasi menu / ubah nilai oktet / ubah pilihan YES-NO.
- **OK**: pilih menu / lanjut oktet / konfirmasi.
- **BACK**: kembali / batal.

### Serial Terminal (115200 baud)

- `W` / Arrow Up: UP
- `S` / Arrow Down: DOWN
- `D` / `Enter` / `Space` / Arrow Right: OK
- `A` / `Esc` / `Backspace` / Arrow Left: BACK

## Alur Kerja

1. **Boot**
   - Tampilkan splash screen.
   - Load config NVS.
   - Init Ethernet.
   - Tunggu network.
   - Masuk Main Menu.
2. **Auto LON**
   - Saat boot, timer 30 detik berjalan.
   - Jika ada input user, timer dibatalkan.
   - Jika tidak ada input sampai timeout, sistem otomatis menjalankan aksi `LON`.
3. **Command LON/LOFF**
   - Cek koneksi Ethernet.
   - Buka TCP ke scanner.
   - Kirim `LON\r` atau `LOFF\r`.
   - Tunggu response hingga timeout 3 detik.
   - Tampilkan sukses atau error.
4. **Edit IP**
   - Pilih oktet dengan OK, ubah nilai dengan UP/DOWN.
   - Setelah oktet terakhir, pilih Save YES/NO.
   - Jika Controller IP disimpan, Ethernet diinisialisasi ulang dengan config baru.

## Protokol SR-2000

Implementasi saat ini (`src/protocol/sr2000_protocol.*`):

- Command TX:
  - `LON\r`
  - `LOFF\r`
- Parser RX:
  - `OK`, `LON`, atau `LOFF` dalam response => **OK**
  - `ER` dalam response => **ERROR**
  - Response kosong => **INCOMPLETE**
  - Fallback default => **OK**

Catatan: parser masih sederhana dan menganggap beberapa response sebagai sukses. Sesuaikan dengan manual/protokol aktual SR-2000 jika diperlukan.

## Struktur Proyek

```text
Controller SR2000/
├── platformio.ini
├── README.md
├── PROJECT_CONTEXT.md
├── src/
│   ├── main.cpp
│   ├── config/
│   │   ├── config.h
│   │   ├── constants.h
│   │   └── pins.h
│   ├── display/
│   │   ├── lcd.h
│   │   └── lcd.cpp
│   ├── ethernet/
│   │   ├── ethernet_manager.h
│   │   └── ethernet_manager.cpp
│   ├── fsm/
│   │   ├── fsm.h
│   │   └── fsm.cpp
│   ├── input/
│   │   ├── buttons.h
│   │   ├── buttons.cpp
│   │   ├── serial_input.h
│   │   └── serial_input.cpp
│   ├── protocol/
│   │   ├── sr2000_protocol.h
│   │   └── sr2000_protocol.cpp
│   ├── scanner/
│   │   ├── scanner_tcp.h
│   │   └── scanner_tcp.cpp
│   └── storage/
│       ├── preferences.h
│       └── preferences.cpp
├── include/
├── lib/
└── test/
```

## Build & Upload

Gunakan PlatformIO:

```bash
# Build
pio run

# Upload
pio run -t upload

# Serial monitor
pio device monitor -b 115200
```

Environment: `wt32-eth01` (lihat `platformio.ini`).

## Known Issues / Catatan Teknis

- **GPIO 35/39** adalah input-only pada ESP32 klasik dan tidak punya pull-up internal; BTN OK/BACK perlu pull-up eksternal yang benar.
- **Parser SR-2000** sekarang menolak response tak dikenal (menghindari false-success), tapi tetap perlu divalidasi terhadap protokol/firmware scanner aktual.
- **Serial ESC sequence** (arrow key) mengasumsikan byte sequence datang berurutan; pada beberapa terminal bisa terpecah.
- Belum ada automated test project-specific di `test/`.
