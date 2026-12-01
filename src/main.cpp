#include "observation_tree.hpp"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << "Вариант 15. Наблюдения\n" << std::setprecision(6);

    {
        ObservationTree tree;
        tree.add(Observation("Москва", -5, 80));
        tree.add(Observation("Архангельск", -15, 75));
        tree.add(Observation("Сочи", 5, 65));
        tree.add(Observation("Мурманск", -20, 85));
        tree.add(Observation("Казань", -10, 70));
        tree.add(Observation("Воронеж", 0, 60));
        tree.add(Observation("Краснодар", 10, 55));

        AllObservations all;
        TemperatureBelow frost(0);

        std::cout << "\nПо возрастанию температуры:\n" << tree.select(all);
        std::cout << "\nВ обратном порядке:\n" << tree.select(all, true);
        std::cout << "Высота дерева: " << tree.height() << '\n';

        std::cout << "Добавление той же температуры: "
                  << tree.add(Observation("Другой город", -5, 50)) << '\n';

        if (auto found = tree.find(Observation("", -10, 0)).lock()) {
            std::cout << "Найдено по температуре -10: " << *found << '\n';
        }

        ObservationArray selected = tree.select(frost);
        std::cout << "\nТемпература ниже нуля:\n" << selected;

        std::cout << "\nУдаление температуры -5: "
                  << tree.remove(Observation("", -5, 0)) << '\n';
        std::cout << "Прежняя выборка после удаления:\n" << selected;
        std::cout << "Дерево после удаления:\n" << tree.select(all);
        std::cout << "Размер дерева: " << tree.size() << '\n';
        std::cout << "Живых наблюдений: " << Observation::alive_count() << '\n';
    }

    std::cout << "После разрушения дерева: " << Observation::alive_count() << '\n';
}
