#pragma once
/**
 * @file multimap_search.h
 * @brief std::multimap — используется для сравнения времени поиска с остальными методами.
 *
 * std::multimap реализован как BST.
 * Используется только для сравнения времени поиска.
 * Поиск по ключу: сложность O(log n + k), где k — число совпадений.
 */

#include <map>
#include <string>
#include <vector>
#include "person.h"

/**
 * @class MultimapSearch
 * @brief Ассоциативный массив multimap<full_name, Person> для контрольного замера.
 */
class MultimapSearch {
public:
    MultimapSearch() = default;

    /**
     * @brief Строит multimap из вектора записей.
     * @param data Исходный вектор Person.
     */
    void build(const std::vector<Person>& data) {
        map_.clear();
        for (const auto& p : data)
            map_.emplace(p.full_name, p);
    }

    /**
     * @brief Ищет все записи с заданным ключом.
     * @param key Искомое full_name.
     * @return Вектор указателей на найденные записи.
     */
    std::vector<const Person*> search(const std::string& key) const {
        std::vector<const Person*> result;
        auto range = map_.equal_range(key);
        for (auto it = range.first; it != range.second; ++it) {
            result.push_back(&it->second);
        }
        return result;
    }

private:
    std::multimap<std::string, Person> map_; ///< Сам стандартный мультимап
};
