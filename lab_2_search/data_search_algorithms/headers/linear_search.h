#pragma once
/**
 * @file linear_search.h
 * @brief Линейный поиск по вектору объектов Person.
 *
 * Последовательно просматривает все элементы и возвращает
 * все записи, у которых ключ совпадает с заданным.
 * Сложность: O(n).
 */

#include <vector>
#include <string>
#include "person.h"

/**
 * @brief Выполняет линейный поиск всех записей по full_name.
 *
 * @param data Исходный массив записей.
 * @param key Искомое значение full_name.
 * @return Вектор указателей на найденные записи.
 */
inline std::vector<const Person*> linear_search(
        const std::vector<Person>& data,
        const std::string& key)
{
    std::vector<const Person*> result;
    for (const auto& p : data) {
        if (p.full_name == key) {
            result.push_back(&p);
        }
    }
    return result;
}
