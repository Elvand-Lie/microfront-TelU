// Library standar untuk input/output, string, pemformatan, angka acak, dan pemulihan input.
#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <limits>
// Hanya sertakan Windows API saat dikompilasi di Windows.
#ifdef _WIN32
#include <windows.h>
#endif
#include "mll.h"

using namespace std;

// Inisialisasi MLL kosong. Belum ada node parent yang dialokasikan.
void createList(List &L) {
    L.first = nullptr;
}

// Alokasikan node parent baru dan inisialisasi tanpa penerus (next) maupun child.
adrParent createParent(infotypeParent x) {
    adrParent P = new elmParent;
    P->info = x;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

// Cari parent di parent list berdasarkan ID negara. Kembalikan alamatnya, atau nullptr jika tidak ditemukan.
adrParent findParent(List L, int id) {
    adrParent P = L.first;
    // Terus maju sampai ID cocok atau mencapai akhir list. Operator && melakukan short-circuit jika P == nullptr.
    while (P != nullptr && P->info.id != id) {
        P = P->next;
    }
    return P;
}

// Insert last pada parent list. Diasumsikan P adalah node baru atau node yang sudah dilepas dengan benar.
bool insertParent(List &L, adrParent P) {
    if (P == nullptr) {
        return false;
    }

    // Jika list kosong, P menjadi parent pertama.
    if (L.first == nullptr) {
        L.first = P;
    } else {
        // Jika tidak kosong, cari parent terakhir lalu sambungkan ke P.
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

// Cari dan hapus satu negara beserta seluruh wilayah yang dimilikinya.
bool deleteParent(List &L, int id) {
    adrParent P = L.first;
    adrParent prev = nullptr;
    // P mencari target; prev mengikuti satu node di belakang P.
    while (P != nullptr && P->info.id != id) {
        prev = P;
        P = P->next;
    }
    // Parent yang cocok tidak ditemukan, sehingga tidak ada yang dihapus.
    if (P == nullptr) {
        return false;
    }
    // Delete first: geser head ke depan. Ini juga menangani kasus list berisi satu parent.
    if (P == L.first) {
        L.first = P->next;
    } else {
        // Delete middle atau last: lewati P. Untuk node terakhir, P->next bernilai nullptr.
        prev->next = P->next;
    }
    // Hapus child pertama berulang kali sampai P tidak lagi memiliki wilayah.
    while (P->firstChild != nullptr) {
        adrChild C = P->firstChild;
        // Simpan akses ke sisa child list sebelum mendealokasi child saat ini.
        P->firstChild = C->next;
        delete C;
    }
    // Semua child sudah didealokasi, sehingga node parent sendiri bisa didealokasi.
    delete P;
    return true;
}

// Hitung jumlah wilayah yang dimiliki suatu negara. Parent nullptr memiliki nol child.
int countChildren(adrParent P) {
    int count = 0;
    if (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            count++;
            C = C->next;
        }
    }
    return count;
}

// Telusuri dan tampilkan semua node parent beserta resource dan jumlah wilayahnya.
void printParent(List L) {
    if (L.first == nullptr) {
        cout << "No nations.\n";
    }
    adrParent P = L.first;
    while (P != nullptr) {
        // Ekspresi ternary mencetak "yes" jika ai bernilai true, atau "no" jika false.
        cout << P->info.id << " [" << P->info.symbol << "] " << P->info.name
             << " | Resources: " << P->info.resources << " | AI: "
             << (P->info.ai ? "yes" : "no") << " | Territories: " << countChildren(P) << '\n';
        P = P->next;
    }
}

// Alokasikan satu node wilayah. Pointer next awalnya diset ke nullptr.
adrChild createChild(infotypeChild x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = nullptr;
    return C;
}

// Cari ID wilayah di setiap negara beserta seluruh child-nya.
adrChild findChild(List L, int id, adrParent &owner) {
    // Parameter owner dikirim by reference, jadi mengubahnya di sini ikut memperbarui pointer pemanggil.
    owner = L.first;
    while (owner != nullptr) {
        // Telusuri child list milik negara saat ini dari awal.
        adrChild C = owner->firstChild;
        while (C != nullptr) {
            if (C->info.id == id) {
                // Kembalikan alamat child. owner tetap menunjuk ke negara pemilik child ini.
                return C;
            }
            C = C->next;
        }
        // Tidak ada child yang cocok di bawah parent ini. Lanjut ke negara berikutnya.
        owner = owner->next;
    }
    // Wilayah tidak ditemukan di seluruh MLL. owner sekarang juga bernilai nullptr.
    return nullptr;
}

// Insert last pada child list milik parent. Parameter List & dipertahankan demi kompatibilitas meski tidak dipakai di sini.
bool insertChild(List &, adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) {
        return false;
    }

    // Jika child list kosong: jadikan C sebagai child pertama.
    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        // Jika child list tidak kosong: telusuri sampai child terakhir lalu tambahkan C.
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
    return true;
}

// Lepaskan satu wilayah dari parent-nya tanpa mendealokasi node. Dipakai untuk penaklukan dan penghapusan.
adrChild detachChild(adrParent P, int id) {
    if (P == nullptr) {
        return nullptr;
    }
    adrChild C = P->firstChild;
    adrChild prev = nullptr;
    // Cari child berdasarkan ID sambil mencatat node sebelumnya (prev).
    while (C != nullptr && C->info.id != id) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        return nullptr;
    }
    // Jika child berada di awal, geser firstChild ke depan; jika tidak, lewati child menggunakan prev.
    if (C == P->firstChild) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    // Putuskan C dari penerus lamanya. C masih teralokasi dan bisa disisipkan ke parent lain.
    C->next = nullptr;
    return C;
}

// Berbeda dengan detachChild, operasi ini mendealokasi wilayah yang dilepas secara permanen.
bool deleteChild(List &, adrParent P, int id) {
    adrChild C = detachChild(P, id);
    if (C == nullptr) {
        return false;
    }
    delete C;
    return true;
}

// Tampilkan seluruh wilayah milik satu negara. P sudah berupa alamat parent, bukan ID.
void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Nation not found.\n";
        return;
    }
    if (P->firstChild == nullptr) {
        cout << "  No territories.\n";
    }
    adrChild C = P->firstChild;
    while (C != nullptr) {
        cout << "  " << C->info.id << " " << C->info.name << " | Armies: " << C->info.armies << '\n';
        C = C->next;
    }
}

// Telusuri semua parent dan panggil printChild untuk tiap parent guna menampilkan seluruh MLL.
void printAll(List L) {
    if (L.first == nullptr) {
        cout << "No nations.\n";
    }
    adrParent P = L.first;
    while (P != nullptr) {
        cout << P->info.id << " [" << P->info.symbol << "] " << P->info.name
             << " | Resources: " << P->info.resources << " | AI: "
             << (P->info.ai ? "yes" : "no") << '\n';
        printChild(P);
        P = P->next;
    }
}

// Pindahkan kepemilikan wilayah yang sudah ada. Di sini from dan to adalah ID negara, bukan ID wilayah.
bool transferTerritory(List &L, int id, int from, int to) {
    adrParent source = findParent(L, from);
    adrParent destination = findParent(L, to);

    // Kedua negara harus ada dan tidak boleh sama.
    if (source == nullptr || destination == nullptr) {
        return false;
    }
    if (source == destination) {
        return false;
    }

    // Lepaskan child dari pemilik lama sambil mempertahankan node yang sudah dialokasikan.
    adrChild C = detachChild(source, id);
    if (C == nullptr) {
        return false;
    }

    // Tambahkan child yang sudah dilepas ke pemilik baru. Transfer tidak memerlukan new maupun delete.
    return insertChild(L, destination, C);
}

// Dealokasi seluruh MLL dengan berulang kali menghapus parent pertama beserta semua child-nya.
void clearList(List &L) {
    while (L.first != nullptr) {
        deleteParent(L, L.first->info.id);
    }
}

// Peta tetap memiliki 60 sel: 29 wilayah dan 31 sel laut. Kepemilikan disimpan di MLL, bukan di array ini.
const int ROWS = 5;
const int COLS = 12;
const int TERRITORIES = 29;
const int board[ROWS][COLS] = {
    {0,1,2,3,0,0,4,5,6,7,0,0},
    {8,9,10,11,0,0,12,13,14,15,16,0},
    {0,17,18,19,0,0,20,21,22,23,0,0},
    {0,0,24,25,0,0,0,26,27,0,0,0},
    {0,0,28,0,0,0,0,0,29,0,0,0}
};
// ID wilayah dimulai dari 1, sedangkan indeks array dimulai dari 0. Gunakan names[id - 1].
const string names[TERRITORIES] = {
    "Northern Coast", "Boreal Ridge", "Ice Strait", "Nordic Reach", "Siberian Plain",
    "Far East", "Pacific Gate", "Western Coast", "Great Plains", "Eastmarch",
    "Atlantic Port", "Western Europe", "Central Europe", "High Steppe", "Riverlands",
    "Southern Isles", "Sun Coast", "Amazon Basin", "Isthmus", "Sahara",
    "Nile Delta", "Arabian Coast", "Indochina", "Andean Range", "Pampas",
    "Congo Basin", "East Africa", "Patagonia", "Austral Lands"
};
// Setiap pasangan mendefinisikan jalur dua arah, meskipun kedua wilayah tidak berbatasan darat.
const int seaRoutes[5][2] = {{11,12},{19,20},{25,26},{7,16},{23,29}};

// Periksa apakah dua ID wilayah terhubung langsung lewat darat atau rute laut.
bool adjacent(int a, int b) {
    // Tolak sel laut, ID di luar jangkauan, serta perpindahan dari suatu wilayah ke dirinya sendiri.
    if (a < 1 || a > TERRITORIES || b < 1 || b > TERRITORIES || a == b) {
        return false;
    }
    // Simpan posisi baris dan kolom masing-masing wilayah setelah mencari di papan 2D.
    int rowA = 0, colA = 0;
    int rowB = 0, colB = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == a) {
                rowA = r;
                colA = c;
            }
            if (board[r][c] == b) {
                rowB = r;
                colB = c;
            }
        }
    }
    // Manhattan distance: mengizinkan pergerakan horizontal dan vertikal, tetapi bukan diagonal.
    // Jika ingin mengizinkan gerakan diagonal, gunakan: abs(rowA - rowB) <= 1 && abs(colA - colB) <= 1
    if (abs(rowA - rowB) + abs(colA - colB) == 1) {
        return true;
    }
    // Periksa lima rute laut. Uji kedua arah karena rute laut bersifat dua arah.
    for (int i = 0; i < 5; i++) {
        int from = seaRoutes[i][0];
        int to = seaRoutes[i][1];

        if (from == a && to == b) {
            return true;
        }
        if (from == b && to == a) {
            return true;
        }
    }

    // Tidak ditemukan perbatasan darat maupun rute laut.
    return false;
}

// Isi MLL kosong dengan data dunia permainan yang sebenarnya.
void initializeGame(List &L) {
    // Random seed tetap: memulai ulang pada implementasi C++ yang sama akan menghasilkan urutan acak yang sama.
    srand(2026);
    /*
     * Catatan CS:
     *   rand() tidak benar-benar acak; ini rumus matematika dengan variabel state tersembunyi.
     *   srand(2026) mengatur state awal tersebut ke 2026.
     *   Setiap pemanggilan rand() mengacak state, memperbaruinya, lalu mengembalikan angka berikutnya.
     *   Seed awal yang sama = urutan acak yang sama di tiap eksekusi (bagus untuk pengujian/debugging).
     */

    // Buat empat negara terlebih dahulu. Memakai ulang variabel P tidak menimpa node sebelumnya di dalam list.
    adrParent P;
    P = createParent({0,"Azure Union",'A',45,false});
    insertParent(L, P);
    P = createParent({1,"Crimson Pact",'C',45,true});
    insertParent(L, P);
    P = createParent({2,"Verdant League",'V',45,true});
    insertParent(L, P);
    P = createParent({3,"Neutral",'N',0,false});
    insertParent(L, P);

    // Telusuri papan tetap untuk membuat satu child bagi setiap sel bernilai bukan nol.
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int id = board[r][c];
            if (id == 0) {
                // Laut memiliki ID 0, jadi lewati sisa iterasi ini dan jangan buat child.
                continue;
            }

            /*
             * Pembagian wilayah berdasarkan (r, c) (* = diubah menjadi Neutral):
             *
             *   r\c   0   1   2   3  |  4   5   6   7   8   9  10  11
             *   r=0   .   1   2   3  |  .   .   4   5   6   7   .   .   <- Crimson (r <= 1)
             *   r=1   8   9  10  11* |  .   .  12  13  14  15  16   .
             *                        +-------------------------------
             *   r=2   .  17  18  19* |  .   .  20  21  22  23*  .   .   <- Verdant (r >= 2)
             *   r=3   .   .  24  25* |  .   .   .  26  27   .   .   .
             *   r=4   .   .  28   .  |  .   .   .   .  29*  .   .   .
             *        <--- Azure ---->  <------- Timur (c >= 4) ----->
             */
            int nation = 0;
            if (c >= 4) {
                if (r <= 1) {
                    nation = 1;
                } else {
                    nation = 2;
                }
            }
            // Ubah titik jalur strategis (chokepoint) dan pulau penting menjadi Neutral (ID 3) tanpa melihat region.
            if (id == 11 || id == 19 || id == 23 || id == 25 || id == 29) {
                nation = 3;
            }

            // Negara aktif mulai dengan 5-10 pasukan per wilayah; wilayah Neutral mulai lebih lemah (2-4).
            int armies = 5 + rand() % 6;
            if (nation == 3) {
                armies = 2 + rand() % 3;
            }

            /*
             * Contoh konkret (untuk r=1, c=2 -> id=10, nation=0, armies=8):
             *   adrParent owner = findParent(L, 0);                  // Azure Union
             *   adrChild C = createChild({10, "Eastmarch", 8});
             *   insertChild(L, owner, C);
             */
            adrParent owner = findParent(L, nation);
            adrChild C = createChild({id, names[id - 1], armies});
            insertChild(L, owner, C);
        }
    }
}

// Buat contoh MLL terpisah untuk mendemonstrasikan seluruh operasi wajib ADT.
void initializeLab(List &L) {
    /*
     * Struktur MLL yang dihasilkan (semua wilayah mulai dengan 5 pasukan):
     *
     *   L.first
     *     |
     *     v
     *   [1: Azure   | res:30 | AI:no ] --> [1: Northern Coast (5)] -> [2: Boreal Ridge (5)] -> [3: Ice Strait (5)] -> nullptr
     *     |
     *     v
     *   [2: Crimson | res:30 | AI:yes] --> [4: Nordic Reach (5)] -> [5: Siberian Plain (5)] -> nullptr
     *     |
     *     v
     *   [3: Verdant | res:30 | AI:yes] --> nullptr  (sengaja kosong untuk pengujian edge-case)
     *     |
     *     v
     *   nullptr
     */
    adrParent P;
    P = createParent({1,"Azure",'A',30,false});
    insertParent(L, P);
    P = createParent({2,"Crimson",'C',30,true});
    insertParent(L, P);
    P = createParent({3,"Verdant",'V',30,true});
    insertParent(L, P);

    // Berbeda dari game utama, setiap wilayah mendapat tepat 5 pasukan. Verdant tidak mendapat wilayah.
    for (int i = 1; i <= 5; i++) {
        // Wilayah 1-3 milik parent 1; wilayah 4-5 milik parent 2.
        int parent = 1;
        if (i > 3) {
            parent = 2;
        }

        adrParent owner = findParent(L, parent);
        adrChild C = createChild({i, names[i - 1], 5});
        insertChild(L, owner, C);
    }
}

// Aktifkan warna terminal di Windows (Linux/macOS sudah mendukungnya secara bawaan).
void enableColor() {
#ifdef _WIN32
    /*
     * Catatan CS:
     *   - #ifdef _WIN32: Hanya mengompilasi blok ini di Windows; diabaikan di Linux/macOS.
     *   - mode | FLAG: Mengaktifkan pengaturan warna tanpa menghapus pengaturan konsol yang sudah ada.
     *   - Tanpa ini, Windows bisa mencetak teks mentah seperti "\033[44;97m" alih-alih warna.
     */
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); // Ambil handle output konsol.
    DWORD mode = 0;                             // Menyimpan pengaturan konsol saat ini.
    if (GetConsoleMode(h, &mode)) {             // Baca pengaturan konsol saat ini ke variabel mode.
        // Tambahkan dukungan warna ANSI ke pengaturan konsol yang sudah ada.
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

// Kembalikan string warna ANSI berdasarkan ID negara. Kode 97 berarti teks putih terang.
string nationColor(int id) {
    if (id == 0) {
        return "\033[44;97m"; // biru
    }
    if (id == 1) {
        return "\033[41;97m"; // merah
    }
    if (id == 2) {
        return "\033[42;97m"; // hijau
    }
    return "\033[100;97m"; // abu-abu
}

// Tampilkan geografi dari board serta kepemilikan/pasukan terkini dari MLL.
void drawMap(List L, int tick, bool color) {
    cout << "\nMICROFRONT | TICK " << tick << "\nTile: owner / ID : armies\n\n";
    // Loop luar mencetak baris; loop dalam mencetak satu sel per iterasi tanpa pindah baris.
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int id = board[r][c];
            if (id == 0) {
                // Laut: empat spasi, satu titik, dan lima spasi. Setiap sel menempati lebar 10 karakter.
                cout << "    .     ";
            } else {
                // findChild mengembalikan alamat wilayah di C dan pemilik aslinya melalui parameter reference P.
                adrParent P;
                adrChild C = findChild(L, id, P);
                if (C == nullptr) {
                    // ID peta bukan nol tidak ditemukan di MLL. Cetak tanda tanya agar tidak melakukan dereference nullptr.
                    cout << "    ?     ";
                } else {
                    if (color) {
                        // Terapkan warna latar pemilik wilayah saat ini jika mode warna aktif.
                        cout << nationColor(P->info.id);
                    }
                    // Cetak simbol, spasi, ID dua digit, dan titik dua. Contohnya: "A 03:".
                    cout << P->info.symbol << ' ' << setfill('0') << setw(2) << id << ':';
                    // Batasi tampilan pasukan menjadi 999+ agar lebar semua sel tetap seragam. Jumlah pasukan asli tidak berubah.
                    if (C->info.armies > 999) {
                        cout << "999+";
                    } else {
                        // setw(3) mencetak minimal tiga digit; setfill('0') masih aktif, sehingga 8 ditampilkan sebagai 008.
                        cout << setw(3) << C->info.armies << ' ';
                    }
                    // Kembalikan padding spasi normal untuk pemformatan angka berikutnya.
                    cout << setfill(' ');
                    if (color) {
                        // Kode ANSI 0 mengembalikan format terminal ke warna bawaan, bukan abu-abu netral.
                        cout << "\033[0m";
                    }
                    // Cetak pemisah tanpa warna setelah reset latar belakang. Total lebar sel = 10.
                    cout << ' ';
                }
            }
        }
        // Semua kolom pada baris ini selesai dicetak. Mulai baris berikutnya dengan satu baris kosong pemisah.
        cout << "\n\n";
    }
    // Cetak pengingat rute laut dan statistik negara terkini di bawah peta.
    cout << "Sea routes: 11-12, 19-20, 25-26, 7-16, 23-29\n";
    printParent(L);
}

// Cari satu wilayah lalu tampilkan nama, pemilik, jumlah pasukan, dan wilayah yang terhubung langsung.
void inspectTerritory(List L, int id) {
    adrParent P;
    adrChild C = findChild(L, id, P);
    if (C == nullptr) {
        cout << "Territory not found.\n";
        return;
    }
    cout << C->info.name << " | Owner: " << P->info.name << " | Armies: " << C->info.armies << "\nBorders: ";
    // Uji setiap ID wilayah sebagai tujuan dan cetak hanya yang bertetangga dengan wilayah ini.
    for (int i = 1; i <= TERRITORIES; i++) {
        if (adjacent(id, i)) {
            cout << i << ' ';
        }
    }
    cout << '\n';
}

// Rekrut pasukan di wilayah milik sendiri. Setiap 1 pasukan memerlukan 2 resource.
bool recruit(List &L, int nation, int id, int amount) {
    adrParent P;
    adrChild C = findChild(L, id, P);
    if (C == nullptr) {
        return false;
    }
    // Negara yang meminta harus sama dengan pemilik asli yang dikembalikan oleh findChild.
    if (P->info.id != nation) {
        return false;
    }
    // Izinkan perekrutan 1-50 pasukan per perintah.
    if (amount < 1 || amount > 50) {
        return false;
    }

    // Hitung total biaya dan tolak perekrutan jika resource negara tidak mencukupi.
    int cost = amount * 2;
    if (P->info.resources < cost) {
        return false;
    }
    // Kurangi resource pada parent dan tambahkan pasukan yang dibeli ke child.
    P->info.resources -= cost;
    C->info.armies += amount;
    return true;
}

// Pindahkan pasukan antarwilayah milik sendiri yang bertetangga. Tidak mengubah kepemilikan.
bool moveArmies(List &L, int nation, int from, int to, int amount) {
    adrParent P;
    adrParent Q;
    // A dan B adalah child asal dan tujuan; P dan Q menerima pemilik asli masing-masing.
    adrChild A = findChild(L, from, P);
    adrChild B = findChild(L, to, Q);
    if (A == nullptr || B == nullptr) {
        return false;
    }
    // Kedua wilayah harus milik parent yang sama, dan parent tersebut harus negara yang meminta.
    if (P != Q || P->info.id != nation) {
        return false;
    }
    // Kedua wilayah harus memiliki koneksi darat atau rute laut secara langsung.
    if (!adjacent(from, to)) {
        return false;
    }
    // Kirim minimal 1 pasukan, tetapi sisakan minimal 1 pasukan di wilayah asal.
    if (amount < 1 || amount >= A->info.armies) {
        return false;
    }
    // Hanya jumlah pasukan yang berubah. Tidak ada node linked list yang dipindahkan.
    A->info.armies -= amount;
    B->info.armies += amount;
    return true;
}

// Hasilkan lemparan dadu untuk pertempuran lalu urutkan dari terbesar ke terkecil.
void rollDice(int dice[], int count) {
    // rand() % 6 menghasilkan 0-5. Tambah 1 untuk mensimulasikan dadu enam sisi (1-6).
    for (int i = 0; i < count; i++) {
        dice[i] = 1 + rand() % 6;
    }
    // Exchange sort menurun (descending): bandingkan tiap elemen dengan elemen setelahnya dan tukar jika lebih besar.
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (dice[j] > dice[i]) {
                int temp = dice[i];
                dice[i] = dice[j];
                dice[j] = temp;
            }
        }
    }
}

// Jalankan pertempuran. nation = ID negara penyerang; from/to = ID wilayah; amount = jumlah pasukan yang dikirim.
bool attack(List &L, int nation, int from, int to, int amount) {
    adrParent P;
    adrParent Q;
    // A/B adalah alamat wilayah asal/target. P/Q adalah pemiliknya saat ini.
    adrChild A = findChild(L, from, P);
    adrChild B = findChild(L, to, Q);
    // Tolak jika salah satu wilayah tidak ditemukan.
    if (A == nullptr || B == nullptr) {
        return false;
    }

    // Tolak jika wilayah asal bukan milik negara penyerang, atau jika menyerang wilayah sendiri (P == Q).
    if (P == Q || P->info.id != nation) {
        return false;
    }
    // Tolak jika wilayah asal dan target tidak berbatasan darat maupun terhubung rute laut.
    if (!adjacent(from, to)) {
        return false;
    }
    // Tidak boleh mengirim 0 pasukan atau mengosongkan wilayah asal. Minimal 1 pasukan harus tertinggal.
    if (amount < 1 || amount >= A->info.armies) {
        return false;
    }

    // Gunakan variabel lokal untuk melacak jumlah penyerang dan bertahan yang tersisa selama pertempuran.
    int attacker = amount;
    int defender = B->info.armies;
    // Simpan jumlah pasukan bertahan awal untuk menghitung korban di akhir pertempuran.
    int initialDefense = defender;
    // Kurangi pasukan yang dikirim dari wilayah asal. Sisanya tetap berjaga sebagai garnisun.
    A->info.armies -= amount;

    // Ulangi pertempuran hingga maksimal 16 ronde (maks 32 total korban), berhenti lebih awal jika salah satu pihak habis.
    for (int round = 0; round < 16 && attacker > 0 && defender > 0; round++) {
        // ad dan dd adalah jumlah dadu yang dilempar, BUKAN jumlah pasukan.
        int ad = attacker;
        int dd = defender;
        // Penyerang melempar maksimal 3 dadu; pihak bertahan maksimal 2 dadu.
        if (ad > 3) {
            ad = 3;
        }
        if (dd > 2) {
            dd = 2;
        }
        // Buat array dengan ukuran maksimal dadu untuk masing-masing pihak.
        int attackDice[3];
        int defendDice[2];
        // Acak dan urutkan hanya sebanyak ad dadu penyerang dan dd dadu bertahan.
        rollDice(attackDice, ad);
        rollDice(defendDice, dd);

        /*
         * Kedua array dadu sudah terurut dari terbesar ke terkecil. Pasangkan (0 vs 0, 1 vs 1)
         * sampai salah satu pihak kehabisan dadu atau pasukan.
         *
         * Contoh: attackDice = [6, 4, 2] (ad=3), defendDice = [5, 4] (dd=2)
         *   i=0: 6 > 5 -> defender-- (penyerang menang)
         *   i=1: 4 > 4 -> false, seri menguntungkan pihak bertahan -> attacker--
         *   i=2: berhenti (i < dd bernilai false; dadu 2 milik penyerang diabaikan)
         */
        for (int i = 0; i < ad && i < dd && attacker > 0 && defender > 0; i++) {
            if (attackDice[i] > defendDice[i]) {
                defender--; // Dadu penyerang lebih tinggi -> pihak bertahan kehilangan 1 pasukan.
            } else {
                attacker--; // Dadu bertahan lebih tinggi atau seri -> penyerang kehilangan 1 pasukan.
            }
        }
    }

    // Penaklukan berhasil hanya jika seluruh pasukan bertahan habis.
    if (defender == 0) {
        // Pindahkan wilayah ber-ID 'to' dari pemilik lama Q ke pemilik baru P. Ini mengubah relasi di MLL.
        if (!transferTerritory(L, to, Q->info.id, P->info.id)) {
            // Jika transfer gagal, batalkan pertempuran dan kembalikan seluruh pasukan yang dikirim ke A.
            A->info.armies += amount;
            return false;
        }
        // B tetap menunjuk ke node yang sama setelah transfer. Garnisun barunya adalah sisa pasukan penyerang.
        B->info.armies = attacker;
        cout << P->info.name << " captures " << B->info.name << " from " << Q->info.name;
    } else {
        // Gagal menaklukkan: kembalikan sisa penyerang ke A dan biarkan sisa pasukan bertahan di B.
        A->info.armies += attacker;
        B->info.armies = defender;
        cout << P->info.name << " attacks " << B->info.name << " but is repelled";
    }
    // Korban = pasukan awal yang terlibat dikurangi yang tersisa. Angka pertama korban penyerang, kedua korban bertahan.
    cout << " (losses " << amount - attacker << '/' << initialDefense - defender << ").\n";
    // True berarti serangan valid dan dieksekusi, bukan berarti penyerang pasti menang.
    return true;
}

// Pencarian target AI. Memindai semua perbatasan negara P dan mengembalikan pasangan (from, to) terbaik
// melalui parameter reference (sehingga perubahan di sini memperbarui variabel pemanggil).
// Mengembalikan (-1, -1) jika tidak ada target yang valid.
void bestAttack(List L, adrParent P, bool requireAdvantage, int &from, int &to) {
    /*
     * Cara AI memberi skor pada setiap kandidat serangan:
     *   score = (2 * available) - (3 * defender) + (4 jika Neutral)
     *
     * Contoh (AI punya 8 pasukan -> 7 tersedia untuk menyerang):
     *   Target A (Musuh, 5 pasukan):   2*7 - 3*5     = 14 - 15     = -1
     *   Target B (Neutral, 4 pasukan): 2*7 - 3*4 + 4 = 14 - 12 + 4 = +6  <-- AI memilih B
     *
     * Catatan: Ini hanyalah heuristic sederhana, bukan probabilitas menang sesungguhnya.
     */
    int best = 0;
    from = -1;
    to = -1;

    // Loop luar: telusuri setiap wilayah yang dimiliki negara P.
    adrChild C = P->firstChild;
    while (C != nullptr) {
        // Loop dalam: uji setiap ID wilayah di peta sebagai kandidat target.
        for (int id = 1; id <= TERRITORIES; id++) {
            // Lewati target yang tidak berbatasan darat maupun terhubung rute laut dengan C.
            if (!adjacent(C->info.id, id)) {
                continue;
            }

            // Cari wilayah target D beserta pemiliknya saat ini Q di dalam MLL.
            adrParent Q;
            adrChild D = findChild(L, id, Q);
            // Lewati wilayah yang tidak ditemukan, serta wilayah milik sendiri (Q == P membandingkan pointer negara).
            if (D == nullptr || Q == P) {
                continue;
            }

            // Satu pasukan wajib tinggal sebagai garnisun, jadi hanya (armies - 1) yang bisa berangkat menyerang.
            int available = C->info.armies - 1;

            // Saat menyerang (requireAdvantage == true), hindari pertarungan berisiko:
            // syaratkan minimal 3 penyerang DAN jumlah penyerang lebih banyak dari bertahan.
            if (requireAdvantage) {
                if (available < 3 || available <= D->info.armies) {
                    continue;
                }
            }

            // Beri nilai lebih untuk pasukan penyerang besar dan penalti untuk bertahan kuat (karena dadu seri menguntungkan bertahan).
            int score = 2 * available - 3 * D->info.armies;
            // Bonus untuk Neutral (ID 3) agar AI memprioritaskan ekspansi awal yang lebih mudah.
            if (Q->info.id == 3) {
                score += 4;
            }

            // Simpan pasangan dengan skor tertinggi. Pengecekan (from == -1) menjamin kandidat
            // valid pertama selalu diterima meskipun skornya negatif.
            if (from == -1 || score > best) {
                best = score;
                from = C->info.id;
                to = id;
            }
        }
        C = C->next;
    }
}

// Jalankan satu giliran untuk negara yang dikendalikan komputer (AI).
void aiTakeTurn(List &L, adrParent P) {
    /*
     * Alur Giliran AI:
     *   Langkah 1: Pilih wilayah garis depan (bestAttack dengan requireAdvantage = false)
     *   Langkah 2: Rekrut maksimal 5 pasukan langsung di wilayah tersebut (2 resource per pasukan)
     *   Langkah 3: Serang hingga maksimal 2 kali (bestAttack dengan requireAdvantage = true)
     */
    int from, to;

    // Langkah 1: Cari wilayah perbatasan terbaik untuk diperkuat.
    // requireAdvantage diset false karena kita hanya mencari garis depan, meski saat ini masih lemah.
    bestAttack(L, P, false, from, to);
    // Jika AI tidak punya tetangga musuh sama sekali, gunakan wilayah pertamanya sebagai fallback.
    if (from == -1) {
        from = P->firstChild->info.id;
    }

    // Langkah 2: Belanjakan resource untuk merekrut pasukan (2 resource per pasukan), dibatasi maks 5 per giliran
    // agar AI tidak menumpuk ratusan pasukan di satu wilayah dalam satu tick.
    int amount = P->info.resources / 2;
    if (amount > 5) {
        amount = 5;
    }
    if (amount > 0) {
        recruit(L, P->info.id, from, amount);
    }

    // Langkah 3: Coba hingga 2 serangan, memindai ulang peta setelah tiap pertempuran
    // jika penaklukan membuka garis depan baru.
    for (int i = 0; i < 2; i++) {
        // Sekarang requireAdvantage = true: hanya menyerang jika pasukan AI mengungguli pihak bertahan.
        bestAttack(L, P, true, from, to);
        if (from == -1) {
            break; // Tidak ada serangan menguntungkan tersisa; akhiri giliran AI lebih awal.
        }
        // Cari wilayah asal yang dipilih lalu kirim seluruh pasukan kecuali 1 garnisun wajib.
        adrParent owner;
        adrChild C = findChild(L, from, owner);
        attack(L, P->info.id, from, to, C->info.armies - 1);
    }
}

// Majukan dunia permainan sebanyak satu giliran (tick).
// autoAzure = false (main normal): Azure menunggu perintah pemain manusia.
// autoAzure = true  (spectate):    AI ikut mengendalikan Azure.
void simulateTick(List &L, int &tick, bool autoAzure) {
    /*
     * Mengapa ini memakai dua pass terpisah pada parent list:
     *   Pass 1: Berikan pemasukan (income) ke SEMUA negara aktif terlebih dahulu.
     *   Pass 2: Jalankan giliran AI.
     *
     * Jika income dan serangan digabung dalam satu pass, AI yang urutannya lebih awal di list
     * bisa merebut wilayah sebelum negara berikutnya sempat menerima income giliran tersebut.
     */
    tick++;

    // Pass 1: Bagikan pemasukan ke setiap negara non-netral yang masih bertahan.
    adrParent P = L.first;
    while (P != nullptr) {
        // Lewati Neutral (ID 3) dan negara yang sudah tereliminasi (firstChild == nullptr).
        if (P->info.id != 3 && P->firstChild != nullptr) {
            // Pemasukan = 3 dasar + setengah jumlah wilayah dimiliki (pembagian integer membulat ke bawah).
            // Contoh: 7 wilayah -> 3 + (7 / 2) = 3 + 3 = 6 resource.
            P->info.resources += 3 + countChildren(P) / 2;
            // Batasi simpanan resource maksimal 250 agar tidak menumpuk tanpa batas.
            if (P->info.resources > 250) {
                P->info.resources = 250;
            }
        }
        P = P->next;
    }

    // Pass 2: Jalankan giliran AI setelah seluruh negara menerima pembaruan resource.
    P = L.first;
    while (P != nullptr) {
        if (P->info.id != 3 && P->firstChild != nullptr) {
            if (P->info.ai || (P->info.id == 0 && autoAzure)) {
                aiTakeTurn(L, P);
            }
        }
        P = P->next;
    }
}

// Periksa apakah tinggal satu negara aktif (non-netral) yang masih memiliki wilayah.
// Mengembalikan ID negara pemenang, atau -1 jika permainan masih berlangsung.
int winner(List L) {
    int count = 0;
    int last = -1;
    adrParent P = L.first;
    while (P != nullptr) {
        // Neutral (ID 3) tidak bisa menang. Negara lain yang punya minimal satu child masih hidup.
        if (P->info.id != 3 && P->firstChild != nullptr) {
            count++;
            last = P->info.id;
        }
        P = P->next;
    }
    // Jika tepat satu negara tersisa, berarti semua negara lain sudah tereliminasi.
    if (count == 1) {
        return last;
    }
    return -1;
}

// Cetak daftar perintah laboratorium ADT yang tersedia. Tidak ada perubahan MLL di sini.
void labHelp() {
    cout << "add-parent ID SYMBOL RESOURCES AI NAME\n"
         << "delete-parent ID | find-parent ID | parents\n"
         << "add-child PARENT_ID CHILD_ID ARMIES NAME\n"
         << "delete-child PARENT_ID CHILD_ID | find-child ID\n"
         << "children PARENT_ID | list | transfer CHILD_ID FROM TO\n"
         << "help | back\n";
}

// Jalankan sandbox MLL terpisah agar semua operasi wajib ADT (insert, delete, find, transfer)
// bisa diuji secara bebas tanpa merusak peta tetap 29 wilayah di mode game.
void laboratory() {
    List L;
    createList(L);
    initializeLab(L);
    cout << "\nADT LABORATORY\n";
    labHelp();
    string cmd;

    // Loop perintah: terus membaca perintah sampai pengguna mengetik "back" atau stream input berakhir.
    while (true) {
        cout << "ADT> ";
        if (!(cin >> cmd)) {
            break;
        }

        // Variabel input sementara yang dipakai ulang di seluruh cabang perintah di bawah.
        int id, parent, armies, resources, ai, from, to;
        char symbol;
        string name;

        if (cmd == "back") {
            break;
        } else if (cmd == "help") {
            labHelp();
        } else if (cmd == "parents") {
            printParent(L);
        } else if (cmd == "list") {
            printAll(L);
        } else if (cmd == "add-parent") {
            /*
             * Catatan CS (mencampur cin >> dan getline):
             *   Input: "add-parent 4 I 50 0 Iron Pact"
             *   cin >> membaca 4, 'I', 50, 0 lalu berhenti tepat SEBELUM spasi di depan "Iron Pact".
             *   getline() kemudian mengambil sisa baris sehingga menghasilkan " Iron Pact" (ada spasi di awal).
             *   name.erase(0, 1) menghapus satu spasi awal tersebut.
             */
            if (cin >> id >> symbol >> resources >> ai && getline(cin, name)) {
                if (!name.empty() && name[0] == ' ') {
                    name.erase(0, 1);
                }
                // Tolak nama kosong, resource negatif, atau nilai AI selain 0/1.
                if (name.empty() || resources < 0 || (ai != 0 && ai != 1)) {
                    cout << "Invalid nation data.\n";
                }
                // Pastikan ID negara unik sebelum mengalokasikan node parent baru.
                else if (findParent(L, id) != nullptr) {
                    cout << "Parent insertion failed.\n";
                } else {
                    // (ai == 1) mengonversi bilangan bulat 1/0 menjadi boolean true/false.
                    adrParent P = createParent({id, name, symbol, resources, ai == 1});
                    if (insertParent(L, P)) {
                        cout << "Parent inserted.\n";
                    } else {
                        // Pembersihan aman: jika penyisipan gagal, dealokasi P agar tidak terjadi memory leak.
                        delete P;
                        cout << "Parent insertion failed.\n";
                    }
                }
            }
        } else if (cmd == "delete-parent") {
            if (cin >> id) {
                // Menghapus negara sekaligus seluruh wilayah di dalam child list-nya.
                cout << (deleteParent(L, id) ? "Parent and its children deleted.\n" : "Parent not found.\n");
            }
        } else if (cmd == "find-parent") {
            if (cin >> id) {
                adrParent P = findParent(L, id);
                if (P != nullptr) {
                    cout << P->info.id << " [" << P->info.symbol << "] " << P->info.name
                         << " | Resources: " << P->info.resources << " | AI: " << (P->info.ai ? "yes" : "no") << '\n';
                    printChild(P);
                } else {
                    cout << "Parent not found.\n";
                }
            }
        } else if (cmd == "add-child") {
            // Pola cin >> + getline yang sama seperti add-parent agar nama wilayah boleh mengandung spasi.
            if (cin >> parent >> id >> armies && getline(cin, name)) {
                if (!name.empty() && name[0] == ' ') {
                    name.erase(0, 1);
                }
                if (name.empty() || armies < 1) {
                    cout << "Invalid territory data.\n";
                } else {
                    // Periksa kedua syarat sebelum alokasi: parent tujuan harus ada,
                    // dan ID child belum boleh ada di bawah negara MANA PUN di dalam L.
                    adrParent P = findParent(L, parent);
                    adrParent owner;
                    adrChild existing = findChild(L, id, owner);

                    if (P == nullptr || existing != nullptr) {
                        cout << "Child insertion failed.\n";
                    } else {
                        adrChild C = createChild({id, name, armies});
                        insertChild(L, P, C);
                        cout << "Child inserted.\n";
                    }
                }
            }
        } else if (cmd == "delete-child") {
            if (cin >> parent >> id) {
                // findParent mengembalikan nullptr jika ID parent tidak valid; deleteChild akan aman mengembalikan false.
                cout << (deleteChild(L, findParent(L, parent), id) ? "Child deleted.\n" : "Child not found.\n");
            }
        } else if (cmd == "find-child") {
            if (cin >> id) {
                // findChild menelusuri semua parent dan menuliskan alamat parent pemiliknya ke P.
                adrParent P;
                adrChild C = findChild(L, id, P);
                if (C != nullptr) {
                    cout << C->info.id << " " << C->info.name << " | Owner: " << P->info.name << " | Armies: " << C->info.armies << '\n';
                } else {
                    cout << "Child not found.\n";
                }
            }
        } else if (cmd == "children") {
            if (cin >> parent) {
                printChild(findParent(L, parent));
            }
        } else if (cmd == "transfer") {
            // Memindahkan node wilayah yang sudah ada dari child list satu parent ke parent lain tanpa new/delete.
            if (cin >> id >> from >> to) {
                cout << (transferTerritory(L, id, from, to) ? "Territory transferred.\n" : "Transfer failed.\n");
            }
        } else {
            cout << "Unknown command. Type help.\n";
        }

        // Berhenti dengan rapi jika stream input ditutup (misalnya Ctrl+Z di Windows atau Ctrl+D di Linux).
        if (cin.eof()) {
            break;
        }
        /*
         * Catatan CS (Pemulihan Error Input):
         *   Jika pengguna mengetik huruf saat program mengharapkan int (misalnya "delete-parent abc"),
         *   cin masuk ke state "fail" dan menolak membaca input berikutnya.
         *   1. cin.clear()  -> mereset flag error agar cin bisa bekerja lagi.
         *   2. cin.ignore() -> membuang sisa baris input yang salah sampai karakter newline '\n'.
         */
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
        }
    }

    // Dealokasi semua parent dan child yang dibuat di sandbox ini sebelum kembali ke main().
    clearList(L);
}

// Cetak daftar perintah permainan.
void gameHelp() {
    cout << "map | status | list | inspect ID\n"
         << "recruit ID AMOUNT | move FROM TO AMOUNT | attack FROM TO AMOUNT\n"
         << "tick | watch N | spectate N | color | help | back\n";
}

// Mulai permainan baru. Pemain manusia mengendalikan Azure Union (ID 0).
void game() {
    List L;
    createList(L);
    initializeGame(L);

    int tick = 0;
    bool color = true;
    cout << "\nYou control Azure Union [A].\n";
    gameHelp();
    drawMap(L, tick, color);

    string cmd;
    /*
     * Alur Giliran:
     *   - recruit / move / attack TIDAK memajukan giliran (bisa merangkai beberapa aksi).
     *   - tick       -> memajukan 1 giliran (income + negara AI bergerak; Azure tetap dikendalikan pemain).
     *   - watch N    -> menjalankan N tick sementara Azure diam (idle).
     *   - spectate N -> menjalankan N tick dengan AI ikut mengambil alih Azure.
     */
    while (true) {
        cout << "MF> ";
        if (!(cin >> cmd)) {
            break;
        }

        int id, amount, from, to, n;

        if (cmd == "back") {
            break;
        } else if (cmd == "help") {
            gameHelp();
        } else if (cmd == "map") {
            drawMap(L, tick, color);
        } else if (cmd == "status") {
            printParent(L);
        } else if (cmd == "list") {
            printAll(L);
        } else if (cmd == "color") {
            // Balikkan status warna hidup/mati (true <-> false) lalu gambar ulang peta seketika.
            color = !color;
            drawMap(L, tick, color);
        } else if (cmd == "inspect") {
            if (cin >> id) {
                inspectTerritory(L, id);
            }
        }
        // ID negara 0 ditulis langsung di sini karena pemain manusia selalu mengendalikan Azure Union.
        else if (cmd == "recruit") {
            if (cin >> id >> amount) {
                cout << (recruit(L, 0, id, amount) ? "Recruited.\n" : "Recruitment rejected.\n");
            }
        } else if (cmd == "move") {
            if (cin >> from >> to >> amount) {
                cout << (moveArmies(L, 0, from, to, amount) ? "Armies moved.\n" : "Movement rejected.\n");
            }
        } else if (cmd == "attack") {
            // attack() mencetak hasil pertempurannya sendiri saat mengembalikan true, jadi cetak pesan hanya saat false.
            if (cin >> from >> to >> amount && !attack(L, 0, from, to, amount)) {
                cout << "Attack rejected.\n";
            }
        } else if (cmd == "tick") {
            simulateTick(L, tick, false);
        } else if (cmd == "watch" || cmd == "spectate") {
            if (cin >> n) {
                // Batasi percepatan beberapa giliran ke 1-100 tick agar terminal tidak dibanjiri output.
                if (n < 1 || n > 100) {
                    cout << "Enter 1 to 100 ticks.\n";
                } else {
                    for (int i = 0; i < n; i++) {
                        // (cmd == "spectate") bernilai true untuk spectate dan false untuk watch.
                        simulateTick(L, tick, cmd == "spectate");
                        drawMap(L, tick, color);
                        // Hentikan percepatan segera jika ada pemenang di tengah loop.
                        if (winner(L) != -1) {
                            break;
                        }
                    }
                }
            }
        } else {
            cout << "Unknown command. Type help.\n";
        }

        if (cin.eof()) {
            break;
        }
        // Pulihkan stream jika argumen salah (misalnya mengetik "attack a b c" alih-alih angka).
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
        }

        // Kondisi akhir 1: hanya satu negara aktif yang memiliki wilayah -> umumkan pemenang.
        int w = winner(L);
        if (w != -1) {
            cout << findParent(L, w)->info.name << " wins!\n";
            break;
        }
        // Kondisi akhir 2: pemain manusia (Azure, ID 0) kehilangan semua wilayah -> game over.
        if (findParent(L, 0)->firstChild == nullptr) {
            cout << "Azure Union eliminated.\n";
            break;
        }
    }

    // Dealokasi seluruh MLL permainan sebelum kembali ke menu utama.
    clearList(L);
}