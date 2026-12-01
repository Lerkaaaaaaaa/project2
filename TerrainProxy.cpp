#include "TerrainProxy.h"
#include <iostream>

using namespace std;
bool TerrainProxy::isPassable(Unit& unit) const {
    if (unit.getType() == UnitType::Flying) {
        cout << "(Proxy) Юнит летит,рельеф не важен" << endl;
        return true;
    }
    return realTerrain->isPassable(unit);
}
float TerrainProxy::getSpeedModifier(Unit& unit) const {
    if (unit.getType() == UnitType::Flying) return 1.0f;
    return realTerrain->getSpeedModifier(unit);
}
float TerrainProxy::getDefenseBonus(Unit& unit) const {
    if (unit.getType() == UnitType::Flying) return 0.0f;
    return realTerrain->getDefenseBonus(unit);
}