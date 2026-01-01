#include "combat.h"
#include <iostream>
#include <cstdlib>

using namespace std;

bool fight(int& playerHP, Inventory& inv, Enemy enemy) {
    Weapon weapon = inv.getWeapon();

    while (playerHP > 0 && enemy.hp > 0) {

        /* -------- PLAYER TURN -------- */
        cout << "\nYour turn:\n";
        cout << "1. Attack\n";
        cout << "2. Heavy Attack (high dmg, miss chance)\n";
        cout << "3. Use Potion\n";
        cout << "4. Try to Stun\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            int dmg = weapon.damage + rand() % 4;
            enemy.hp -= dmg;
            cout << "You strike for " << dmg << " damage.\n";
        }
        else if (choice == 2) {
            if (rand() % 2 == 0) {
                int dmg = weapon.damage + 6;
                enemy.hp -= dmg;
                cout << "Heavy hit! " << dmg << " damage.\n";
            } else {
                cout << "You missed!\n";
            }
        }
        else if (choice == 3) {
            if (inv.hasItem("Potion")) {
                playerHP += 10;
                cout << "You drink a potion. +10 HP\n";
            } else {
                cout << "No potion!\n";
            }
        }
        else if (choice == 4) {
            if (rand() % 3 == 0) {
                enemy.stunned = true;
                cout << "Enemy stunned!\n";
            } else {
                cout << "Stun failed.\n";
            }
        }

        if (enemy.hp <= 0) break;

        /* -------- STATUS EFFECTS -------- */
        if (enemy.poisoned) {
            enemy.hp -= 2;
            cout << enemy.name << " suffers poison damage.\n";
        }

        /* -------- ENEMY TURN -------- */
        if (enemy.stunned) {
            cout << enemy.name << " is stunned and skips turn!\n";
            enemy.stunned = false;
        } else {
            int dmg = rand() % enemy.damage + 1;
            playerHP -= dmg;
            cout << enemy.name << " hits you for " << dmg << " damage.\n";
        }

        cout << "Your HP: " << playerHP
             << " | " << enemy.name << " HP: " << enemy.hp << "\n";
    }

    return playerHP > 0;
}
