#include <iostream>

using namespace std;

// 1. Konstanta Ukuran: Menentukan dimensi peta labirin (11 baris x 11 kolom)
const int ROWS = 11;
const int COLS = 11;

// 2. Array 2D Peta: Menyimpan labirin (#: dinding, .: jalan, S: start, F: flag/bendera, G: goal/base, X: ranjau)
char maze[ROWS][COLS] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', 'S', '.', '.', '#', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '.', '#', '.', '#', '#', '#', '.', '#'},
    {'#', '.', '#', '.', '.', '.', '#', 'G', '#', '.', '#'},
    {'#', '.', '.', '.', '#', '.', '#', '.', '#', '.', '#'},
    {'#', '#', '#', '.', '#', '.', '.', '.', '#', '.', '#'},
    {'#', '.', '.', '.', '#', '#', '#', '.', '#', '.', '#'},
    {'#', '.', '#', '.', '.', 'X', '.', '.', '#', '.', '#'},
    {'#', '.', '#', '.', '#', '#', '#', '.', '#', 'F', '#'},
    {'#', 'X', '.', '.', '.', '.', 'X', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// 3. Array 1D Vektor Arah: Menentukan perpindahan koordinat 4 arah (Atas, Bawah, Kiri, Kanan)
int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};
const char* dirNames[4] = {"UP", "DOWN", "LEFT", "RIGHT"};

// 4. Fungsi String Match: Membandingkan dua teks argumen command-line secara manual tanpa library string
bool samaTeks(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return (a[i] == b[i]);
}

// 5. Fungsi Pencari Simbol: Menemukan koordinat baris & kolom suatu simbol (S/F/G) lewat parameter reference (&)
void cariPosisi(char simbol, int &posR, int &posC) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == simbol) {
                posR = i;
                posC = j;
                return; // Berhenti ketika simbol sudah ditemukan
            }
        }
    }
}

// 6. Fungsi Validasi Petak: Mengecek apakah petak aman dilewati (dalam batas peta, bukan dinding '#', bukan ranjau 'X')
bool bisaDilewati(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        return false;
    }
    if (maze[r][c] == '#' || maze[r][c] == 'X') {
        return false;
    }
    return true;
}

// 7. Fungsi BFS Pathfinding: Mencari rute terpendek antar dua titik menggunakan antrean (queue) manual
int cariJalur(int startR, int startC, int targetR, int targetC, int hasilArah[]) {
    // Array penanda petak yang sudah dikunjungi agar tidak diperiksa berulang kali
    bool visited[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            visited[i][j] = false;
        }
    }

    // Array pencatat jejak untuk melacak rute balik (backtracking)
    int parentR[ROWS][COLS];
    int parentC[ROWS][COLS];
    int parentDir[ROWS][COLS];

    // Antrean manual berbasis array 1D
    int qRow[150];
    int qCol[150];
    int front = 0;
    int back = 0;

    // Memasukkan titik awal ke antrean
    qRow[back] = startR;
    qCol[back] = startC;
    back++;
    visited[startR][startC] = true;

    bool ketemu = false;

    // Loop pemrosesan antrean BFS
    while (front < back) {
        int curR = qRow[front];
        int curC = qCol[front];
        front++;

        // Jika sudah tiba di target, hentikan pencarian
        if (curR == targetR && curC == targetC) {
            ketemu = true;
            break;
        }

        // Cek 4 tetangga arah: UP, DOWN, LEFT, RIGHT
        for (int i = 0; i < 4; i++) {
            int nextR = curR + dr[i];
            int nextC = curC + dc[i];

            if (bisaDilewati(nextR, nextC) && !visited[nextR][nextC]) {
                visited[nextR][nextC] = true;
                parentR[nextR][nextC] = curR;
                parentC[nextR][nextC] = curC;
                parentDir[nextR][nextC] = i; // Simpan arah yang diambil

                qRow[back] = nextR;
                qCol[back] = nextC;
                back++;
            }
        }
    }

    if (!ketemu) return 0;

    // Backtracking: Menyusun urutan langkah dari titik target mundur ke titik awal
    int langkahSementara[150];
    int jumlahLangkah = 0;

    int r = targetR;
    int c = targetC;
    while (r != startR || c != startC) {
        int arah = parentDir[r][c];
        langkahSementara[jumlahLangkah] = arah;
        jumlahLangkah++;

        int prevR = parentR[r][c];
        int prevC = parentC[r][c];
        r = prevR;
        c = prevC;
    }

    // Membalik urutan arah agar menjadi dari titik awal menuju target
    for (int i = 0; i < jumlahLangkah; i++) {
        hasilArah[i] = langkahSementara[jumlahLangkah - 1 - i];
    }

    return jumlahLangkah;
}

// 8. Fungsi Cetak Jalur: Menampilkan daftar arah pergerakan dalam bentuk teks terpisah koma
void cetakJalur(int jalur[], int jumlahLangkah) {
    for (int i = 0; i < jumlahLangkah; i++) {
        cout << dirNames[jalur[i]];
        if (i < jumlahLangkah - 1) {
            cout << ", ";
        }
    }
    cout << "\n";
}

// 9. Fungsi Visualisasi Peta: Menampilkan isi labirin dengan posisi robot ditandai huruf 'R'
void cetakPetaDenganRobot(int robotR, int robotC) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == robotR && j == robotC) {
                cout << "R ";
            } else {
                cout << maze[i][j] << " ";
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

int main(int argc, char* argv[]) {
    // Pengaturan mode tampilan berdasarkan argumen CLI
    bool modeSummary = false;
    bool modeVisual = false;
    bool modeInteraktif = false;

    if (argc > 1) {
        if (samaTeks(argv[1], "--summary")) {
            modeSummary = true;
            modeVisual = false;
        } else if (samaTeks(argv[1], "--step-one")) {
            modeSummary = false;
            modeVisual = true;
            modeInteraktif = true;
        } else if (samaTeks(argv[1], "--summary-and-step")) {
            modeSummary = true;
            modeVisual = true;
            modeInteraktif = false;
        } else {
            cout << "[!] Perintah tidak dikenali: " << argv[1] << "\n";
            cout << "Gunakan salah satu dari 3 perintah berikut:\n";
            cout << "  1. .\\maze_soal3.exe --summary\n";
            cout << "  2. .\\maze_soal3.exe --step-one\n";
            cout << "  3. .\\maze_soal3.exe --summary-and-step\n";
            return 0;
        }
    } else {
        // Mode bawaan jika tanpa argumen: tampilkan ringkasan dan seluruh langkah
        modeSummary = true;
        modeVisual = true;
        modeInteraktif = false;
    }

    int startR, startC;
    int flagR, flagC;
    int goalR, goalC;

    // Bagian 1: Menemukan posisi S (Start), F (Flag), dan G (Goal) pada array peta
    cariPosisi('S', startR, startC);
    cariPosisi('F', flagR, flagC);
    cariPosisi('G', goalR, goalC);

    // Bagian 2: Mencari jalur optimal dari S menuju F (mengambil bendera)
    int jalurKeBendera[150];
    int langkahKeBendera = cariJalur(startR, startC, flagR, flagC, jalurKeBendera);

    // Bagian 3: Mencari jalur optimal dari F menuju G (kembali ke markas/base)
    int jalurKeBase[150];
    int langkahKeBase = cariJalur(flagR, flagC, goalR, goalC, jalurKeBase);

    // Bagian 4: Menampilkan ringkasan misi (Summary Output)
    if (modeSummary) {
        cout << "MAP LOADED     : " << ROWS << " x " << COLS << "\n";
        cout << "START POSITION : (" << startR << "," << startC << ")\n";

        cout << "PATH TO FLAG   : ";
        cetakJalur(jalurKeBendera, langkahKeBendera);
        cout << "FLAG CAPTURED  : (" << flagR << "," << flagC << ")\n";

        cout << "PATH TO BASE   : ";
        cetakJalur(jalurKeBase, langkahKeBase);
        cout << "BASE REACHED   : (" << goalR << "," << goalC << ")\n";

        cout << "MISSION COMPLETE\n";
        cout << "TOTAL MOVES    : " << (langkahKeBendera + langkahKeBase) << "\n\n";
    }

    // Bagian 5: Menampilkan visualisasi langkah robot bergerak pada peta
    if (modeVisual) {
        int curR = startR;
        int curC = startC;
        int step = 0;

        // Fase 1: Pergerakan dari S menuju F
        for (int i = 0; i < langkahKeBendera; i++) {
            step++;
            int arah = jalurKeBendera[i];
            curR = curR + dr[arah];
            curC = curC + dc[arah];

            cout << "STEP " << step << " - MOVE " << dirNames[arah] << " - POSITION (" << curR << "," << curC << ")\n";
            cetakPetaDenganRobot(curR, curC);

            if (modeInteraktif) {
                cout << ">> Tekan [ENTER] untuk melangkah...";
                cin.get();
            }
        }

        // Fase 2: Pergerakan dari F menuju G
        for (int i = 0; i < langkahKeBase; i++) {
            step++;
            int arah = jalurKeBase[i];
            curR = curR + dr[arah];
            curC = curC + dc[arah];

            cout << "STEP " << step << " - MOVE " << dirNames[arah] << " - POSITION (" << curR << "," << curC << ")\n";
            cetakPetaDenganRobot(curR, curC);

            if (modeInteraktif && i < langkahKeBase - 1) {
                cout << ">> Tekan [ENTER] untuk melangkah...";
                cin.get();
            }
        }
    }

    return 0;
}
