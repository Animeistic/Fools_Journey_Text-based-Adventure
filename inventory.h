#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <string>

struct Weapon {
    std::string name;
    int damage;
};

class Inventory {
public:
    void addItem(const std::string& item);
    bool hasItem(const std::string& item);   // ← ADD THIS
    void addWeapon(const Weapon& w);
    Weapon getWeapon();
    void show();

    std::vector<std::string> items;
    std::vector<Weapon> weapons;
};

#endif
