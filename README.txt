APLIKASI PENGELOLAAN TUGAS PRAKTIKUM
Proyek bahasa C untuk Visual Studio Code

PERSIAPAN
1. Ekstrak ZIP ke folder yang bisa ditulis.
2. Pastikan GCC tersedia pada PATH. Cek di terminal: gcc --version.
   Pada Windows, GCC dapat berasal dari MinGW-w64.
3. Untuk debugging dengan F5, instal extension C/C++ Microsoft dan pastikan GDB
   tersedia di PATH (gdb --version). Debug bersifat opsional.
4. Buka folder ini dengan VS Code (File > Open Folder) atau buka
   Pengelolaan_Tugas.code-workspace.

MENJALANKAN PROGRAM
1. Buka menu Terminal > Run Task.
2. Pilih "Jalankan Program". Program akan dikompilasi lalu dijalankan di terminal.
3. Atau gunakan Terminal > New Terminal, lalu jalankan perintah berikut.
   Windows:
       gcc -std=c11 -Wall -Wextra -Wpedantic tugas.c -o tugas.exe
       .\tugas.exe
   Linux/macOS:
       gcc -std=c11 -Wall -Wextra -Wpedantic tugas.c -o tugas
       ./tugas

FITUR
- Tambah tugas, tandai selesai, lihat daftar/rekap, keluar.
- Estimasi dalam jam dan menit (0:30 = 30 menit, 1:15 = 1 jam 15 menit).
- Deadline DD/MM/YYYY, status terlambat/hari ini/belum jatuh tempo.
- Penyimpanan otomatis pada data_tugas.txt.
- Lima data contoh (tanggal dan estimasi contoh disediakan untuk demonstrasi).
- Data lama tanpa deadline tetap dapat dibaca, tetapi tidak dapat mengedit
  deadline lama melalui menu versi ini.

CATATAN
Kompilasi dan program C sudah diuji menggunakan GCC pada Linux. Konfigurasi
VS Code disediakan untuk Windows dan Linux/macOS, tetapi aplikasi VS Code dan
debugger GDB belum dijalankan langsung di lingkungan pengujian.
