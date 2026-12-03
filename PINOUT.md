# Pinout & Wiring - Controller SR2000

Dokumen ini merangkum pin GPIO yang digunakan firmware pada board **WT32-ETH01 (ESP32)**, berdasarkan `src/config/pins.h` dan penggunaan di kode.

> Catatan: ini dokumentasi dari sisi firmware. Pastikan wiring fisik mengikuti tegangan 3.3V ESP32 dan datasheet modul yang Anda pakai.

## 1) Ringkasan Pin

| GPIO | Nama di kode | Fungsi | Mode / Catatan | Terhubung ke |
|---:|---|---|---|---|
| 0 | `ETH_CLK_MODE` | ETH clock input | `ETH_CLOCK_GPIO0_IN` | Clock LAN8720 (internal WT32-ETH01) |
| 14 | `PIN_I2C_SDA` | I2C SDA | `Wire.begin(SDA,SCL)` | LCD 20x4 I2C SDA |
| 15 | `PIN_I2C_SCL` | I2C SCL | `Wire.begin(SDA,SCL)` | LCD 20x4 I2C SCL |
| 16 | `ETH_PHY_POWER` | ETH PHY power/enable | Dikendalikan stack ETH | LAN8720 power/enable (internal WT32-ETH01) |
| 18 | `ETH_PHY_MDIO` | ETH MDIO | RMII management | LAN8720 MDIO (internal WT32-ETH01) |
| 23 | `ETH_PHY_MDC` | ETH MDC | RMII management | LAN8720 MDC (internal WT32-ETH01) |
| 32 | `PIN_BTN_UP` | Tombol UP | `INPUT_PULLUP`, aktif LOW | Push button UP -> GND |
| 33 | `PIN_BTN_DOWN` | Tombol DOWN | `INPUT_PULLUP`, aktif LOW | Push button DOWN -> GND |
| 35 | `PIN_BTN_OK` | Tombol OK | Input-only, **tanpa pull-up internal** | Push button OK -> GND + pull-up eksternal ke 3.3V |
| 39 | `PIN_BTN_BACK` | Tombol BACK | Input-only, **tanpa pull-up internal** | Push button BACK -> GND + pull-up eksternal ke 3.3V |

## 2) Wiring LCD 20x4 I2C

LCD yang diasumsikan: modul **LCD 20x4 + backpack I2C PCF8574** (alamat umum `0x27`, sesuai kode).

| Pin modul LCD I2C | Hubungkan ke | Keterangan |
|---|---|---|
| VCC | 5V atau 3.3V | Ikuti spesifikasi modul backpack/LCD Anda. Banyak modul I2C jalan di 5V; pastikan level SDA/SCL aman untuk ESP32. |
| GND | GND | **Ground harus common** dengan WT32-ETH01. |
| SDA | GPIO 14 | `PIN_I2C_SDA` |
| SCL | GPIO 15 | `PIN_I2C_SCL` |

Konstanta firmware:
- I2C addr: `0x27` (hardcoded di `src/display/lcd.cpp`)
- Ukuran: 20 kolom x 4 baris

Jika LCD tidak tampil, cek alamat I2C modul (`0x27`/`0x3F`) dan tegangan VCC modul.

## 3) Wiring Tombol

Semua tombol aktif LOW: saat ditekan, pin terbaca LOW.

### Tombol dengan pull-up internal (GPIO 32, 33)

| Tombol | GPIO | Wiring |
|---|---:|---|
| UP | 32 | 1 kaki tombol -> GPIO32, kaki lain -> GND |
| DOWN | 33 | 1 kaki tombol -> GPIO33, kaki lain -> GND |

### Tombol input-only, wajib pull-up eksternal (GPIO 35, 39)

GPIO 35 dan 39 pada ESP32 klasik **tidak punya pull-up internal**. Tambahkan resistor pull-up eksternal.

| Tombol | GPIO | Wiring |
|---|---:|---|
| OK | 35 | 1 kaki tombol -> GPIO35, kaki lain -> GND; resistor **10kΩ (tipikal)** dari GPIO35 ke **3.3V** |
| BACK | 39 | 1 kaki tombol -> GPIO39, kaki lain -> GND; resistor **10kΩ (tipikal)** dari GPIO39 ke **3.3V** |

Diagram sederhana (berlaku untuk OK/BACK):

```text
3.3V ----[10k]----+---- GPIO35/39
                  |
                [BTN]
                  |
                 GND
```

## 4) Ethernet LAN8720 (WT32-ETH01)

Pin Ethernet di bawah ini adalah koneksi internal modul WT32-ETH01 ke PHY LAN8720, **bukan wiring eksternal biasa**.

| Parameter | Nilai | Keterangan |
|---|---|---|
| `ETH_PHY_ADDR` | `1` | Alamat PHY |
| `ETH_PHY_POWER` | GPIO 16 | Enable/power PHY |
| `ETH_PHY_MDC` | GPIO 23 | MDC |
| `ETH_PHY_MDIO` | GPIO 18 | MDIO |
| `ETH_CLK_MODE` | `ETH_CLOCK_GPIO0_IN` | Clock dari GPIO0 |

Wiring eksternal Ethernet:
- Hubungkan kabel RJ45 dari WT32-ETH01 ke switch/router/jaringan yang sama dengan Keyence SR-2000.
- Pastikan IP Controller dan Scanner berada di subnet/routing yang sesuai konfigurasi.

## 5) Power & Ground

| Item | Panduan |
|---|---|
| VCC board | Sesuaikan input daya WT32-ETH01 (umumnya modul 5V via pin 5V, tergantung board revision). |
| Level logika | GPIO ESP32 adalah **3.3V**. Jangan masukkan sinyal 5V langsung ke GPIO. |
| GND | Semua periferal (LCD, tombol, sumber daya) harus **common ground**. |

## 6) Checklist Wiring Cepat

- [ ] GPIO14 -> SDA LCD, GPIO15 -> SCL LCD.
- [ ] GND LCD common dengan GND board.
- [ ] Tombol UP/DOWN/OK/BACK satu sisi ke GPIO, sisi lain ke GND.
- [ ] Pull-up eksternal 10k ke 3.3V terpasang untuk GPIO35 (OK) dan GPIO39 (BACK).
- [ ] Kabel Ethernet terhubung, IP Controller/Scanner benar.
- [ ] Tidak ada sinyal 5V masuk ke GPIO ESP32.

## Sumber Kode

- `src/config/pins.h` - definisi pin
- `src/config/constants.h` - konstanta LCD
- `src/display/lcd.cpp` - inisialisasi I2C/LCD
- `src/input/buttons.cpp` - mode pin tombol/debounce
- `src/ethernet/ethernet_manager.cpp` - inisialisasi ETH LAN8720
