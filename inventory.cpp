#include "inventory.h"
#include <iostream>

using namespace std;

void Inventory::addItem(const string& item) {
    items.push_back(item);
}

bool Inventory::hasItem(const string& item) {   // ← ADD THIS
    for (auto& i : items) {
        if (i == item)
            return true;
    }
    return false;
}

void Inventory::addWeapon(const Weapon& w) {
    weapons.push_back(w);
}

Weapon Inventory::getWeapon() {
    if (weapons.empty())
        return {"Fists", 2};
    return weapons[0];
}

void Inventory::show() {
    cout << "Items:\n";
    for (auto& i : items)
        cout << "- " << i << endl;

    cout << "Weapons:\n";
    for (auto& w : weapons)
        cout << "- " << w.name << " (+" << w.damage << " dmg)\n";
}
