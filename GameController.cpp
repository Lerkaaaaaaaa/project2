#include "GameController.h"
#include <iostream>

using namespace std;

GameController::GameController() {
    factory = new ForestFactory();
    base = new Base(1000, 5, factory);
    map = new TerrainMap(10, 10);
}

GameController::~GameController() {
    delete map;
    delete base;
    delete factory;
}
void GameController::run() {
    cout << "Старт игры" << endl;
    try {
        Unit* u1 = base->createUnit(UnitType::Infantry, 0, 0);
        Unit* u2 = base->createUnit(UnitType::Archer, 1, 0);
        Unit* u3 = base->createUnit(UnitType::Mage, 2, 0);
        Unit* u4 = base->createUnit(UnitType::Flying, 3, 0);

        map->addUnit(u1, 0, 0);
        map->addUnit(u2, 1, 0);
        map->addUnit(u3, 2, 0);
        map->addUnit(u4, 3, 0);

        cout << "\n Ландшафт " << endl;
        map->setTerrain(3, 1, new Mountains());
        map->setTerrain(1, 1, new Forest());

        Terrain* mountains = map->getTerrain(3, 1);
        Terrain* forest = map->getTerrain(1, 1);

        cout << "Пехота на горе: " << (mountains->isPassable(*u1) ? "Да" : "Нет") << endl;
        cout << "Грифон на горе: " << (mountains->isPassable(*u4) ? "Да" : "Нет") << endl;
        cout << "Бонус защиты в лесу для лучника: " << forest->getDefenseBonus(*u2) << endl;

        cout << "\n Нейтральные объекты " << endl;
        Trap trap;
        Altar altar;
        TreasureChest chest(base);

        *u1 - trap;
        *u2 + chest;
        *u3* altar;

        *u1 - trap;

        cout << "\n Бой юнит-юнит " << endl;
        cout << "Лучник атакует пехоту!" << endl;
        u2->attack(*u1);
        cout << "Состояние пехоты: " << *u1 << endl;

        cout << "\n Смерть и освобождение лимита " << endl;
        u1->takeDamage(999);

        cout << "Юнитов осталось в базе: " << base->getUnitCount() << endl;
        cout << "Уничтожено юнитов: " << base->getDestroyedCount() << endl;

    }
    catch (const std::exception& e) {
        cerr << "Ошибка выполнения: " << e.what() << endl;
    }

    cout << "Конец игры" << endl;
}