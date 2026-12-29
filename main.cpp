#include <iostream>
#include <limits>
#include "mll.h"

using namespace std;

// Menu utama: pilih antara bermain game, laboratorium ADT terpisah, atau keluar.
int main() {
    // Aktifkan dukungan warna terminal Windows sebelum peta ditampilkan.
    enableColor();
    int choice;
    do {
        cout << "\nMICROFRONT\n1. Play game\n2. ADT laboratory\n0. Exit\nChoice: ";
        // Tangani input menu non-angka dan akhir input (EOF) secara terpisah.
        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            // Gunakan -1 untuk menandai pilihan tidak valid tanpa tidak sengaja keluar dari menu.
            choice = -1;
        }
        if (choice == 1) {
            game();
        } else if (choice == 2) {
            laboratory();
        } else if (choice != 0 && choice != -1) {
            cout << "Invalid choice.\n";
        }
    // Ulangi menu sampai pengguna memilih 0 atau stream input berakhir.
    } while (choice != 0 && !cin.eof());
    return 0;
}