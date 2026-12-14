# Pendeteksi Getaran/Gempa Berbasis Arduino Uno

Final project mata kuliah **Sistem Tertanam** — **Kelompok 1**.

Prototipe alat peringatan getaran yang bekerja mandiri. Sensor SW-420 memantau getaran, dan program menghitung jumlah pulsa sensor dalam setiap satu detik. Jika jumlahnya mencapai ambang, alat menyalakan LED merah, membunyikan buzzer, menampilkan peringatan di LCD, dan memutar servo untuk membuka pintu model rumah. Alat kembali ke keadaan aman setelah 3 detik tanpa getaran.

## Anggota Kelompok

| No | Nama | NIM |
|----|------|-----|
| 1 | Faruh Latif Faza | 60200125034 |
| 2 | Ahmad Afif | 60200125078 |
| 3 | Agil Miswary | 60200125121 |
| 4 | Muhammad Syathir Musyfiq Azis | 60200125031 |
| 5 | Shiddiq Minwar Al Amin | 60200125001 |

## Konsep Proyek

### Latar belakang
Gempa bumi sulit diprediksi dan sering datang tanpa tanda. Dalam detik-detik pertama, orang di dalam bangunan harus segera sadar dan bergerak keluar, padahal tidak semua orang peka terhadap getaran (misalnya saat tidur nyenyak atau memakai headphone), dan pintu yang tertutup menambah waktu untuk keluar. Di sisi lain, sensor getar sederhana mudah terpicu oleh ketukan di meja atau langkah kaki sehingga alarm palsu mengganggu dan akhirnya diabaikan. Karena itu dibutuhkan sistem yang peka sekaligus mampu membedakan getaran kecil sesaat dari getaran kuat yang berlangsung terus-menerus.

### Tujuan
1. Mengenali getaran secara otomatis dan terus-menerus tanpa campur tangan pengguna.
2. Mengurangi alarm palsu dengan menghitung jumlah pulsa sensor per detik, sehingga hanya getaran kuat dan berkelanjutan yang dianggap gempa.
3. Memberi peringatan lewat tiga cara sekaligus: visual (LED), suara (buzzer), dan tulisan (LCD).
4. Membuka akses keluar secara otomatis lewat gerakan servo saat gempa terdeteksi.
5. Menahan alarm tetap aktif 3 detik setelah getaran terakhir agar peringatan tidak putus-putus.
6. Melatih penerapan sistem tertanam: perakitan rangkaian, pemrograman, dan pengujian.

### Cara kerja singkat
Pada kondisi **aman**: LED hijau menyala, LCD menampilkan "Aman", servo di 0° (pintu tertutup). Pada kondisi **gempa** (pulsa per detik ≥ ambang): LED merah dan buzzer aktif, LCD menampilkan "GEMPA TERDETEKSI", servo ke 90° (pintu terbuka). Setelah 3 detik tanpa getaran, sistem kembali ke kondisi aman.

## Komponen dan Teknologi

| Komponen | Fungsi |
|----------|--------|
| Arduino Uno (ATmega328P, 16 MHz) | Menghitung pulsa, menentukan kondisi aman/gempa, mengatur semua keluaran |
| Sensor getar SW-420 | Menghasilkan pulsa digital pada D2 setiap ada getaran; sensitivitas diatur dengan potensiometer modul |
| LED hijau dan LED merah | Indikator status; selalu berlawanan keadaan |
| Buzzer piezo | Alarm suara dengan `tone()` pada 2000 Hz |
| Servo SG90 | Menggerakkan pintu model: 0° tertutup, 90° terbuka (PWM di D9) |
| LCD 16x2 + modul I2C | Menampilkan status dan jumlah pulsa (SDA di A4, SCL di A5, alamat 0x27 atau 0x3F) |
| Breadboard, kabel jumper, USB | Merakit tanpa solder dan memberi daya 5V |

Perangkat lunak: Arduino IDE dengan library `Wire`, `LiquidCrystal_I2C`, dan `Servo`. Bahasa pemrograman C/C++.

## Rangkaian

![Skema koneksi komponen pada Arduino Uno](docs/skema-koneksi.png)

| Komponen | Pin Arduino |
|----------|-------------|
| Sensor getar SW-420 (OUT) | D2 |
| LED hijau | D3 |
| LED merah | D4 |
| Buzzer | D5 |
| Servo SG90 (sinyal) | D9 |
| LCD I2C SDA / SCL | A4 / A5 |
| VCC dan GND sensor, servo, LCD | Rel daya bersama (5V dan GND Arduino) |

LED dipasang melalui resistor 220 Ω.

## Implementasi

Implementasi dilakukan dalam tiga tahap: perakitan rangkaian sesuai skema, pemrograman, lalu pengujian setiap keluaran sebelum diuji sebagai satu sistem.

Program tidak menganggap setiap getaran sebagai gempa. Parameter berikut disimpan sebagai konstanta sehingga mudah disetel ulang:

| Parameter | Nilai | Fungsi |
|-----------|-------|--------|
| `AMBANG_PULSA` | 8 pulsa | Jumlah minimal pulsa dalam satu jendela agar dianggap gempa |
| `JENDELA_WAKTU` | 1000 ms | Lama satu periode penghitungan pulsa |
| `DURASI_HOLD` | 3000 ms | Lama alarm bertahan setelah getaran terakhir |
| `DEBOUNCE_PULSA` | 15 ms | Jeda minimal antar pulsa untuk menyaring pantulan sinyal |
| `SUDUT_AMAN` / `SUDUT_GEMPA` | 0° / 90° | Posisi servo saat pintu tertutup / terbuka |

Alur pada `loop()`: (1) mendeteksi kenaikan sinyal (rising edge) dan menghitung pulsa baru hanya jika berjarak minimal 15 ms dari pulsa sebelumnya; (2) setiap 1000 ms jumlah pulsa dievaluasi lalu penghitung di-reset, dan jika jumlahnya ≥ 8 kondisi gempa diaktifkan; (3) selama gempa, setiap pulsa baru memperbarui waktu getaran terakhir; (4) setelah 3 detik tanpa getaran, sistem kembali aman. Seluruh pewaktuan memakai `millis()` tanpa `delay()`, sehingga sensor dapat dibaca setiap saat.

```cpp
if (sekarang - awalJendelaMs >= JENDELA_WAKTU) {
  if (jumlahPulsa >= AMBANG_PULSA) {
    waktuGetaranTerakhirMs = sekarang;
    if (!statusGempa) terapkanKondisiGempa();
  }
  jumlahPulsa = 0;
  awalJendelaMs = sekarang;
}
if (statusGempa && (sekarang - waktuGetaranTerakhirMs >= DURASI_HOLD))
  terapkanKondisiAman(false);
```

### Contoh respons sistem

![Contoh respons sistem: pulsa sensor, hasil hitung per detik, dan status](docs/respons-sistem.png)

Pada detik 0–1 terdapat 5 pulsa (di bawah ambang, tidak terjadi apa-apa). Pada detik 1–2 terdapat 10 pulsa (melampaui ambang), sehingga alarm aktif di detik 2,0. Setelah getaran berhenti, alat kembali aman pada detik 5,0.

### Skenario pengujian

| No | Skenario | Perilaku sistem | Alarm |
|----|----------|-----------------|-------|
| 1 | Alat baru dinyalakan | LED hijau menyala, LCD "Aman" dan "Pulsa: 0", servo 0° | Tidak aktif |
| 2 | Ketukan atau getaran lemah (< 8 pulsa/detik) | Tidak ada alarm, LCD memperbarui jumlah pulsa | Tidak aktif |
| 3 | Getaran kuat (≥ 8 pulsa dalam 1 detik) | LED merah dan buzzer menyala, LCD "GEMPA TERDETEKSI", servo 90° | Aktif di akhir jendela 1 detik |
| 4 | Getaran berlanjut | Waktu getaran terakhir diperbarui sehingga alarm bertahan | Tetap aktif |
| 5 | Getaran berhenti | Setelah 3 detik: LED merah dan buzzer mati, LED hijau menyala, servo 0° | Mati setelah 3 detik |

Jumlah pulsa per detik dan status juga dikirim ke Serial Monitor (9600 baud) untuk memantau perilaku alat saat pengujian.

## Cara Menjalankan

**Dengan Arduino IDE:** pasang library *LiquidCrystal I2C* (Frank de Brabander), buka `src/main.cpp` sebagai sketch, pilih board Arduino Uno dan port yang sesuai, lalu Upload. Buka Serial Monitor pada 9600 baud.

**Dengan VS Code (PlatformIO + Wokwi):** buka folder proyek, jalankan Build (Ctrl+Alt+B), lalu buka `diagram.json` dan pilih `Wokwi: Start Simulator`. Pada simulasi, tombol biru menggantikan sensor getar.

Jika LCD kosong, putar potensiometer kontras pada modul I2C atau ganti alamat `0x27` menjadi `0x3F`.

## Struktur Repository

```
src/main.cpp        program Arduino
platformio.ini      pengaturan board dan library
diagram.json        rangkaian simulasi Wokwi
wokwi.toml          pengaturan simulator Wokwi
docs/               gambar dan laporan lengkap (docx)
```

## Kendala dan Pengembangan

Kendala yang perlu diperhatikan: penentuan ambang yang saling memengaruhi dengan potensiometer sensor, keterlambatan deteksi hingga 1 detik karena evaluasi per jendela, getaran servo yang dapat terbaca sensor bila menempel pada rangka yang sama, beban daya servo pada USB laptop (solusinya catu daya eksternal 5V), serta alamat LCD yang harus sesuai modul. Sensor SW-420 hanya menghasilkan pulsa dan tidak mengukur kekuatan getaran, sehingga alat ini belum setara dengan alat ukur gempa sebenarnya.

Pengembangan selanjutnya: mengganti sensor dengan modul percepatan seperti MPU6050, memakai jendela bergeser (*sliding window*) agar deteksi lebih cepat, serta memakai ESP32 untuk notifikasi ke ponsel, baterai cadangan, pencatatan riwayat kejadian, dan tombol manual untuk mematikan alarm.

## Referensi

- Arduino. *Arduino Language Reference*. https://www.arduino.cc/reference/en/
- Arduino. *Servo Library*. https://www.arduino.cc/reference/en/libraries/servo/
- Datasheet modul sensor getar SW-420 dan LCD 16x2 dengan modul I2C.

Laporan lengkap: [docs/Laporan_Final_Project_Pendeteksi_Gempa.docx](docs/Laporan_Final_Project_Pendeteksi_Gempa.docx)
