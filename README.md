# Cybertron War — Turn-Based Battle in C++

A console battle between two robots, each with its own arsenal. Every turn a fighter picks a weapon; each weapon has its own damage and hit chance, so high-damage weapons miss more often.

| Fighter | Weapons (damage / hit chance) |
|---|---|
| Hero | Ion Rifle (6 / 100%) · Energon Swords (12 / 80%) · Shoulder Cannon (45 / 25%) |
| Villain | Fusion Cannon (9 / 90%) · Fusion Sword (18 / 70%) · Tank Mode (60 / 15%) |

## Concepts practised

Classes and inheritance · virtual functions (polymorphism) · dynamic memory with destructors · random numbers

## Build and run

```bash
g++ -std=c++17 -o cybertron main.cpp
./cybertron
```
