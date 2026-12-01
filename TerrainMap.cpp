#include "TerrainMap.h"
#include <stdexcept>
#include <algorithm> 
#include <iostream>

TerrainMap::TerrainMap(int w, int h) : width(w), height(h) {
    int size = width * height;
    terrains = new TerrainProxy * [size];
    neutrals = new NeutralObject * [size];

    for (int i = 0; i < size; ++i) {
        terrains[i] = new TerrainProxy(new Plains());
        neutrals[i] = nullptr;
    }
    units = nullptr;
    unitsCount = 0;
    unitsCapacity = 0;
}
TerrainMap::~TerrainMap() {
    int size = width * height;
    for (int i = 0; i < size; ++i) {
        delete terrains[i];
        if (neutrals[i]) delete neutrals[i];
    }
    delete[] terrains;
    delete[] neutrals;
    delete[] units;
}
void TerrainMap::resizeUnits() {
    unitsCapacity = (unitsCapacity == 0) ? 2 : unitsCapacity * 2;
    Unit** newArr = new Unit * [unitsCapacity];
    for (int i = 0; i < unitsCount; ++i) newArr[i] = units[i];
    delete[] units;
    units = newArr;
}
void TerrainMap::addUnit(Unit* unit, int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Координаты юнита за пределами карты");
    }
    if (getUnit(x, y) != nullptr) {
        throw std::runtime_error("Клетка уже занята другим юнитом");
    }

    unit->setPosition(x, y);
    if (unitsCount >= unitsCapacity) resizeUnits();
    units[unitsCount++] = unit;
    unit->subscribe(this);
}

Unit* TerrainMap::getUnit(int x, int y) {
    for (int i = 0; i < unitsCount; ++i) {
        if (units[i]->getX() == x && units[i]->getY() == y)
            return units[i];
    }
    return nullptr;
}

Terrain* TerrainMap::getTerrain(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) return nullptr;
    return terrains[y * width + x];
}

void TerrainMap::setTerrain(int x, int y, Terrain* t) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Координаты ландшафта за пределами карты");
    }
    int index = y * width + x;
    delete terrains[index];
    terrains[index] = new TerrainProxy(t);
}

void TerrainMap::addNeutralObject(NeutralObject* obj, int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Координаты объекта за пределами карты");
    }
    neutrals[y * width + x] = obj;
}

NeutralObject* TerrainMap::getNeutralObject(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) return nullptr;
    return neutrals[y * width + x];
}
void TerrainMap::onUnitEvent(const UnitEvent& event) {
    if (event.type == UnitEventType::Destroyed) {
        Unit** newEnd = std::remove_if(units, units + unitsCount,
            [&](Unit* u) {
                return u->getId() == event.unitId;
            });
        unitsCount = static_cast<int>(newEnd - units);
        cout << "Карта: юнит " << event.unitId << " удален с карты" << endl;
    }
}