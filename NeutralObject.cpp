#include "NeutralObject.h"
#include "Base.h"

void ResourceStrategy::apply(Unit& unit) {
    if (base) {
        cout << "Сундук открыт! База получает 100 ресурсов" << endl;
        base->addResources(100);
    }
}