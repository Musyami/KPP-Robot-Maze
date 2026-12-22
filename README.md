# Maze Solver - KPP Pelatdas Programming 2026

Program **C++** untuk menyelesaikan tiga maze pada tugas KPP Pelatdas Programming 2026. Robot menjalankan misi secara berurutan: berangkat dari **Start (S)**, mengambil **Flag (F)**, lalu menuju **Goal/Base (G)**.

Robot yang digunakan dalam penjelasan proyek ini diberi nama **Voyager**.

## Gambaran Proyek

Setiap maze disimpan dalam **array dua dimensi**. Program membaca isi peta untuk menemukan posisi `S`, `F`, dan `G`, kemudian mencari jalur yang aman tanpa melewati dinding (`#`) maupun ranjau (`X`).

Tiga file program dibuat terpisah sesuai ukuran dan tingkat maze:

| File | Ukuran Maze | Keterangan |
|---|---:|---|
| `Soal 1.cpp` | 7 × 7 | Maze soal pertama |
| `Soal 2.cpp` | 9 × 9 | Maze soal kedua |
| `Soal 3.cpp` | 11 × 11 | Maze soal ketiga |

## Simbol pada Maze

| Simbol | Arti |
|:---:|---|
| `#` | Dinding, tidak dapat dilewati |
| `.` | Jalur yang dapat dilewati |
| `S` | Start, posisi awal robot |
| `F` | Flag, bendera yang harus diambil |
| `G` | Goal/Base, tujuan akhir robot |
| `X` | Land mine, petak berbahaya yang tidak boleh diinjak |
| `R` | Penanda posisi robot saat visualisasi |

## Cara Kerja Program

### 1. Membaca peta dan menemukan posisi

Peta disimpan dalam array dua dimensi bernama `maze`. Fungsi `cariPosisi()` memeriksa isi array untuk menemukan koordinat `S`, `F`, dan `G`. Dengan begitu, koordinat titik penting tidak perlu ditulis secara manual di bagian pencarian jalur.

### 2. Memeriksa petak yang aman

Fungsi `bisaDilewati()` memastikan posisi tujuan:
- Masih berada di dalam batas maze.
- Bukan dinding (`#`).
- Bukan ranjau (`X`).

Robot hanya dapat bergerak satu petak ke arah **UP, DOWN, LEFT**, atau **RIGHT**.

### 3. Mencari jalur menggunakan BFS

Pencarian jalur menggunakan algoritma **Breadth-First Search (BFS)**. BFS memeriksa petak berdasarkan urutan antrean (*queue*) sehingga pada maze dengan biaya setiap langkah yang sama, jalur yang ditemukan merupakan jalur dengan jumlah langkah paling sedikit.

Program menjalankan pencarian dalam dua tahap:
1. Dari `S` menuju `F`.
2. Setelah bendera berhasil diambil, dari `F` menuju `G`.

Array `visited` digunakan agar petak tidak diproses berulang kali. Array `parentR`, `parentC`, dan `parentDir` menyimpan jejak posisi sebelumnya dan arah gerak. Setelah target ditemukan, program melakukan *backtracking* untuk menyusun kembali urutan arah dari titik awal ke tujuan.

### 4. Menampilkan hasil dan visualisasi

Program menyediakan beberapa mode tampilan melalui argumen command line:
- `--summary`: menampilkan ringkasan jalur, koordinat, status misi, dan total langkah.
- `--step-one`: menampilkan pergerakan satu per satu. Tekan **ENTER** untuk melanjutkan ke langkah berikutnya.
- `--summary-and-step`: menampilkan ringkasan sekaligus visualisasi seluruh langkah tanpa jeda.

Jika program dijalankan tanpa argumen, mode bawaan juga menampilkan ringkasan dan seluruh visualisasi langkah.

Pada visualisasi, posisi robot ditandai dengan huruf `R`, sedangkan simbol lain pada peta tetap ditampilkan.

## Hasil Pengujian

Ketiga program berhasil dikompilasi dan dijalankan menggunakan mode `--summary`. Hasil jalur dan jumlah langkah yang diperoleh:

| Soal | Jalur S → F | Langkah S → F | Langkah F → G | Total Langkah |
|---|---|---:|---:|---:|
| 1 | DOWN, DOWN, RIGHT, RIGHT, DOWN, DOWN, RIGHT | 7 | 4 | **11** |
| 2 | RIGHT, RIGHT, DOWN, DOWN, RIGHT, RIGHT, DOWN, DOWN, DOWN, RIGHT, RIGHT | 11 | 6 | **17** |
| 3 | RIGHT, RIGHT, DOWN, DOWN, RIGHT, RIGHT, DOWN, DOWN, RIGHT, RIGHT, DOWN, DOWN, DOWN, DOWN, RIGHT, RIGHT, UP | 17 | 9 | **26** |

Semua pengujian menghasilkan status `FLAG CAPTURED`, `BASE REACHED`, dan `MISSION COMPLETE`.

### Rincian jalur menuju Base

**Soal 1**
```text
UP, RIGHT, UP, UP
```

**Soal 2**
```text
LEFT, UP, UP, RIGHT, UP, UP
```

**Soal 3**
```text
DOWN, LEFT, LEFT, UP, UP, UP, UP, UP, UP
```

> Catatan: urutan jalur yang dipilih BFS dapat dipengaruhi urutan pemeriksaan tetangga dalam program, yaitu UP, DOWN, LEFT, lalu RIGHT. Jalur yang ditampilkan merupakan hasil eksekusi source code saat ini.

## Struktur File

```text
.
├── Soal 1.cpp
├── Soal 2.cpp
├── Soal 3.cpp
└── README.md
```

Jika nama file di repository berbeda, sesuaikan nama file pada perintah kompilasi di bawah.

## Cara Menjalankan

Pastikan compiler C++ seperti **g++** sudah terpasang.

### Windows (MinGW / g++)

Kompilasi masing-masing soal:

```bash
g++ "Soal 1.cpp" -o maze_soal1.exe
g++ "Soal 2.cpp" -o maze_soal2.exe
g++ "Soal 3.cpp" -o maze_soal3.exe
```

Jalankan program, misalnya untuk Soal 1:

```bash
maze_soal1.exe --summary
maze_soal1.exe --step-one
maze_soal1.exe --summary-and-step
```

Untuk Soal 2 dan Soal 3, ganti nama executable menjadi `maze_soal2.exe` atau `maze_soal3.exe`.

### Linux / macOS

Contoh kompilasi dan menjalankan Soal 1:

```bash
g++ "Soal 1.cpp" -o maze_soal1
./maze_soal1 --summary
```

Gunakan pola yang sama untuk file soal lainnya.

## Konsep Pemrograman yang Digunakan

- **Array 2D:** menyimpan representasi peta maze.
- **Array 1D:** menyimpan arah gerak, antrean koordinat, dan hasil jalur.
- **Function:** memisahkan proses pencarian posisi, validasi petak, pencarian jalur, pencetakan jalur, dan visualisasi.
- **Loop dan conditional:** memeriksa petak serta mengatur perpindahan robot.
- **Queue:** mendukung proses penelusuran BFS.
- **Backtracking:** menyusun kembali jalur dari target ke titik awal.
- **Command-line arguments:** memilih mode output program.

## Catatan Implementasi

Versi source code yang dikumpulkan menggunakan pendekatan **pemrograman prosedural dengan BFS**. Program sudah memiliki pencarian jalur otomatis dan visualisasi per langkah. Implementasi ini belum menggunakan struktur OOP (class/subclass) maupun algoritma A*; keduanya merupakan poin tambahan yang tercantum dalam instruksi tugas, bukan bagian dari implementasi saat ini.

---

**KPP Pelatdas Programming 2026**  
Maze Solver menggunakan C++
