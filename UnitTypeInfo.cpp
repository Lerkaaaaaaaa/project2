#include "UnitTypeInfo.h"

UnitTypeInfo::UnitTypeInfo(int hp, int atk, int spd, int arm, UnitType t)
    : maxHealth(hp), baseAttack(atk), baseSpeed(spd), baseArmor(arm), type(t) {
}
UnitTypeInfo* UnitTypeInfo::getInfo(UnitType type) {
    static UnitTypeInfo infantry(200, 15, 1, 10, UnitType::Infantry);
    static UnitTypeInfo archer(80, 35, 2, 2, UnitType::Archer);
    static UnitTypeInfo mage(60, 10, 1, 0, UnitType::Mage);
    static UnitTypeInfo flying(90, 20, 3, 5, UnitType::Flying);

    switch (type) {
    case UnitType::Infantry:
        return &infantry;
    case UnitType::Archer:
        return &archer;
    case UnitType::Mage:
        return &mage;
    case UnitType::Flying:
        return &flying;
    default:
        return nullptr;
    }
}