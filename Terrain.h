#pragma once
#include "Unit.h"

class Terrain {
public:
    virtual bool isPassable(Unit& unit) const = 0;
    virtual float getSpeedModifier(Unit& unit) const = 0;
    virtual float getDefenseBonus(Unit& unit) const = 0;
    virtual ~Terrain() = default;
};
class Plains : public Terrain {
public:
    bool isPassable(Unit& unit) const override { return true; }
    float getSpeedModifier(Unit& unit) const override { return 1.0f; }
    float getDefenseBonus(Unit& unit) const override { return 0.0f; }
};
class Forest : public Terrain {
public:
    bool isPassable(Unit& unit) const override { return true; }
    float getSpeedModifier(Unit& unit) const override { return 0.5f; }
    float getDefenseBonus(Unit& unit) const override { return 0.2f; }
};

class Swamp : public Terrain {
public:
    bool isPassable(Unit& unit) const override { return true; }
    float getSpeedModifier(Unit& unit) const override { return 0.25f; }
    float getDefenseBonus(Unit& unit) const override { return 0.0f; }
};

class Mountains : public Terrain {
public:
    bool isPassable(Unit& unit) const override { return unit.getType() == UnitType::Flying; }
    float getSpeedModifier(Unit& unit) const override { return 1.0f; }
    float getDefenseBonus(Unit& unit) const override { return 0.0f; }
};
