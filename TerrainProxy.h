#pragma once
#include "Terrain.h"

class TerrainProxy : public Terrain {
private:
    Terrain* realTerrain;
public:
    TerrainProxy(Terrain* t) : realTerrain(t) {}
    ~TerrainProxy() override { delete realTerrain; }

    bool isPassable(Unit& unit) const override;
    float getSpeedModifier(Unit& unit) const override;
    float getDefenseBonus(Unit& unit) const override;
};
