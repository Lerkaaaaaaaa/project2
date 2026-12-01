#pragma once
#include "Unit.h"
#include <iostream>

using namespace std;
class Base;

class InteractionStrategy {
public:
    virtual void apply(Unit& unit) = 0;
    virtual ~InteractionStrategy() = default;
};
class AttackBoostStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "Атака юнита" << unit.getId() << " увеличена!" << endl;
        unit.boostAttack(10);
    }
};
class HealthRestoreStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "Здоровье юнита" << unit.getId() << " восстановлено!" << endl;
        unit.heal(50);
    }
};
class DamageStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "Юнит " << unit.getId() << " получил урон от ловушки!" << endl;
        unit.takeDamage(20);
    }
};

class ResourceStrategy : public InteractionStrategy {
private:
    Base* base;
public:
    ResourceStrategy(Base* b) : base(b) {}
    void apply(Unit& unit) override;
};

class NeutralObject {
protected:
    InteractionStrategy* strategy;
    bool isUsed;
public:
    NeutralObject(InteractionStrategy* s) : strategy(s), isUsed(false) {}
    virtual ~NeutralObject() { delete strategy; }

    virtual void interact(Unit& unit) {
        if (isUsed) {
            cout << "Объект уже использован!" << endl;
            return;
        }
        if (strategy) strategy->apply(unit);
        isUsed = true;
    }
};
class TreasureChest : public NeutralObject {
public:
    TreasureChest(Base* base) : NeutralObject(new ResourceStrategy(base)) {}
};
class Trap : public NeutralObject {
public:
    Trap() : NeutralObject(new DamageStrategy()) {}
};

class Altar : public NeutralObject {
public:
    Altar() : NeutralObject(nullptr) {}
    void interact(Unit& unit) override {
        if (isUsed) {
            cout << "Алтарь уже использован!" << endl;
            return;
        }
        if (strategy) delete strategy;
        if (unit.getType() == UnitType::Mage || unit.getType() == UnitType::Archer) {
            strategy = new HealthRestoreStrategy();
        }
        else {
            strategy = new AttackBoostStrategy();
        }
        strategy->apply(unit);
        isUsed = true;
    }
};
inline Unit& operator+(Unit& unit, TreasureChest& chest) { chest.interact(unit); return unit; }
inline Unit& operator-(Unit& unit, Trap& trap) { trap.interact(unit); return unit; }
inline Unit& operator*(Unit& unit, Altar& altar) { altar.interact(unit); return unit; }
