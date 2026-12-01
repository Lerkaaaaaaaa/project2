#pragma once
#include "Base.h"
#include "TerrainMap.h"
#include "UnitFactory.h"

class GameController {
private:
    UnitFactory* factory;
    Base* base;
    TerrainMap* map;

public:
    GameController();
    ~GameController();
    void run();
};
