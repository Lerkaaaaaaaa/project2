#pragma once
#include "Unit.h"
#include "TerrainProxy.h"
#include "NeutralObject.h"
#include "Observer.h"

class TerrainMap : public IObserver {
private:
    int width, height;
    TerrainProxy** terrains;
    NeutralObject** neutrals;

    Unit** units;
    int unitsCount;
    int unitsCapacity;

    void resizeUnits();
public:
    TerrainMap(int w, int h);
    ~TerrainMap();

    TerrainMap(const TerrainMap&) = delete;
    TerrainMap& operator=(const TerrainMap&) = delete;

    void addUnit(Unit* unit, int x, int y);
    Unit* getUnit(int x, int y);
    Terrain* getTerrain(int x, int y);
    void setTerrain(int x, int y, Terrain* t);

    void addNeutralObject(NeutralObject* obj, int x, int y);
    NeutralObject* getNeutralObject(int x, int y);

    void onUnitEvent(const UnitEvent& event) override;
};
