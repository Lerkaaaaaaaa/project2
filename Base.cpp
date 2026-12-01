#include "Base.h"
#include <iostream>
#include <algorithm> 

using namespace std;
Base::Base(int hp, int maxU, UnitFactory* f)
    : health(hp), maxUnits(maxU), resources(0), factory(f) {
    units = nullptr;
    unitsCount = 0;
    unitsCapacity = 0;
    destroyedIds = nullptr;
    destroyedCount = 0;
    destroyedCapacity = 0;
}
Base::~Base() {
    for (int i = 0; i < unitsCount; ++i) {
        delete units[i];
    }
    delete[] units;
    delete[] destroyedIds;
}
void Base::resizeUnits() {
    unitsCapacity = (unitsCapacity == 0) ? 2 : unitsCapacity * 2;
    Unit** newArr = new Unit * [unitsCapacity];
    for (int i = 0; i < unitsCount; ++i) newArr[i] = units[i];
    delete[] units;
    units = newArr;
}

void Base::resizeDestroyed() {
    destroyedCapacity = (destroyedCapacity == 0) ? 2 : destroyedCapacity * 2;
    int* newArr = new int[destroyedCapacity];
    for (int i = 0; i < destroyedCount; ++i) newArr[i] = destroyedIds[i];
    delete[] destroyedIds;
    destroyedIds = newArr;
}

Unit* Base::createUnit(UnitType type, int x, int y) {
    if (unitsCount >= maxUnits) {
        cout << "База переполнена!Нельзя создать юнита" << endl;
        return nullptr;
    }

    Unit* newUnit = nullptr;
    switch (type) {
    case UnitType::Infantry: newUnit = factory->createInfantry(x, y); break;
    case UnitType::Archer:   newUnit = factory->createArcher(x, y); break;
    case UnitType::Mage:     newUnit = factory->createMage(x, y); break;
    case UnitType::Flying:   newUnit = factory->createFlying(x, y); break;
    }

    if (newUnit) {
        if (unitsCount >= unitsCapacity) resizeUnits();
        units[unitsCount++] = newUnit;
        newUnit->subscribe(this);
        newUnit->notify({ UnitEventType::Created, newUnit->getId(), 0, std::chrono::system_clock::now() });
    }
    return newUnit;
}

void Base::removeUnit(int id) {
    Unit** newEnd = std::remove_if(units, units + unitsCount,
        [&](Unit* u) {
            if (u->getId() == id) {
                delete u;
                return true;
            }
            return false;
        });
    unitsCount = newEnd - units;
}
void Base::addResources(int amount) {
    resources += amount;
    cout << "Ресурсы базы: " << resources << endl;
}
void Base::onUnitEvent(const UnitEvent& event) {
    if (event.type == UnitEventType::Destroyed) {
        cout << "База узнала о смерти юнита" << event.unitId << endl;
        if (destroyedCount >= destroyedCapacity) resizeDestroyed();
        destroyedIds[destroyedCount++] = event.unitId;
        removeUnit(event.unitId);
    }
    else if (event.type == UnitEventType::Damaged) {
        cout << "База: юнит " << event.unitId << " получил " << event.damage << " урона" << endl;
    }
}
int Base::getUnitCount() const { return unitsCount; }
int Base::getResources() const { return resources; }