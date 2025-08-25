#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;


class Weapon {
protected:
    string name;
    int damage;
    double accuracy; // probability
public:
    Weapon(string n, int d, double a) : name(n), damage(d), accuracy(a) {}
    virtual ~Weapon() {}

    virtual bool attack() {
        int chance = rand() % 100 + 1;
        return chance <= accuracy; // hit or miss
    }

    int getDamage() const { return damage; }
    string getName() const { return name; }
};

//superclass inherited by optimus and megatron
class Character {
protected:
    string name;
    int health;
    vector<Weapon*> weapons;
public:
    Character(string n) : name(n), health(100) {}
    virtual ~Character() {
        for(auto w : weapons) delete w;
    }

    virtual void attack(Character &opponent) {
        int choice = rand() % weapons.size();
        Weapon* w = weapons[choice];

        cout << name << " attacks with " << w->getName() << " ... ";
        if (w->attack()) {
            opponent.takeDamage(w->getDamage());
            cout << "Hit! " << opponent.getName() << " health = "
                 << opponent.getHealth() << endl;
        } else {
            cout << "Missed!" << endl;
        }
    }

    void takeDamage(int dmg) {
        health -= dmg;
        if(health < 0) health = 0;
    }

    bool isAlive() const { return health > 0; }
    string getName() const { return name; }
    int getHealth() const { return health; }
};

// Optimus Prime
class OptimusPrime : public Character {
public:
    OptimusPrime() : Character("Optimus Prime") {
        weapons.push_back(new Weapon("Ion Rifle", 6, 100));
        weapons.push_back(new Weapon("Energon Swords", 12, 80));
        weapons.push_back(new Weapon("Shoulder Cannon", 45, 25));
    }
};

// Megatron
class Megatron : public Character {
public:
    Megatron() : Character("Megatron") {
        weapons.push_back(new Weapon("Fusion Cannon", 9, 90));
        weapons.push_back(new Weapon("Fusion Sword", 18, 70));
        weapons.push_back(new Weapon("Tank Mode", 60, 15));
    }
};

int main() {
    srand(time(0));
    OptimusPrime optimus;
    Megatron megatron;

    cout << "The War for Cybertron begins!\n\n";

    bool optimusTurn = true;
    while(optimus.isAlive() && megatron.isAlive()) { // as switch
        if(optimusTurn) {
            optimus.attack(megatron);
        } else {
            megatron.attack(optimus);
        }
        optimusTurn = !optimusTurn;
        cout << "=============================\n";
    }

    cout << "Fight Over!\n";
    if(optimus.isAlive())
        cout << "Optimus Prime wins\n";
    else
        cout << "Megatron wins\n";

    return 0;
}
