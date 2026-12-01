#pragma once
#include "Units.h"

class UnitFactory {
public:
    virtual Unit* createInfantry(int x, int y) const = 0;
    virtual Unit* createArcher(int x, int y) const = 0;
    virtual Unit* createMage(int x, int y) const = 0;
    virtual Unit* createFlying(int x, int y) const = 0;
    virtual ~UnitFactory() = default;
};
class ForestFactory : public UnitFactory {
public:
    Unit* createInfantry(int x, int y) const override { return new DwarfGuard(x, y); }
    Unit* createArcher(int x, int y) const override { return new ElfRanger(x, y); }
    Unit* createMage(int x, int y) const override { return new ElfHealer(x, y); }
    Unit* createFlying(int x, int y) const override { return new Griffin(x, y); }
};