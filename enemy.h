#ifndef ENEMY_H
#define ENEMY_H

#include <string>

struct Enemy {
    std::string name;
    int hp;
    int damage;
    bool poisoned = false;
    bool stunned  = false;
};

#endif

