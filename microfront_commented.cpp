// Standard libraries for input/output, strings, formatting, random numbers, and input recovery.
#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <limits>
// Only include the Windows API when compiling on Windows.
#ifdef _WIN32
#include <windows.h>
#endif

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

// Initialize an empty MLL. There are no allocated parent nodes yet.
void createList(List &L) {
    L.first = nullptr;
}

// Allocate a new parent node and initialize it with no successor and no children.
adrParent createParent(infotypeParent x) {
    adrParent P = new elmParent;
    P->info = x;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

// Search the parent list by nation ID. Return its address, or nullptr if not found.
adrParent findParent(List L, int id) {
    adrParent P = L.first;
    // Keep moving until the ID matches or we reach the end. && short-circuits if P is nullptr.
    while (P != nullptr && P->info.id != id) {
        P = P->next;
    }
    return P;
}

// Insert last in the parent list. Assume P is a newly created or properly detached node.
bool insertParent(List &L, adrParent P) {
    if (P == nullptr) {
        return false;
    }

    // If the list is empty, P becomes the first parent.
    if (L.first == nullptr) {
        L.first = P;
    } else {
        // Otherwise, find the last parent and connect it to P.
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

// Find and delete a nation, including every territory owned by that nation.
bool deleteParent(List &L, int id) {
    adrParent P = L.first;
    adrParent prev = nullptr;
    // P searches for the target; prev follows one node behind P.
    while (P != nullptr && P->info.id != id) {
        prev = P;
        P = P->next;
    }
    // No matching parent was found, so there is nothing to delete.
    if (P == nullptr) {
        return false;
    }
    // Delete first: move the head forward. This also handles a list with only one parent.
    if (P == L.first) {
        L.first = P->next;
    } else {
        // Delete middle or last: bypass P. For the last node, P->next is nullptr.
        prev->next = P->next;
    }
    // Repeatedly delete the first child until P owns no more territories.
    while (P->firstChild != nullptr) {
        adrChild C = P->firstChild;
        // Save access to the remaining child list before freeing the current child.
        P->firstChild = C->next;
        delete C;
    }
    // All children are freed, so we can now free the parent itself.
    delete P;
    return true;
}

// Count the territories owned by a given nation. A null parent has zero children.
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

// Traverse and display all parent nodes, including resources and territory counts.
void printParent(List L) {
    if (L.first == nullptr) {
        cout << "No nations.\n";
    }
    adrParent P = L.first;
    while (P != nullptr) {
        // The ternary expression prints yes if ai is true, otherwise no.
        cout << P->info.id << " [" << P->info.symbol << "] " << P->info.name
             << " | Resources: " << P->info.resources << " | AI: "
             << (P->info.ai ? "yes" : "no") << " | Territories: " << countChildren(P) << '\n';
        P = P->next;
    }
}

// Allocate one territory node. Its next pointer starts at nullptr.
adrChild createChild(infotypeChild x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = nullptr;
    return C;
}

// Search every nation and its children for a territory ID.
adrChild findChild(List L, int id, adrParent &owner) {
    // owner is passed by reference, so assigning it here also changes the caller's pointer.
    owner = L.first;
    while (owner != nullptr) {
        // Search the current nation's child list from the beginning.
        adrChild C = owner->firstChild;
        while (C != nullptr) {
            if (C->info.id == id) {
                // Return the child address. owner still points to the nation containing this child.
                return C;
            }
            C = C->next;
        }
        // No matching child under this parent. Move to the next nation.
        owner = owner->next;
    }
    // No matching territory anywhere in the MLL. owner is now also nullptr.
    return nullptr;
}

// Insert last in a parent's child list. List & is retained for compatibility but is not used here.
bool insertChild(List &, adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) {
        return false;
    }

    // An empty child list: make C the first child.
    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        // A nonempty child list: traverse to the last child and append C.
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
    return true;
}

// Remove a territory from its parent without deleting it. Used for conquest and deletion.
adrChild detachChild(adrParent P, int id) {
    if (P == nullptr) {
        return nullptr;
    }
    adrChild C = P->firstChild;
    adrChild prev = nullptr;
    // Find the child by ID while remembering its predecessor.
    while (C != nullptr && C->info.id != id) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        return nullptr;
    }
    // If the child is first, move firstChild forward; otherwise bypass the child using prev.
    if (C == P->firstChild) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    // Disconnect C from its old successor. C is still allocated and can be inserted elsewhere.
    C->next = nullptr;
    return C;
}

// Unlike detachChild, this operation permanently frees the detached territory.
bool deleteChild(List &, adrParent P, int id) {
    adrChild C = detachChild(P, id);
    if (C == nullptr) {
        return false;
    }
    delete C;
    return true;
}

// Display one nation's territories. P is already the parent address, not its ID.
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

// Traverse all parents and call printChild for each parent to display the entire MLL.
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

// Change ownership of an existing territory. from and to here are nation IDs, not territory IDs.
bool transferTerritory(List &L, int id, int from, int to) {
    adrParent source = findParent(L, from);
    adrParent destination = findParent(L, to);

    // Both nations must exist and must be different.
    if (source == nullptr || destination == nullptr) {
        return false;
    }
    if (source == destination) {
        return false;
    }

    // Remove the child from the old owner, but keep the same allocated node.
    adrChild C = detachChild(source, id);
    if (C == nullptr) {
        return false;
    }

    // Append the detached child to its new owner. No new or delete is needed for a transfer.
    return insertChild(L, destination, C);
}

// Free the entire MLL by repeatedly deleting the first parent and all its children.
void clearList(List &L) {
    while (L.first != nullptr) {
        deleteParent(L, L.first->info.id);
    }
}

// The fixed map has 60 cells: 29 territories and 31 ocean cells. Ownership is stored in the MLL, not here.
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
// Territory IDs start at 1, but array indices start at 0. Use names[id - 1].
const string names[TERRITORIES] = {
    "Northern Coast", "Boreal Ridge", "Ice Strait", "Nordic Reach", "Siberian Plain",
    "Far East", "Pacific Gate", "Western Coast", "Great Plains", "Eastmarch",
    "Atlantic Port", "Western Europe", "Central Europe", "High Steppe", "Riverlands",
    "Southern Isles", "Sun Coast", "Amazon Basin", "Isthmus", "Sahara",
    "Nile Delta", "Arabian Coast", "Indochina", "Andean Range", "Pampas",
    "Congo Basin", "East Africa", "Patagonia", "Austral Lands"
};
// Each pair defines a bidirectional connection, even if the territories do not share a land border.
const int seaRoutes[5][2] = {{11,12},{19,20},{25,26},{7,16},{23,29}};

// Check whether two territory IDs are directly connected by land or by a sea route.
bool adjacent(int a, int b) {
    // Reject ocean, out-of-range IDs, and movement from a territory to itself.
    if (a < 1 || a > TERRITORIES || b < 1 || b > TERRITORIES || a == b) {
        return false;
    }
    // Store the row and column of each territory after searching the 2D board.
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
    // Manhattan distance: allows horizontal and vertical movement, but not diagonal movement.
    // To allow diagonal movement instead, use: abs(rowA - rowB) <= 1 && abs(colA - colB) <= 1
    if (abs(rowA - rowB) + abs(colA - colB) == 1) {
        return true;
    }
    // Search the five sea routes. Test both directions because the routes are bidirectional.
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

    // No land border or sea route was found.
    return false;
}

// Populate an empty MLL with the actual game world.
void initializeGame(List &L) {
    // Fixed random seed: restarting on the same C++ implementation repeats the random sequence.
    srand(2026);
    /*
     * CS Note:
     *   rand() isn't truly random; it's a math formula with a hidden state variable.
     *   srand(2026) sets that starting state to 2026.
     *   Each rand() call scrambles the state, updates it, and returns the next number.
     *   Same starting seed = same sequence every run (good for testing/debugging).
     */

    // Create four nations first. Reusing P does not overwrite the previous nodes in the list.
    adrParent P;
    P = createParent({0,"Azure Union",'A',45,false});
    insertParent(L, P);
    P = createParent({1,"Crimson Pact",'C',45,true});
    insertParent(L, P);
    P = createParent({2,"Verdant League",'V',45,true});
    insertParent(L, P);
    P = createParent({3,"Neutral",'N',0,false});
    insertParent(L, P);

    // Traverse the fixed board to create one child for every nonzero cell.
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int id = board[r][c];
            if (id == 0) {
                // Ocean has ID 0, so skip the rest of this iteration and do not create a child.
                continue;
            }

            /*
             * Territory assignment by (r, c) (* = overridden to Neutral):
             *
             *   r\c   0   1   2   3  |  4   5   6   7   8   9  10  11
             *   r=0   .   1   2   3  |  .   .   4   5   6   7   .   .   <- Crimson (r <= 1)
             *   r=1   8   9  10  11* |  .   .  12  13  14  15  16   .
             *                        +-------------------------------
             *   r=2   .  17  18  19* |  .   .  20  21  22  23*  .   .   <- Verdant (r >= 2)
             *   r=3   .   .  24  25* |  .   .   .  26  27   .   .   .
             *   r=4   .   .  28   .  |  .   .   .   .  29*  .   .   .
             *        <--- Azure ---->  <------- East (c >= 4) ------>
             */
            int nation = 0;
            if (c >= 4) {
                if (r <= 1) {
                    nation = 1;
                } else {
                    nation = 2;
                }
            }
            // Override key chokepoints and islands to Neutral (ID 3) regardless of region.
            if (id == 11 || id == 19 || id == 23 || id == 25 || id == 29) {
                nation = 3;
            }

            // Active nations start with 5-10 armies per tile; Neutral tiles start weaker (2-4).
            int armies = 5 + rand() % 6;
            if (nation == 3) {
                armies = 2 + rand() % 3;
            }

            /*
             * Concrete example (for r=1, c=2 -> id=10, nation=0, armies=8):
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

// Create a separate sample MLL for demonstrating the mandatory ADT operations.
void initializeLab(List &L) {
    /*
     * Resulting MLL structure (all territories start with 5 armies):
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
     *   [3: Verdant | res:30 | AI:yes] --> nullptr  (intentionally empty for edge-case testing)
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

    // Unlike the actual game, every territory receives exactly 5 armies. Verdant gets none.
    for (int i = 1; i <= 5; i++) {
        // Territories 1-3 belong to parent 1; territories 4-5 belong to parent 2.
        int parent = 1;
        if (i > 3) {
            parent = 2;
        }

        adrParent owner = findParent(L, parent);
        adrChild C = createChild({i, names[i - 1], 5});
        insertChild(L, owner, C);
    }
}

// Enable terminal colors on Windows (Linux/macOS already support them).
void enableColor() {
#ifdef _WIN32
    /*
     * CS Note:
     *   - #ifdef _WIN32: Only compiles this block on Windows; ignored on Linux/macOS.
     *   - mode | FLAG: Turns on the color setting without erasing existing console settings.
     *   - Without this, Windows may print raw text like "\033[44;97m" instead of colors.
     */
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); // Get the console output handle.
    DWORD mode = 0;                             // Holds the console's current settings.
    if (GetConsoleMode(h, &mode)) {             // Read current settings into mode.
        // Add ANSI color support to the existing settings.
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

// Return an ANSI color string based on the nation ID. 97 means bright white text.
string nationColor(int id) {
    if (id == 0) {
        return "\033[44;97m"; // blue
    }
    if (id == 1) {
        return "\033[41;97m"; // red
    }
    if (id == 2) {
        return "\033[42;97m"; // green
    }
    return "\033[100;97m"; // grey
}

// Display geography from board and current ownership/armies from the MLL.
void drawMap(List L, int tick, bool color) {
    cout << "\nMICROFRONT | TICK " << tick << "\nTile: owner / ID : armies\n\n";
    // The outer loop prints rows; the inner loop prints one cell at a time without a newline.
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int id = board[r][c];
            if (id == 0) {
                // Ocean: four spaces, a dot, and five spaces. Each cell occupies 10 characters.
                cout << "    .     ";
            } else {
                // findChild returns the territory address in C and its actual owner through reference parameter P.
                adrParent P;
                adrChild C = findChild(L, id, P);
                if (C == nullptr) {
                    // A nonzero map ID is missing from the MLL. Print a question mark instead of dereferencing nullptr.
                    cout << "    ?     ";
                } else {
                    if (color) {
                        // Apply the background color of the current territory owner if colors are enabled.
                        cout << nationColor(P->info.id);
                    }
                    // Print symbol, space, two-digit ID, and colon. For example, "A 03:".
                    cout << P->info.symbol << ' ' << setfill('0') << setw(2) << id << ':';
                    // Limit displayed armies to 999+ so every tile remains the same width. Actual army count is unchanged.
                    if (C->info.armies > 999) {
                        cout << "999+";
                    } else {
                        // setw(3) prints at least three digits; setfill('0') is still active, so 8 becomes 008.
                        cout << setw(3) << C->info.armies << ' ';
                    }
                    // Restore normal space padding for future formatted numbers.
                    cout << setfill(' ');
                    if (color) {
                        // ANSI 0 resets terminal formatting to its default colors, not neutral gray.
                        cout << "\033[0m";
                    }
                    // Print an uncolored separator after resetting the background. Total tile width = 10.
                    cout << ' ';
                }
            }
        }
        // All columns of this row are printed. Start the next row with a blank line between rows.
        cout << "\n\n";
    }
    // Print the sea-route reminder and the current nation statistics below the map.
    cout << "Sea routes: 11-12, 19-20, 25-26, 7-16, 23-29\n";
    printParent(L);
}

// Find one territory and show its name, owner, army count, and directly connected territories.
void inspectTerritory(List L, int id) {
    adrParent P;
    adrChild C = findChild(L, id, P);
    if (C == nullptr) {
        cout << "Territory not found.\n";
        return;
    }
    cout << C->info.name << " | Owner: " << P->info.name << " | Armies: " << C->info.armies << "\nBorders: ";
    // Try every territory ID as a destination and print only the ones adjacent to this territory.
    for (int i = 1; i <= TERRITORIES; i++) {
        if (adjacent(id, i)) {
            cout << i << ' ';
        }
    }
    cout << '\n';
}

// Recruit armies in an owned territory. Each army costs two resources.
bool recruit(List &L, int nation, int id, int amount) {
    adrParent P;
    adrChild C = findChild(L, id, P);
    if (C == nullptr) {
        return false;
    }
    // The requested nation must match the actual owner returned by findChild.
    if (P->info.id != nation) {
        return false;
    }
    // Allow recruitment of 1-50 armies per command.
    if (amount < 1 || amount > 50) {
        return false;
    }

    // Calculate the total cost and reject recruitment if the nation cannot afford it.
    int cost = amount * 2;
    if (P->info.resources < cost) {
        return false;
    }
    // Deduct resources from the parent and add the purchased armies to the child.
    P->info.resources -= cost;
    C->info.armies += amount;
    return true;
}

// Move armies between friendly neighboring territories. This does not change ownership.
bool moveArmies(List &L, int nation, int from, int to, int amount) {
    adrParent P;
    adrParent Q;
    // A and B are the source and destination children; P and Q receive their actual owners.
    adrChild A = findChild(L, from, P);
    adrChild B = findChild(L, to, Q);
    if (A == nullptr || B == nullptr) {
        return false;
    }
    // Both territories must belong to the same parent, and that parent must be the requesting nation.
    if (P != Q || P->info.id != nation) {
        return false;
    }
    // The two territories must have a direct land or sea connection.
    if (!adjacent(from, to)) {
        return false;
    }
    // Send at least one army, but leave at least one army at the source.
    if (amount < 1 || amount >= A->info.armies) {
        return false;
    }
    // Only the army counts change. No linked-list nodes are moved.
    A->info.armies -= amount;
    B->info.armies += amount;
    return true;
}

// Generate dice results for combat and sort them from highest to lowest.
void rollDice(int dice[], int count) {
    // rand() % 6 produces 0-5. Add 1 to simulate a six-sided die (1-6).
    for (int i = 0; i < count; i++) {
        dice[i] = 1 + rand() % 6;
    }
    // Descending exchange sort: compare each element with later elements and swap if they are larger.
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

// Execute a battle. nation = requesting nation ID; from/to = territory IDs; amount = committed armies.
bool attack(List &L, int nation, int from, int to, int amount) {
    adrParent P;
    adrParent Q;
    // A/B are the source/target territory addresses. P/Q are their current owners.
    adrChild A = findChild(L, from, P);
    adrChild B = findChild(L, to, Q);
    // Reject if either territory could not be found.
    if (A == nullptr || B == nullptr) {
        return false;
    }

    // Reject if the source does not belong to the requesting nation, or if attacking own territory (P == Q).
    if (P == Q || P->info.id != nation) {
        return false;
    }
    // Reject if the source and target do not share a land border or sea route.
    if (!adjacent(from, to)) {
        return false;
    }
    // Cannot send zero armies or empty the source territory. At least one army stays behind.
    if (amount < 1 || amount >= A->info.armies) {
        return false;
    }

    // Use local integers to track the surviving attackers and defenders during combat.
    int attacker = amount;
    int defender = B->info.armies;
    // Save the initial defender count for calculating losses later.
    int initialDefense = defender;
    // Remove the committed armies from the source. The remaining armies stay as its garrison.
    A->info.armies -= amount;

    // Repeat combat for up to 16 rounds (max 32 total casualties), stopping sooner if either side is wiped out.
    for (int round = 0; round < 16 && attacker > 0 && defender > 0; round++) {
        // ad and dd are the number of dice to roll, NOT the number of armies.
        int ad = attacker;
        int dd = defender;
        // The attacker can roll at most 3 dice; the defender at most 2.
        if (ad > 3) {
            ad = 3;
        }
        if (dd > 2) {
            dd = 2;
        }
        // Create arrays large enough for the maximum number of dice on each side.
        int attackDice[3];
        int defendDice[2];
        // Generate and sort only ad attacker dice and dd defender dice.
        rollDice(attackDice, ad);
        rollDice(defendDice, dd);

        /*
         * Both dice arrays are sorted highest-to-lowest. Pair them up (0 vs 0, 1 vs 1)
         * until either side runs out of dice or armies.
         *
         * Example: attackDice = [6, 4, 2] (ad=3), defendDice = [5, 4] (dd=2)
         *   i=0: 6 > 5 -> defender-- (attacker wins)
         *   i=1: 4 > 4 -> false, ties favor defender -> attacker--
         *   i=2: stops (i < dd is false; attacker's 2 is ignored)
         */
        for (int i = 0; i < ad && i < dd && attacker > 0 && defender > 0; i++) {
            if (attackDice[i] > defendDice[i]) {
                defender--; // Attacker rolled higher -> defender loses 1 army.
            } else {
                attacker--; // Defender rolled higher or tied -> attacker loses 1 army.
            }
        }
    }

    // Victory only if every defending army has been defeated.
    if (defender == 0) {
        // Move territory ID to from its old owner Q to its new owner P. This changes the MLL relationship.
        if (!transferTerritory(L, to, Q->info.id, P->info.id)) {
            // If transfer fails, cancel the battle and restore all committed armies to A.
            A->info.armies += amount;
            return false;
        }
        // B still points to the same node after transfer. Its new garrison is the surviving attacking force.
        B->info.armies = attacker;
        cout << P->info.name << " captures " << B->info.name << " from " << Q->info.name;
    } else {
        // No conquest: return surviving attackers to A and leave surviving defenders in B.
        A->info.armies += attacker;
        B->info.armies = defender;
        cout << P->info.name << " attacks " << B->info.name << " but is repelled";
    }
    // Losses = original participating armies minus survivors. First number is attacker loss, second defender loss.
    cout << " (losses " << amount - attacker << '/' << initialDefense - defender << ").\n";
    // True means the attack was executed, not necessarily that the attacker won.
    return true;
}

// AI target search. Scans every border of nation P and outputs the best (from, to) pair
// through reference parameters (so assigning them here updates the caller's variables).
// Returns (-1, -1) if no valid target exists.
void bestAttack(List L, adrParent P, bool requireAdvantage, int &from, int &to) {
    /*
     * How the AI scores each candidate attack:
     *   score = (2 * available) - (3 * defender) + (4 if Neutral)
     *
     * Example (AI has 8 armies -> 7 available to attack):
     *   Target A (Enemy, 5 armies):   2*7 - 3*5     = 14 - 15     = -1
     *   Target B (Neutral, 4 armies): 2*7 - 3*4 + 4 = 14 - 12 + 4 = +6  <-- AI picks B
     *
     * Note: This is a simple heuristic, not a true win probability.
     */
    int best = 0;
    from = -1;
    to = -1;

    // Outer loop: walk through every territory owned by nation P.
    adrChild C = P->firstChild;
    while (C != nullptr) {
        // Inner loop: test every territory ID on the map as a potential target.
        for (int id = 1; id <= TERRITORIES; id++) {
            // Skip targets that do not share a land border or sea route with C.
            if (!adjacent(C->info.id, id)) {
                continue;
            }

            // Locate target territory D and its current owner Q in the MLL.
            adrParent Q;
            adrChild D = findChild(L, id, Q);
            // Skip missing territories, and skip friendly tiles (Q == P compares nation pointers).
            if (D == nullptr || Q == P) {
                continue;
            }

            // One army must stay behind as garrison, so only (armies - 1) can march out.
            int available = C->info.armies - 1;

            // When attacking (requireAdvantage == true), refuse risky fights:
            // require at least 3 attackers AND strictly more attackers than defenders.
            if (requireAdvantage) {
                if (available < 3 || available <= D->info.armies) {
                    continue;
                }
            }

            // Reward larger attack forces and penalize strong defenders (since dice ties favor defense).
            int score = 2 * available - 3 * D->info.armies;
            // Bonus for Neutral (ID 3) so the AI prioritizes easier early expansion.
            if (Q->info.id == 3) {
                score += 4;
            }

            // Save the highest-scoring pair. Checking (from == -1) guarantees the first valid
            // candidate is always accepted, even if its score is negative.
            if (from == -1 || score > best) {
                best = score;
                from = C->info.id;
                to = id;
            }
        }
        C = C->next;
    }
}

// Execute one computer-controlled nation's turn.
void aiTakeTurn(List &L, adrParent P) {
    /*
     * AI Turn Flow:
     *   Step 1: Pick a frontline tile (bestAttack with requireAdvantage = false)
     *   Step 2: Recruit up to 5 armies directly onto that tile (2 resources each)
     *   Step 3: Attack up to 2 times (bestAttack with requireAdvantage = true)
     */
    int from, to;

    // Step 1: Find the best border territory to reinforce.
    // requireAdvantage is false here because we just want a frontline, even if it is currently weak.
    bestAttack(L, P, false, from, to);
    // If the AI has no enemy neighbors at all, fall back to its first owned territory.
    if (from == -1) {
        from = P->firstChild->info.id;
    }

    // Step 2: Spend resources to buy armies (2 resources per army), capped at 5 per turn
    // so the AI does not dump 100 troops onto one tile in a single tick.
    int amount = P->info.resources / 2;
    if (amount > 5) {
        amount = 5;
    }
    if (amount > 0) {
        recruit(L, P->info.id, from, amount);
    }

    // Step 3: Attempt up to 2 attacks, re-scanning the board after each battle in case
    // a conquest opened up a new frontline.
    for (int i = 0; i < 2; i++) {
        // Now requireAdvantage is true: only attack when the AI outnumbers the defender.
        bestAttack(L, P, true, from, to);
        if (from == -1) {
            break; // No favorable attacks left; end this AI's turn early.
        }
        // Look up the chosen source territory and send every army except the 1 mandatory garrison.
        adrParent owner;
        adrChild C = findChild(L, from, owner);
        attack(L, P->info.id, from, to, C->info.armies - 1);
    }
}

// Advance the world by one turn.
// autoAzure = false (normal play): Azure waits for human commands.
// autoAzure = true  (spectate):    AI also controls Azure.
void simulateTick(List &L, int &tick, bool autoAzure) {
    /*
     * Why this uses two separate passes over the parent list:
     *   Pass 1: Give income to ALL active nations first.
     *   Pass 2: Run AI turns.
     *
     * If income and attacks happened in the same pass, an AI that acts earlier in the list
     * could steal territories before later nations even collected their income for the turn.
     */
    tick++;

    // Pass 1: Distribute income to every surviving non-neutral nation.
    adrParent P = L.first;
    while (P != nullptr) {
        // Skip Neutral (ID 3) and eliminated nations (firstChild == nullptr).
        if (P->info.id != 3 && P->firstChild != nullptr) {
            // Income = 3 base + half of owned territories (integer division rounds down).
            // Example: 7 territories -> 3 + (7 / 2) = 3 + 3 = 6 resources.
            P->info.resources += 3 + countChildren(P) / 2;
            // Cap stored resources at 250 to prevent runaway hoarding.
            if (P->info.resources > 250) {
                P->info.resources = 250;
            }
        }
        P = P->next;
    }

    // Pass 2: Run AI turns now that all nations have their updated resources.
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

// Check if only one competing (non-neutral) nation still owns territory.
// Returns the winning nation's ID, or -1 if the game is still ongoing.
int winner(List L) {
    int count = 0;
    int last = -1;
    adrParent P = L.first;
    while (P != nullptr) {
        // Neutral (ID 3) cannot win. Any other nation with at least one child is still alive.
        if (P->info.id != 3 && P->firstChild != nullptr) {
            count++;
            last = P->info.id;
        }
        P = P->next;
    }
    // Exactly one survivor means everyone else has been eliminated.
    if (count == 1) {
        return last;
    }
    return -1;
}

// Print the available ADT laboratory commands. No MLL changes happen here.
void labHelp() {
    cout << "add-parent ID SYMBOL RESOURCES AI NAME\n"
         << "delete-parent ID | find-parent ID | parents\n"
         << "add-child PARENT_ID CHILD_ID ARMIES NAME\n"
         << "delete-child PARENT_ID CHILD_ID | find-child ID\n"
         << "children PARENT_ID | list | transfer CHILD_ID FROM TO\n"
         << "help | back\n";
}

// Launch an isolated sandbox MLL so you can freely test every mandatory ADT operation
// (insert, delete, find, transfer) without breaking the fixed 29-territory game map.
void laboratory() {
    List L;
    createList(L);
    initializeLab(L);
    cout << "\nADT LABORATORY\n";
    labHelp();
    string cmd;

    // Command loop: keeps reading commands until the user types "back" or input stream ends.
    while (true) {
        cout << "ADT> ";
        if (!(cin >> cmd)) {
            break;
        }

        // Temporary input variables reused across the command branches below.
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
             * CS Note (mixing cin >> and getline):
             *   Input: "add-parent 4 I 50 0 Iron Pact"
             *   cin >> reads 4, 'I', 50, 0 and stops right BEFORE the space in front of "Iron Pact".
             *   getline() then grabs the rest of the line, producing " Iron Pact" (with a leading space).
             *   name.erase(0, 1) trims that single leading space.
             */
            if (cin >> id >> symbol >> resources >> ai && getline(cin, name)) {
                if (!name.empty() && name[0] == ' ') {
                    name.erase(0, 1);
                }
                // Reject blank names, negative resources, or AI values other than 0/1.
                if (name.empty() || resources < 0 || (ai != 0 && ai != 1)) {
                    cout << "Invalid nation data.\n";
                }
                // Enforce unique nation IDs before allocating a new parent node.
                else if (findParent(L, id) != nullptr) {
                    cout << "Parent insertion failed.\n";
                } else {
                    // (ai == 1) converts integer 1/0 into boolean true/false.
                    adrParent P = createParent({id, name, symbol, resources, ai == 1});
                    if (insertParent(L, P)) {
                        cout << "Parent inserted.\n";
                    } else {
                        // Safety cleanup: if insertion ever fails, free P so it does not leak memory.
                        delete P;
                        cout << "Parent insertion failed.\n";
                    }
                }
            }
        } else if (cmd == "delete-parent") {
            if (cin >> id) {
                // Deletes both the nation and every territory inside its child list.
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
            // Same cin >> + getline pattern as add-parent so territory names can have spaces.
            if (cin >> parent >> id >> armies && getline(cin, name)) {
                if (!name.empty() && name[0] == ' ') {
                    name.erase(0, 1);
                }
                if (name.empty() || armies < 1) {
                    cout << "Invalid territory data.\n";
                } else {
                    // Check both conditions before allocating: target parent must exist,
                    // and child ID must not already exist under ANY nation in L.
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
                // findParent returns nullptr if parent ID is invalid; deleteChild safely returns false.
                cout << (deleteChild(L, findParent(L, parent), id) ? "Child deleted.\n" : "Child not found.\n");
            }
        } else if (cmd == "find-child") {
            if (cin >> id) {
                // findChild searches all parents and writes the owning parent's address into P.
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
            // Moves an existing territory node from one parent's child list to another without new/delete.
            if (cin >> id >> from >> to) {
                cout << (transferTerritory(L, id, from, to) ? "Territory transferred.\n" : "Transfer failed.\n");
            }
        } else {
            cout << "Unknown command. Type help.\n";
        }

        // Stop cleanly if the input stream closed (e.g., Ctrl+Z on Windows or Ctrl+D on Linux).
        if (cin.eof()) {
            break;
        }
        /*
         * CS Note (Input Error Recovery):
         *   If the user types letters where an int is expected (e.g., "delete-parent abc"),
         *   cin enters a "fail" state and refuses to read anything else.
         *   1. cin.clear()  -> resets the error flag so cin works again.
         *   2. cin.ignore() -> throws away the rest of the bad line up to the newline '\n'.
         */
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
        }
    }

    // Free every parent and child allocated inside this sandbox before returning to main().
    clearList(L);
}

// Print the gameplay commands.
void gameHelp() {
    cout << "map | status | list | inspect ID\n"
         << "recruit ID AMOUNT | move FROM TO AMOUNT | attack FROM TO AMOUNT\n"
         << "tick | watch N | spectate N | color | help | back\n";
}

// Start a new playable game. Human controls Azure Union (ID 0).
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
     * Turn Flow:
     *   - recruit / move / attack do NOT advance the turn (you can chain multiple actions).
     *   - tick       -> advances 1 turn (income + AI nations act; Azure stays human-controlled).
     *   - watch N    -> runs N ticks while Azure stays idle.
     *   - spectate N -> runs N ticks with the AI taking over Azure as well.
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
            // Flip color on/off (true <-> false) and immediately redraw the map.
            color = !color;
            drawMap(L, tick, color);
        } else if (cmd == "inspect") {
            if (cin >> id) {
                inspectTerritory(L, id);
            }
        }
        // Nation ID 0 is hardcoded here because the human player always controls Azure Union.
        else if (cmd == "recruit") {
            if (cin >> id >> amount) {
                cout << (recruit(L, 0, id, amount) ? "Recruited.\n" : "Recruitment rejected.\n");
            }
        } else if (cmd == "move") {
            if (cin >> from >> to >> amount) {
                cout << (moveArmies(L, 0, from, to, amount) ? "Armies moved.\n" : "Movement rejected.\n");
            }
        } else if (cmd == "attack") {
            // attack() prints its own battle outcome when it returns true, so only print on false.
            if (cin >> from >> to >> amount && !attack(L, 0, from, to, amount)) {
                cout << "Attack rejected.\n";
            }
        } else if (cmd == "tick") {
            simulateTick(L, tick, false);
        } else if (cmd == "watch" || cmd == "spectate") {
            if (cin >> n) {
                // Clamp multi-turn fast-forward to 1-100 ticks so the terminal isn't flooded.
                if (n < 1 || n > 100) {
                    cout << "Enter 1 to 100 ticks.\n";
                } else {
                    for (int i = 0; i < n; i++) {
                        // (cmd == "spectate") evaluates to true for spectate, false for watch.
                        simulateTick(L, tick, cmd == "spectate");
                        drawMap(L, tick, color);
                        // Stop fast-forwarding immediately if someone wins mid-loop.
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
        // Recover from bad arguments (e.g., typing "attack a b c" instead of numbers).
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
        }

        // End condition 1: only one competing nation owns territories -> declare winner.
        int w = winner(L);
        if (w != -1) {
            cout << findParent(L, w)->info.name << " wins!\n";
            break;
        }
        // End condition 2: human player (Azure, ID 0) lost all territories -> game over.
        if (findParent(L, 0)->firstChild == nullptr) {
            cout << "Azure Union eliminated.\n";
            break;
        }
    }

    // Free the entire game MLL before returning to the main menu.
    clearList(L);
}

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