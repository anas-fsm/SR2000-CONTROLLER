# PROJECT_CONTEXT - Controller SR2000

## 1. Tujuan Produk

Menyediakan kontroler lokal berbasis ESP32 WT32-ETH01 untuk mengoperasikan scanner Keyence SR-2000 lewat jaringan Ethernet/TCP. User dapat mengirim command dasar, mengatur IP, dan memantau status lewat LCD 20x4 tanpa PC.

## 2. Ruang Lingkup Saat Ini

### In-scope
- Boot device dan load konfigurasi dari NVS.
- Koneksi Ethernet static IP (LAN8720).
- UI menu LCD 20x4.
- Input via 4 tombol fisik dan Serial terminal.
- Kirim command scanner `LON` dan `LOFF` via TCP.
- Edit dan simpan Controller IP / Scanner IP ke NVS.
- Tampilan status Ethernet dan Scanner.
- Error screen untuk kondisi gagal.

### Out-of-scope / belum ada
- Konfigurasi subnet/gateway/DNS/scanner port dari UI.
- Scan/read barcode data dari SR-2000.
- Web UI, MQTT, REST API, OTA.
- Auth/user management.
- Automated unit/integration test untuk logic project.

## 3. User / Operator Flow

1. Device nyala -> boot screen.
2. Sistem load config NVS; jika tidak ada, pakai default.
3. Sistem init Ethernet.
4. Masuk Main Menu.
5. Jika tidak ada input selama 30 detik sejak boot, auto-trigger `LON`.
6. Operator memilih menu:
   - `LON/LOFF`: kirim command ke scanner.
   - `Controller IP/Scanner IP`: edit oktet, simpan YES/NO.
   - `Ethernet Status/Scanner Status`: lihat informasi, keluar dengan BACK.

## 4. State Machine

`SystemState` (`src/fsm/fsm.h`):

| State | Deskripsi |
|---|---|
| `STATE_BOOT` | Inisialisasi bertahap: load config, ETH init, network wait, ready. |
| `STATE_MAIN_MENU` | Navigasi 6 menu. |
| `STATE_LON` | Eksekusi command `LON\r` ke scanner. |
| `STATE_LOFF` | Eksekusi command `LOFF\r` ke scanner. |
| `STATE_CONTROLLER_IP` | Editor IP controller + konfirmasi simpan. |
| `STATE_SCANNER_IP` | Editor IP scanner + konfirmasi simpan. |
| `STATE_ETHERNET_STATUS` | Tampilan status link/IP/state Ethernet. |
| `STATE_SCANNER_STATUS` | Tampilan IP/port/state TCP scanner. |
| `STATE_ERROR` | Tampilan error; BACK ke menu. |

## 5. Arsitektur Modul

- `main.cpp`: orkestrasi setup/loop, auto-timeout boot, mapping Serial ke `FSM::handleButton()`.
- `fsm/*`: logic utama state dan UI flow.
- `display/lcd.*`: abstraksi render LCD 20x4.
- `input/buttons.*`: debounce tombol fisik ACTIVE LOW.
- `input/serial_input.*`: parser input serial/WASD/arrow.
- `ethernet/ethernet_manager.*`: wrapper ETH/LAN8720 + event handler.
- `scanner/scanner_tcp.*`: TCP client state machine untuk command/response.
- `protocol/sr2000_protocol.*`: definisi command dan parser response.
- `storage/preferences.*`: persistensi config ke NVS.

## 6. Konfigurasi & Data

### Default (`src/config/config.h`)
- Controller IP: `192.168.137.50`
- Subnet: `255.255.255.0`
- Gateway: `192.168.137.1`
- DNS: `8.8.8.8`
- Scanner IP: `192.168.5.194`
- Scanner Port: `9000`

### NVS keys (`src/storage/preferences.cpp`, namespace `ctrl_cfg`)
- `valid` (bool)
- `ctrl_ip` (uint)
- `subnet` (uint)
- `gateway` (uint)
- `dns` (uint)
- `scan_ip` (uint)
- `scan_port` (ushort)

## 7. Protokol & Integrasi Scanner

- Transport: TCP client ke `scannerIP:scannerPort`.
- TX: `LON\r`, `LOFF\r`.
- RX: dibaca sampai `\r` saat available.
- Parse sukses: mengandung `OK`, `LON`, atau `LOFF`.
- Parse error: mengandung `ER`.
- Timeout: `TCP_TIMEOUT_MS = 3000`.

## 8. Batasan / Known Issues

1. **GPIO 35/39 input-only**: BTN OK/BACK tidak punya pull-up internal pada ESP32 klasik; butuh pull-up eksternal/wiring yang benar.
2. **Parser SR-2000**: response tak dikenal sekarang diperlakukan error untuk menghindari false-success; tetap perlu validasi dengan protokol scanner aktual.
3. **Serial ESC sequence**: parser arrow key mengasumsikan byte sequence datang langsung; bisa bermasalah pada terminal tertentu.
4. **LCD constants**: `LCDManager` masih hardcode `0x27,20,4` meski konstanta ada di `constants.h`.
5. **Automated test**: belum ada test project-specific di `test/`.
6. **Dokumentasi inferensi**: README/PROJECT_CONTEXT disusun dari kode; validasi dengan kebutuhan asli/owner project tetap diperlukan.
