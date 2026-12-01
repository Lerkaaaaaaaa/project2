#pragma once
#include "Unit.h"
#include "UnitFactory.h"
#include "Observer.h"

class Base : public IObserver {
private:
    int health;
    int maxUnits;
    int resources;
    UnitFactory* factory;

    Unit** units;
    int unitsCount;
    int unitsCapacity;

    int* destroyedIds;
    int destroyedCount;
    int destroyedCapacity;

    void resizeUnits();
    void resizeDestroyed();

public:
    Base(int hp, int maxU, UnitFactory* f);
    ~Base();

    Base(const Base&) = delete;
    Base& operator=(const Base&) = delete;

    Unit* createUnit(UnitType type, int x, int y);
    void removeUnit(int id);
    void addResources(int amount);
    void onUnitEvent(const UnitEvent& event) override;

    int getUnitCount() const;
    int getResources() const;
    int getDestroyedCount() const { return destroyedCount; }
};
