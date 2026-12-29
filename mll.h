#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <string>
using namespace std;

// Informasi parent = satu negara. ID dipakai untuk pencarian; symbol dipakai di peta.
struct infotypeParent {
    int id;
    string name;
    char symbol;
    // Resources adalah sumber daya/uang yang dipakai untuk merekrut pasukan.
    int resources;
    // True = dikendalikan komputer (AI). False = dikendalikan pemain atau negara netral yang pasif.
    bool ai;
};

// Informasi child = satu wilayah. Pemiliknya ditentukan oleh list parent mana yang memuatnya.
struct infotypeChild {
    int id;
    string name;
    int armies;
};

// Forward declaration agar tipe pointer bisa didefinisikan sebelum struct node-nya sendiri.
struct elmChild;
struct elmParent;
typedef elmChild *adrChild;
typedef elmParent *adrParent;

// Node child menyimpan informasi wilayah dan alamat wilayah berikutnya.
struct elmChild {
    infotypeChild info;
    adrChild next;
};

// Node parent menyimpan informasi negara, negara berikutnya, dan head dari child list miliknya.
struct elmParent {
    infotypeParent info;
    adrParent next;
    adrChild firstChild;
};

// MLL cukup menyimpan alamat parent pertama.
struct List {
    adrParent first;
};

// Prototipe fungsi ADT. Mendeskripsikan operasi dasar sebelum implementasinya.
void createList(List &L);
adrParent createParent(infotypeParent x);
bool insertParent(List &L, adrParent P);
bool deleteParent(List &L, int id);
adrParent findParent(List L, int id);
void printParent(List L);
adrChild createChild(infotypeChild x);
bool insertChild(List &L, adrParent P, adrChild C);
bool deleteChild(List &L, adrParent P, int id);
adrChild findChild(List L, int id, adrParent &owner);
void printChild(adrParent P);
void printAll(List L);
int countChildren(adrParent P);
adrChild detachChild(adrParent P, int id);
bool transferTerritory(List &L, int id, int from, int to);
void clearList(List &L);

// Prototipe fungsi game. Menggunakan operasi-operasi ADT di atas.
void initializeGame(List &L);
void initializeLab(List &L);
void drawMap(List L, int tick, bool color);
void inspectTerritory(List L, int id);
bool recruit(List &L, int nation, int id, int amount);
bool moveArmies(List &L, int nation, int from, int to, int amount);
bool attack(List &L, int nation, int from, int to, int amount);
void simulateTick(List &L, int &tick, bool autoAzure);
int winner(List L);
void enableColor();

// Prototipe fungsi bantu (helper) untuk peta, pertempuran, dan AI.
bool adjacent(int a, int b);
string nationColor(int id);
void rollDice(int dice[], int count);
void bestAttack(List L, adrParent P, bool requireAdvantage, int &from, int &to);
void aiTakeTurn(List &L, adrParent P);

// Prototipe menu yang dipanggil dari main().
void labHelp();
void laboratory();
void gameHelp();
void game();

#endif // MLL_H_INCLUDED