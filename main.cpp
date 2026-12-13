#include <iostream>
#include <limits>
#include "mll.h"

using namespace std;

// Main menu: choose between the game, the independent ADT laboratory, or exit.
int main() {
    // Enable Windows terminal color support before any map is displayed.
    enableColor();
    int choice;
    do {
        cout << "\nMICROFRONT\n1. Play game\n2. ADT laboratory\n0. Exit\nChoice: ";
        // Handle nonnumeric menu input and end-of-file separately.
        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            // Use -1 to indicate an invalid choice without accidentally exiting the menu.
            choice = -1;
        }
        if (choice == 1) {
            game();
        } else if (choice == 2) {
            laboratory();
        } else if (choice != 0 && choice != -1) {
            cout << "Invalid choice.\n";
        }
    // Repeat the menu until the user selects 0 or the input stream ends.
    } while (choice != 0 && !cin.eof());
    return 0;
}
