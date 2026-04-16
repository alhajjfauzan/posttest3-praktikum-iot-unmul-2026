# posttest3-praktikum-iot-unmul-2026
KELOMPOK 5 - A Cellia Auzia Nugraha 2309106005 Oktaria Indi Cahyani 2309106015 Al Hajj Fauzan 2309106019

Sebuah miniatur bendungan pintar memerlukan sistem pemantauan ketinggian air dan pengendalian pintu air secara otomatis maupun darurat dari jarak jauh. Sistem ini menggunakan Water Level Sensor untuk mendeteksi ketinggian air, Motor Servo sebagai aktuator penggerak pintu air, dan Buzzer sebagai alarm peringatan.

[Deskripsi Projek]
1. Atur logika otomatisasi ketinggian air dengan ketentuan sebagai berikut:
- Level Aman (Sensor <= 800): Pintu air tertutup (Servo 0°), Buzzer mati.
- Level Waspada (801 - 1500): Pintu air terbuka setengah (Servo 90°), Buzzer mati.
- Level Bahaya (> 1500): Pintu air terbuka penuh (Servo 180°), Buzzer menyala berkedip
2. Pada Kodular menampilkan nilai level air, status level (aman/waspada/bahaya), status buzzer, dan nilai servo.
3. Pada Kodular terdapat 2 button mode otomatis dan manual, dengan ketentuan:
- Otomatis: aktuator (servo dan buzzer) bekerja sesuai dengan syarat pada ketentuan nomor 1
- Manual: aktuator (servo dan buzzer) dapat dikontrol secara manual pada kodular
4. Buat tampilan semenarik mungkin.

Pembagian tugas:

Cellia : Mengoding bagian otomatis, membuat board schematic

Oktaria : Membuat logika blocks dalam Kodular, membuat tampilan aplikasi

Al Hajj : Merakit komponen, mengoding bagian manual

Pembuatan sistem ini menggunakan komponen:
- 1 Water Level Sensor
- 1 Buzzer
- 1 Servo SG90
- Jumper
- 1 microcontroller (ESP32 dengan Expansion 30 pin)
- 1 micro USB

Board Schematic:
<img width="1124" height="663" alt="image" src="https://github.com/user-attachments/assets/d28ee0f3-3ea7-4406-9f72-f37b55b43707" />
