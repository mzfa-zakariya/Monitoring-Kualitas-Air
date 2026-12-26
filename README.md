<div align="center">

# 💧 Monitoring Kualitas Air Berbasis IoT

**Alat jadi yang memantau TDS dan pH air secara real-time, langsung di LCD maupun dari HP lewat web.**

<p>
<img src="docs/ui/label-arduino-nano.png" alt="Arduino Nano" height="30">
<img src="docs/ui/label-esp8266.png" alt="ESP8266" height="30">
<img src="docs/ui/label-php.png" alt="PHP" height="30">
<img src="docs/ui/label-mysql.png" alt="MySQL" height="30">
</p>

<p><img src="docs/dashboard-web.png" alt="Dashboard web menampilkan TDS 210,17 ppm dan pH 7,38" width="860"></p>

<p>
<a href="#hasil"><img src="docs/ui/menu-hasil.png" alt="Hasil" width="180"></a>
<a href="#cara-kerja"><img src="docs/ui/menu-cara-kerja.png" alt="Cara kerja" width="180"></a>
<a href="#perangkat-keras"><img src="docs/ui/menu-perangkat-keras.png" alt="Perangkat keras" width="180"></a>
<br>
<a href="#cara-membuat"><img src="docs/ui/menu-cara-membuat.png" alt="Cara membuat" width="180"></a>
<a href="#kalibrasi-sensor-ph"><img src="docs/ui/menu-kalibrasi.png" alt="Kalibrasi" width="180"></a>
<a href="#masalah-umum"><img src="docs/ui/menu-masalah-umum.png" alt="Masalah umum" width="180"></a>
</p>

</div>

## Tentang proyek

Memeriksa air kolam atau tangki secara manual itu merepotkan dan mudah terlewat. Alat ini membaca kadar padatan terlarut (TDS) dan pH, menampilkannya di LCD, lalu mengirimkannya ke web supaya kondisi air bisa dilihat dari mana saja.

Proyek ini dikerjakan dari awal sampai jadi: skematik dan PCB di EasyEDA, perakitan ke dalam boks, program dua mikrokontroler, database, hingga dashboard web.

## Hasil

<table>
<tr>
<td width="42%" align="center">
<img src="docs/alat.jpg" alt="Alat dalam boks hitam dengan LCD menyala" width="330">
</td>
<td width="58%">

### Alat sudah dirakit dan menyala

- 📟 **LCD di alat** menampilkan TDS dan pH tanpa perlu internet
- 🌐 **Dashboard web** dengan gauge berwarna dan grafik satu menit terakhir
- 📡 **Kirim data otomatis** lewat WiFi, sekitar setiap 2 detik
- 🗄️ **Data tersimpan** di database MySQL
- 📦 **PCB sendiri** di dalam boks, dengan adaptor 12 V

</td>
</tr>
</table>

## Cara kerja

```mermaid
flowchart LR
    A[Sensor TDS] --> C[Arduino Nano]
    B[Sensor pH] --> C
    C --> D[LCD 16x2]
    C -- UART 9600 --> E[NodeMCU ESP8266]
    E -- HTTPS POST --> F[get_data.php]
    F <--> G[(MySQL)]
    F -- JSON --> H[Dashboard web]
```

1. **Arduino Nano** membaca kedua sensor dan menampilkan hasilnya di LCD.
2. Data dikirim ke **NodeMCU** lewat UART dengan format `TDS:210.17,pH:7.38`.
3. **NodeMCU** meneruskannya ke server lewat WiFi, lalu data disimpan di **MySQL**.
4. **Dashboard** mengambil data terbaru setiap 1 detik.

### Blok diagram

Alat ini terdiri dari dua bagian yang terhubung lewat UART: **transmitter** membaca air, **receiver** mengirim hasilnya ke web.

#### Transmitter: membaca sensor

<table>
<tr>
<td width="50%" align="center"><img src="docs/blok-diagram-transmitter.png" alt="Sensor pH dan TDS masuk ke Arduino Nano, lalu ke komunikasi USART" width="360"></td>
<td width="50%" valign="top">
<p>Dari atas ke bawah:</p>
<ol>
<li><b>Sensor pH dan TDS</b><br>Mengubah kondisi air menjadi tegangan</li>
<li><b>Arduino Nano</b><br>Menghitung nilai pH dan TDS, lalu menampilkannya di LCD</li>
<li><b>Komunikasi UART</b><br>Mengirim hasilnya ke NodeMCU, 9600 baud</li>
</ol>
</td>
</tr>
</table>

#### Receiver: mengirim ke web

<table>
<tr>
<td width="50%" align="center"><img src="docs/blok-diagram-receiver.png" alt="Data USART masuk ke ESP8266, lalu lewat HTTP ke hosting, internet, dan web monitoring" width="360"></td>
<td width="50%" valign="top">
<p>Dari bawah ke atas:</p>
<ol>
<li><b>Komunikasi UART</b><br>Menerima data dari Arduino Nano</li>
<li><b>ESP8266</b><br>Mengirim data ke hosting lewat WiFi</li>
<li><b>Hosting</b><br>Menyimpan data di database MySQL</li>
<li><b>Web monitoring</b><br>Menampilkan data di HP atau komputer lewat internet</li>
</ol>
</td>
</tr>
</table>

## Perangkat keras

| Komponen | Fungsi |
|---|---|
| Arduino Nano | Membaca sensor dan mengatur LCD |
| NodeMCU ESP8266 | Mengirim data ke server lewat WiFi |
| Sensor TDS V1.0 | Mengukur padatan terlarut, 0–1000 ppm |
| Sensor pH-4502C dan probe | Mengukur pH |
| LCD 16x2 dengan modul I2C | Menampilkan hasil di alat |
| Step-down XL4015/XL4005 | Menurunkan 12 V menjadi 5 V |
| Terminal block | Sambungan kabel adaptor |
| Adaptor 12 V dan boks | Sumber daya dan pelindung |
| Resistor 0 Ω (R2) dan 2 kΩ (R3) | Ada di PCB, tetapi tidak menurunkan tegangan UART |

### Skematik

![Skematik monitoring kualitas air](docs/skematik.png)

### Wiring diagram

<div align="center">
<img src="docs/wiring-diagram.png" alt="Wiring diagram Arduino Nano, NodeMCU, sensor, LCD, dan step-down" width="720">
</div>

<details>
<summary><b>Lihat tabel koneksi pin</b></summary>

| Dari | Ke |
|---|---|
| Sensor TDS, output analog | Arduino Nano A0 |
| Sensor pH, output analog (PO) | Arduino Nano A1 |
| LCD I2C SDA | Arduino Nano A4 |
| LCD I2C SCL | Arduino Nano A5 |
| Arduino Nano D1 (TX) | NodeMCU RX |
| Arduino Nano D0 (RX) | NodeMCU TX |
| Step-down 5 V | VIN Nano, 5V/VIN NodeMCU, sensor, dan LCD |
| GND | Semua GND disatukan |

</details>

## Cara membuat

### 1. Siapkan database dan web

1. Buat database MySQL di hosting.
2. Lewat phpMyAdmin, impor [`database/sensor_data.sql`](database/sensor_data.sql) untuk membuat tabelnya.
3. Isi data login database di `web/koneksi.php`.
4. Unggah isi folder `web` ke hosting, bersama logo bernama `smk-logo.png` dan `tei-logo.png`.

### 2. Program NodeMCU

1. Pasang board **ESP8266** lewat Boards Manager di Arduino IDE.
2. Buka `receiver/receiver.ino`, lalu ganti `NAMA_WIFI`, `PASSWORD_WIFI`, dan `DOMAIN_ANDA`.
3. Pilih board **NodeMCU 1.0**, lalu unggah.

### 3. Program Arduino Nano

1. Pasang library **LiquidCrystal I2C** lewat Library Manager.
2. Isi hasil [kalibrasi pH](#kalibrasi-sensor-ph) di `transmitter/transmitter.ino`.
3. Pilih board **Arduino Nano**, lalu unggah.

> [!IMPORTANT]
> Lepas kabel TX/RX antara Nano dan NodeMCU saat mengunggah program, karena jalurnya sama dengan USB.

### 4. Nyalakan

1. Atur keluaran step-down ke **5 V** sebelum menghubungkannya ke rangkaian.
2. Celupkan kedua probe ke air, lalu nyalakan alat.
3. Setelah tulisan "Monitoring Air", LCD menampilkan hasil pengukuran. Buka alamat web untuk melihatnya dari HP.

## Kalibrasi sensor pH

Setiap probe berbeda, jadi ukur dulu tegangannya di dua larutan buffer:

1. Celupkan probe ke buffer **pH 7**, tunggu stabil, lalu ukur tegangan **PO–GND** dengan multimeter.
2. Bilas dengan akuades, lalu ulangi di buffer **pH 4**.
3. Ganti nilai umum berikut di `transmitter/transmitter.ino`, lalu unggah ulang:

```cpp
float voltPH7 = 2.50; // ganti dengan tegangan di buffer pH 7
float voltPH4 = 3.03; // ganti dengan tegangan di buffer pH 4
```

Program menghitungnya dengan `pH = 7 + (V − V7) × (4 − 7) / (V4 − V7)`. Penjelasan lengkapnya ada di repo [Kalibrasi Sensor pH-4502C](https://github.com/mzfa-zakariya/Kalibrasi-Sensor-pH-4502C).

## Membaca dashboard

| Parameter | 🟢 Hijau | 🟠 Oranye | 🔴 Merah |
|---|---|---|---|
| TDS (ppm) | 0–300 | 300–700 | 700–1000 |
| pH | 6–8 | 4–6 dan 8–11 | 0–4 dan 11–14 |

Angka Minimum dan Maksimum adalah batas acuan tetap, bukan hasil pencatatan. Alat ini untuk pemantauan awal, bukan penentu air layak minum.

## Masalah umum

<details>
<summary><b>Lihat gejala dan solusinya</b></summary>

| Gejala | Yang perlu diperiksa |
|---|---|
| LCD kosong | Putar kontras di modul I2C, atau coba alamat `0x3F` |
| NodeMCU tidak terhubung | Nama dan password WiFi; ESP8266 hanya mendukung WiFi 2,4 GHz |
| Unggah program gagal | Lepas dulu kabel TX/RX antara Nano dan NodeMCU |
| Dashboard tidak berubah | Lihat `Respon Server` di Serial Monitor NodeMCU; seharusnya `200` |
| `Koneksi gagal` di web | Isi `web/koneksi.php` dan pastikan databasenya sudah dibuat |
| `Respon Server: 400` | Data dari Nano bukan angka; periksa kabel TX/RX dan ground |
| pH tidak masuk akal | Ulangi kalibrasi dan pastikan probe tidak kering |
| TDS selalu 0 | Probe TDS belum tercelup atau kabel ke A0 longgar |

</details>

## Struktur folder

```
transmitter/          Program Arduino Nano
receiver/             Program NodeMCU ESP8266
web/                  Dashboard, penerima data, dan koneksi database
database/             Struktur tabel MySQL
docs/                 Foto, skematik, diagram, dan tombol README
```

<div align="center">

---

**Dibuat oleh Mohamad Zulfa Zakariya**

XI TEI 2 · SMK Negeri 1 Nglegok · 2025

</div>
