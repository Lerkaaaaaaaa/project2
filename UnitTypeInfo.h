#pragma once

enum class UnitType {
    Infantry,
    Archer,
    Mage,
    Flying
};
class UnitTypeInfo {
private:
    int maxHealth;
    int baseAttack;
    int baseSpeed;
    int baseArmor;
    UnitType type; 

public:
    UnitTypeInfo(int hp, int atk, int spd, int arm, UnitType t);
    int getMaxHealth() const { return maxHealth; }
    int getBaseAttack() const { return baseAttack; }
    int getBaseSpeed() const { return baseSpeed; }
    int getBaseArmor() const { return baseArmor; }
    UnitType getType() const { return type; } 

    static UnitTypeInfo* getInfo(UnitType type);
};