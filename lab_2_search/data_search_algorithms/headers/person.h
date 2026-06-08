#pragma once
/**
 * @file person.h
 * @brief Структура данных Person и все для работы с CSV.
 *
 * Описывает запись базы данных и функции загрузки данных из CSV.
 */

#include <string>
#include <vector>
#include <fstream>
#include <sstream>

/**
 * @struct Person
 * @brief Запись о человеке в генеалогической базе.
 */
struct Person {
    std::string full_name; ///< ФИО (ключ поиска)
    int birth_year; ///< Год рождения
    int death_year; ///< Год смерти (0 значит, что человек жив)
    int children; ///< Количество детей
};

/**
 * @brief Загружает записи из CSV.
 *
 * Формат заголовка: full_name,birth_year,death_year,children
 *
 * @param filename Путь к CSV.
 * @return Вектор объектов Person.
 * @throws std::runtime_error Если файл не удалось открыть.
 */
inline std::vector<Person> load_csv(const std::string& filename) {
    std::ifstream file(filename);

    std::vector<Person> result;
    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::istringstream ss(line);
        std::string token;
        Person p;

        std::getline(ss, p.full_name, ',');
        std::getline(ss, token, ','); p.birth_year  = std::stoi(token);
        std::getline(ss, token, ','); p.death_year  = std::stoi(token);
        std::getline(ss, token, ','); p.children    = std::stoi(token);

        result.push_back(std::move(p));
    }
    return result;
}
