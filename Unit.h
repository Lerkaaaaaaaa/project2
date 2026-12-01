#pragma once
#include <iostream>
#include "UnitTypeInfo.h"
#include "Observer.h"

class Unit : public IObservable {
protected:
    int id;
    int currentHealth;
    int currentAttack;
    int currentArmor;
    int x;
    int y;
    UnitTypeInfo* info;

    IObserver** observers;
    int observersCount;
    int observersCapacity;
    static int nextId;
    void resizeObservers();

public:
    Unit(UnitTypeInfo* info, int startX, int startY);
    Unit(const Unit& other); 
    virtual ~Unit();

    Unit& operator=(const Unit&) = delete;
    void setPosition(int newX, int newY);
    int getX() const;
    int getY() const;
    int getHealth() const;
    int getId() const;
    UnitType getType() const;
    int getAttack() const;
    int getArmor() const;
    int getMaxHealth() const;

    void subscribe(IObserver* observer) override;
    void unsubscribe(IObserver* observer) override;
    void notify(const UnitEvent& event) override;

    virtual void move(int newX, int newY) = 0;
    virtual void attack(Unit& target) = 0;
    virtual void takeDamage(int amount);
    void heal(int amount);
    void boostAttack(int amount);
    virtual Unit* clone() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Unit& unit);
};
inline std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << "Unit[" << unit.id << "] HP: " << unit.currentHealth
        << "/" << unit.info->getMaxHealth() << ", Armor: " << unit.currentArmor;
    return os;
}
