#ifndef CHARACTER_H
#define CHARACTER_H

class Character {
protected:
    int health;
public:
    Character(int hp) : health(hp) {}
    virtual ~Character() = default;
    virtual void takeDamage(int dmg) { health -= dmg; }
    bool isAlive() const { return health > 0; }
    int getHealth() const { return health; }
};

#endif
