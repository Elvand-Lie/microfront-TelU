#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <string>
using namespace std;

// Parent information = one nation. The ID is used for searching; the symbol is used on the map.
struct infotypeParent {
    int id;
    string name;
    char symbol;
    // Resources are the money used to recruit armies.
    int resources;
    // True = computer-controlled. False = player-controlled or inactive neutral nation.
    bool ai;
};

// Child information = one territory. Its owner is determined by which parent list contains it.
struct infotypeChild {
    int id;
    string name;
    int armies;
};

// Forward declarations let us define pointer types before defining the nodes themselves.
struct elmChild;
struct elmParent;
typedef elmChild *adrChild;
typedef elmParent *adrParent;

// A child node stores territory information and the address of the next territory.
struct elmChild {
    infotypeChild info;
    adrChild next;
};

// A parent node stores nation information, the next nation, and the head of its own child list.
struct elmParent {
    infotypeParent info;
    adrParent next;
    adrChild firstChild;
};

// The MLL only needs the address of the first parent.
struct List {
    adrParent first;
};

// ADT function prototypes. These describe the operations before their implementations.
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

// Game function prototypes. These use the ADT operations below.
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

// Helper function prototypes for the map, combat, and AI.
bool adjacent(int a, int b);
string nationColor(int id);
void rollDice(int dice[], int count);
void bestAttack(List L, adrParent P, bool requireAdvantage, int &from, int &to);
void aiTakeTurn(List &L, adrParent P);

// Menu prototypes called from main().
void labHelp();
void laboratory();
void gameHelp();
void game();

#endif // MLL_H_INCLUDED
