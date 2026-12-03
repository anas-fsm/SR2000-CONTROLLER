# Pinout - Controller SR2000

Dokumen ini merangkum pin GPIO yang digunakan oleh firmware pada board **WT32-ETH01 (ESP32)**, berdasarkan `src/config/pins.h` dan penggunaan di kode.

## Ringkasan

| GPIO | Nama di kode | Fungsi | Mode / Catatan | Terhubung ke |
|---:|---|---|---|---|
| 0 | `ETH_CLK_MODE` | ETH clock input | `ETH_CLOCK_GPIO0_IN` | Clock LAN8720 (internal board WT32-ETH01) |
| 14 | `PIN_I2C_SDA` | I2C SDA | I2C | LCD 20x4 I2C, pin SDA |
| 15 | `PIN_I2C_SCL` | I2C SCL | I2C | LCD 20x4 I2C, pin SCL |
| 16 | `ETH_PHY_POWER` | ETH PHY power/enable | Output oleh stack ETH | LAN8720 PHY power/enable (internal board WT32-ETH01) |
| 18 | `ETH_PHY_MDIO` | ETH MDIO | ETH RMII management | LAN8720 MDIO (internal board WT32-ETH01) |
| 23 | `ETH_PHY_MDC` | ETH MDC | ETH RMII management | LAN8720 MDC (internal board WT32-ETH01) |
| 32 | `PIN_BTN_UP` | Tombol UP | `INPUT_PULLUP`, aktif LOW | Push button UP ke GND |
| 33 | `PIN_BTN_DOWN` | Tombol DOWN | `INPUT_PULLUP`, aktif LOW | Push button DOWN ke GND |
| 35 | `PIN_BTN_OK` | Tombol OK | `INPUT_PULLUP` di kode, **input-only, no internal pull-up** | Push button OK ke GND + **pull-up eksternal ke 3.3V** |
| 39 | `PIN_BTN_BACK` | Tombol BACK | `INPUT_PULLUP` di kode, **input-only, no internal pull-up** | Push button BACK ke GND + **pull-up eksternal ke 3.3V** |

## Ethernet LAN8720 (WT32-ETH01)

Konfigurasi di `src/config/pins.h` dan `src/ethernet/ethernet_manager.cpp`:

| Parameter | Nilai | Keterangan |
|---|---|---|
| `ETH_PHY_ADDR` | `1` | Alamat PHY LAN8720 |
| `ETH_PHY_LAN8720` | tipe PHY | Dipakai saat `ETH.begin(...)` |
| `ETH_PHY_POWER` | GPIO 16 | Enable/power PHY |
| `ETH_PHY_MDC` | GPIO 23 | MDC |
| `ETH_PHY_MDIO` | GPIO 18 | MDIO |
| `ETH_CLK_MODE` | `ETH_CLOCK_GPIO0_IN` | Clock dari GPIO0 |

Catatan: pin ETH ini adalah wiring internal modul WT32-ETH01 ke LAN8720; biasanya tidak dihubungkan manual kecuali desain board custom.

## LCD I2C 20x4

Konfigurasi di `src/config/pins.h`, `src/config/constants.h`, `src/display/lcd.cpp`:

| Parameter | Nilai | Keterangan |
|---|---|---|
| SDA | GPIO 14 | `Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL)` |
| SCL | GPIO 15 | I2C clock |
| Alamat I2C | `0x27` | Hardcoded di `LCDManager` (`lcd(0x27,20,4)`) |
| Ukuran | 20 kolom x 4 baris | LCD karakter |

Koneksi LCD:

| Pin LCD I2C module | Terhubung ke |
|---|---|
| GND | GND ESP32/board |
| VCC | 5V atau 3.3V sesuai modul backpack LCD |
| SDA | GPIO 14 |
| SCL | GPIO 15 |

## Tombol Fisik

Konfigurasi di `src/config/pins.h` dan `src/input/buttons.cpp`:

| Tombol | GPIO | Mode kode | Logika | Koneksi fisik |
|---|---:|---|---|---|
| UP | 32 | `INPUT_PULLUP` | Aktif LOW (ditekan = LOW) | Satu kaki ke GPIO32, kaki lain ke GND |
| DOWN | 33 | `INPUT_PULLUP` | Aktif LOW | Satu kaki ke GPIO33, kaki lain ke GND |
| OK | 35 | `INPUT_PULLUP` (tidak efektif internal) | Aktif LOW | Satu kaki ke GPIO35, kaki lain ke GND; **tambahkan pull-up eksternal ke 3.3V** |
| BACK | 39 | `INPUT_PULLUP` (tidak efektif internal) | Aktif LOW | Satu kaki ke GPIO39, kaki lain ke GND; **tambahkan pull-up eksternal ke 3.3V** |

## Pin yang Perlu Perhatian

- **GPIO 35, 39**: input-only pada ESP32 klasik. Tidak ada pull-up internal; jika tidak ada pull-up eksternal, pembacaan bisa floating/tidak stabil.
- **GPIO 0**: dipakai untuk ETH clock (`ETH_CLOCK_GPIO0_IN`) pada WT32-ETH01. Hindari memakainya untuk fungsi lain.
- **Alamat LCD**: kode saat ini hardcode `0x27`; jika modul LCD Anda `0x3F` atau lain, sesuaikan di `src/display/lcd.cpp`.

## Sumber Kode

- `src/config/pins.h` - definisi pin
- `src/config/constants.h` - konstanta LCD/debug
- `src/ethernet/ethernet_manager.cpp` - inisialisasi ETH
- `src/display/lcd.cpp` - inisialisasi I2C/LCD
- `src/input/buttons.cpp` - mode pin tombol dan debounce
