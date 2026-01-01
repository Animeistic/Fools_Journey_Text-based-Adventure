#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

#include "inventory.h"
#include "combat.h"
#include "enemy.h"

using namespace std;

/* ================= SAVE / LOAD ================= */

void saveGame(int hp, Inventory& inv) {
    ofstream file("save.txt");

    file << hp << endl;

    file << inv.items.size() << endl;
    for (auto& i : inv.items)
        file << i << endl;

    file << inv.weapons.size() << endl;
    for (auto& w : inv.weapons)
        file << w.name << " " << w.damage << endl;

    file.close();
}

void loadGame(int& hp, Inventory& inv) {
    ifstream file("save.txt");
    if (!file) return;

    int count;
    file >> hp;

    file >> count;
    inv.items.clear();
    for (int i = 0; i < count; i++) {
        string item;
        file >> item;
        inv.items.push_back(item);
    }

    file >> count;
    inv.weapons.clear();
    for (int i = 0; i < count; i++) {
        Weapon w;
        file >> w.name >> w.damage;
        inv.weapons.push_back(w);
    }

    file.close();
}

/* ================= DIALOGUE ================= */

void talk(const string& npc, Inventory& inv) {
    int c;

    if (npc == "OldMan") {
        cout << "\nOld Man: 'This village rotted from inside.'\n";
        cout << "1. What caused it?\n";
        cout << "2. Who are you?\n";
        cin >> c;

        if (c == 1)
            cout << "Old Man: 'Poisoned wells. Fear did the rest.'\n";
        else
            cout << "Old Man: 'Someone who stayed when others ran.'\n";
    }

    if (npc == "Merchant") {
        cout << "\nMerchant: 'Steel is cheaper than regret.'\n";
        cout << "1. Take dagger\n";
        cout << "2. Ask about monsters\n";
        cin >> c;

        if (c == 1) {
            inv.addWeapon({"Dagger", 4});
            cout << "You received a Dagger.\n";
        } else {
            cout << "Merchant: 'They poison… then wait.'\n";
        }
    }

    if (npc == "Guard") {
        cout << "\nWounded Guard: 'North is death.'\n";
        cout << "1. Why?\n";
        cout << "2. Leave him\n";
        cin >> c;

        if (c == 1)
            cout << "Guard: 'Something thinks up there.'\n";
        else
            cout << "The guard turns away in shame.\n";
    }
}

/* ================= MAIN ================= */

int main() {
    srand(time(0));

    Inventory inv;
    int hp = 30;

    loadGame(hp, inv);

    cout << "=== ASHFALL VILLAGE ===\n";
    cout << "Your HP: " << hp << "\n\n";

    cout << "You arrive at a ruined village.\n";
    cout << "The silence feels intentional.\n\n";

    cout << "Who do you approach?\n";
    cout << "1. Old man by the well\n";
    cout << "2. Traveling merchant\n";
    cout << "3. Wounded guard\n";
    cout << "Choice: ";

    int npcChoice;
    cin >> npcChoice;

    if (npcChoice == 1) talk("OldMan", inv);
    if (npcChoice == 2) talk("Merchant", inv);
    if (npcChoice == 3) talk("Guard", inv);

    cout << "\nYou move deeper into the village.\n";
    cout << "1. Enter abandoned house\n";
    cout << "2. Go north (dangerous)\n";
    cout << "Choice: ";

    int room;
    cin >> room;

    if (room == 1) {
        cout << "\nInside the house you find a potion.\n";
        inv.addItem("Potion");
    }

    if (room == 2) {
        Enemy stalker = {"Stalker", 25, 7};
        stalker.poisoned = true;

        cout << "\nA Stalker emerges from the shadows!\n";
        if (!fight(hp, inv, stalker)) {
            cout << "\nYou fall. The village remains silent.\n";
            return 0;
        }
        cout << "The creature collapses.\n";
    }

    cout << "\nYou survived Ashfall.\n";
    inv.show();

    saveGame(hp, inv);
    cout << "\nGame saved.\n";

    cout << "\n--- END OF DEMO ---\n";
    return 0;
}


