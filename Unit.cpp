#include "Unit.h"
#include <stdexcept>
#include <algorithm> 

int Unit::nextId = 1;
Unit::Unit(UnitTypeInfo* info, int startX, int startY)
    : info(info), x(startX), y(startY) {
    if (startX < 0 || startY < 0) {
        throw std::invalid_argument("Координаты не могут быть отрицательными");
    }
    this->id = nextId++;
    this->currentHealth = info->getMaxHealth();
    this->currentAttack = info->getBaseAttack();
    this->currentArmor = info->getBaseArmor();
    this->observers = nullptr;
    this->observersCount = 0;
    this->observersCapacity = 0;
}
Unit::Unit(const Unit& other)
    : info(other.info), x(other.x), y(other.y) {
    this->id = nextId++;
    this->currentHealth = other.currentHealth;
    this->currentAttack = other.currentAttack;
    this->currentArmor = other.currentArmor;

    this->observers = nullptr;
    this->observersCount = 0;
    this->observersCapacity = 0;
}
Unit::~Unit() {
    delete[] observers;
}
void Unit::resizeObservers() {
    observersCapacity = (observersCapacity == 0) ? 2 : observersCapacity * 2;
    IObserver** newArr = new IObserver * [observersCapacity];
    for (int i = 0; i < observersCount; ++i) {
        newArr[i] = observers[i];
    }
    delete[] observers;
    observers = newArr;
}
void Unit::setPosition(int newX, int newY) {
    if (newX < 0 || newY < 0) {
        throw std::invalid_argument("Координаты не могут быть отрицательными");
    }
    this->x = newX;
    this->y = newY;
}

int Unit::getX() const { return x; }
int Unit::getY() const { return y; }
int Unit::getHealth() const { return currentHealth; }
int Unit::getId() const { return id; }
int Unit::getAttack() const { return currentAttack; }
int Unit::getArmor() const { return currentArmor; }
UnitType Unit::getType() const { return info->getType(); }
int Unit::getMaxHealth() const { return info->getMaxHealth(); }

void Unit::subscribe(IObserver* observer) {
    if (!observer) return;
    for (int i = 0; i < observersCount; ++i) {
        if (observers[i] == observer) return;
    }
    if (observersCount >= observersCapacity) {
        resizeObservers();
    }
    observers[observersCount++] = observer;
}
void Unit::unsubscribe(IObserver* observer) {
    IObserver** newEnd = std::remove_if(observers, observers + observersCount,
        [&](IObserver* obs) {
            return obs == observer;
        });
    observersCount = static_cast<int>(newEnd - observers);
}
void Unit::notify(const UnitEvent& event) {
    for (int i = 0; i < observersCount; ++i) {
        if (observers[i]) observers[i]->onUnitEvent(event);
    }
}
void Unit::heal(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Количество лечения не может быть отрицательным");
    }
    currentHealth += amount;
    if (currentHealth > info->getMaxHealth())
        currentHealth = info->getMaxHealth();
}
void Unit::boostAttack(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Увеличение атаки не может быть отрицательным");
    }
    currentAttack += amount;
}
void Unit::takeDamage(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Урон не может быть отрицательным");
    }
    currentHealth -= amount;
    notify({ UnitEventType::Damaged, id, amount, std::chrono::system_clock::now() });
    if (currentHealth <= 0) {
        currentHealth = 0;
        notify({ UnitEventType::Destroyed, id, 0, std::chrono::system_clock::now() });
    }
}