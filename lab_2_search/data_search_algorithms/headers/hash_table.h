#pragma once
/**
 * @file hash_table.h
 * @brief Хэш-таблица с разрешением коллизий методом цепочек.
 *
 * Хэш-функция: полиномиальный хэш строки по модулю размера таблицы.
 *
 * Коллизии разрешаются методом цепочек — каждый слот хранит список элементов с одинаковым хэшем.
 *
 * Сложность: O(1) для вставки и поиска.
 */

#include <string>
#include <vector>
#include <list>
#include <cstddef>
#include "person.h"

/**
 * @class HashTable
 * @brief Хэш-таблица для хранения и поиска объектов Person по full_name.
 *
 * Поддерживает неуникальные ключи: несколько записей с одним full_name
 * хранятся в одном бакете.
 */
class HashTable {
public:
    /**
     * @brief Конструктор.
     * @param capacity Начальный размер таблицы (по умолчанию взято число 100003, используется, если рахмер не указан).
     */
    explicit HashTable(std::size_t capacity = 100003)
        : capacity_(next_prime(capacity))
        , table_(capacity_)
        , size_(0)
        , collisions_(0)
    {}

    /**
     * @brief Вставляет запись Person в таблицу.
     *
     * Если бакет с таким ключом уже существует, добавляет значение, иначе создаёт новый бакет
     * Также считает коллизии.
     *
     * @param p Объект Person для вставки.
     */
    void insert(const Person& p) {
        std::size_t idx = hash(p.full_name);
        auto& chain = table_[idx];

        for (auto& bucket : chain) {
            if (bucket.key == p.full_name) {
                bucket.values.push_back(p);
                ++collisions_;
                return;
            }
        }

        if (!chain.empty()) ++collisions_;

        chain.push_back({p.full_name, {p}});
        ++size_;
    }

    /**
     * @brief Строит таблицу из вектора записей.
     * @param data Исходный вектор Person.
     */
    void build(const std::vector<Person>& data) {
        collisions_ = 0;
        for (const auto& p : data) {
            insert(p);
        }
    }

    /**
     * @brief Ищет все записи с заданным ключом.
     * @param key Искомое full_name.
     * @return Вектор указателей на найденные записи.
     */
    std::vector<const Person*> search(const std::string& key) const {
        std::size_t idx = hash(key);
        std::vector<const Person*> result;
        for (const auto& bucket : table_[idx]) {
            if (bucket.key == key) {
                for (const auto& p : bucket.values) {
                    result.push_back(&p);
                }
                return result;
            }
        }
        return result;
    }

    /** @brief Возвращает число коллизий, зафиксированных при последнем build. */
    std::size_t collisions() const { return collisions_; }

    /** @brief Возвращает число уникальных ключей из таблицы. */
    std::size_t size() const { return size_; }

    /** @brief Возвращает ёмкость таблицы. */
    std::size_t capacity() const { return capacity_; }

private:
    /**
     * @brief Полиномиальный хэш строки.
     *
     * BASE = 31 взят как простой множитель для хэшей.
     *
     * @param key Строка-ключ.
     * @return Индекс слота в таблице.
     */
    std::size_t hash(const std::string& key) const {
        constexpr std::size_t BASE = 31;
        std::size_t h = 0;
        for (unsigned char c : key) {
            h = (h * BASE + c) % capacity_;
        }

        return h;
    }

    /** @brief Проверяет, является ли число простым. */
    static bool is_prime(std::size_t n) {
        if (n < 2) return false;
        if (n < 4) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (std::size_t i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) return false;
        }
        return true;
    }

    /** @brief Возвращает первое простое число >= n. */
    static std::size_t next_prime(std::size_t n) {
        while (!is_prime(n)) ++n;
        return n;
    }

    /**
     * @struct Bucket
     * @brief Элемент цепочки: ключ и все записи с ним.
     */
    struct Bucket {
        std::string key; ///< Ключ
        std::vector<Person> values; ///< Записи с данным ключом
    };

    std::size_t capacity_; ///< Ёмкость таблицы
    std::vector<std::list<Bucket>> table_; ///< Слоты таблицы
    std::size_t size_; ///< Число уникальных ключей
    std::size_t collisions_; ///< Счётчик коллизий
};
