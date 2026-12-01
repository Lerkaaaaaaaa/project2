#pragma once
#include "Unit.h"
#include <algorithm>

class Infantry : public Unit {
public:
    Infantry(int x, int y) : Unit(UnitTypeInfo::getInfo(UnitType::Infantry), x, y) {}
    void move(int newX, int newY) override { setPosition(newX, newY); }
    void attack(Unit& target) override {
        int damage = std::max(0, currentAttack - target.getArmor());
        target.takeDamage(damage);
    }
    Unit* clone() const override { return new Infantry(*this); }
};

class Archer : public Unit {
public:
    Archer(int x, int y) : Unit(UnitTypeInfo::getInfo(UnitType::Archer), x, y) {}
    void move(int newX, int newY) override { setPosition(newX, newY); }
    void attack(Unit& target) override {
        int damage = std::max(0, currentAttack - target.getArmor());
        target.takeDamage(damage);
    }
    Unit* clone() const override { return new Archer(*this); }
};
class Mage : public Unit {
public:
    Mage(int x, int y) : Unit(UnitTypeInfo::getInfo(UnitType::Mage), x, y) {}
    void move(int newX, int newY) override { setPosition(newX, newY); }
    void attack(Unit& target) override {
        int damage = std::max(0, currentAttack - target.getArmor());
        target.takeDamage(damage);
    }
    Unit* clone() const override { return new Mage(*this); }
};
class FlyingUnit : public Unit {
public:
    FlyingUnit(int x, int y) : Unit(UnitTypeInfo::getInfo(UnitType::Flying), x, y) {}
    void move(int newX, int newY) override { setPosition(newX, newY); }
    void attack(Unit& target) override {
        int damage = std::max(0, currentAttack - target.getArmor());
        target.takeDamage(damage);
    }
    Unit* clone() const override { return new FlyingUnit(*this); }
};
class DwarfGuard : public Infantry {
public:
    DwarfGuard(int x, int y) : Infantry(x, y) {}
};
class ElfRanger : public Archer {
public:
    ElfRanger(int x, int y) : Archer(x, y) {}
};
class ElfHealer : public Mage {
public:
    ElfHealer(int x, int y) : Mage(x, y) {}
};
class Griffin : public FlyingUnit {
public:
    Griffin(int x, int y) : FlyingUnit(x, y) {}
};
