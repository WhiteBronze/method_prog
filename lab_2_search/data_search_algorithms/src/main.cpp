/**
 * @file main.cpp
 * @brief Бенчмарк алгоритмов поиска.
 *
 * Выполняет замер времени поиска для:
 *  - линейного поиска
 *  - BST
 *  - RB-дерева
 *  - хэш-таблицы
 *  - std::multimap
 *
 * Результаты записываются в CSV-файлы для построения графиков.
 *
 * @author Стародубцев Вадим
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <numeric>
#include <iomanip>
#include <filesystem>

#include "person.h"
#include "timer.h"
#include "linear_search.h"
#include "bst.h"
#include "rbtree.h"
#include "hash_table.h"
#include "multimap_search.h"

namespace fs = std::filesystem;

/// Размерности массивов
static const std::vector<int> SIZES = {
    100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 75000, 100000
};

/// Путь к директории с CSV-файлами
static const std::string DATA_DIR = "data/";

/// Путь к директории для результатов
static const std::string OUT_DIR = "results/";

/// Число повторений поиска
static const int REPEAT = 10;

/**
 * @brief Выбирает несколько ключей из массива для поиска.
 *
 * Берёт равномерно распределённые индексы, чтобы проверить и
 * присутствующие ключи, и отсутствующие.
 *
 * @param data Исходный массив.
 * @param count Сколько ключей выбрать.
 * @return Вектор строк-ключей.
 */
std::vector<std::string> pick_keys(const std::vector<Person>& data, int count) {
    std::vector<std::string> keys;
    keys.reserve(count);
    int step = static_cast<int>(data.size()) / count;
    for (int i = 0; i < count; ++i)
        keys.push_back(data[static_cast<std::size_t>(i * step)].full_name);
    return keys;
}

/**
 * @brief Усредняет вектор значений.
 * @param v Вектор чисел.
 * @return Среднее арифметическое.
 */
double mean(const std::vector<double>& v) {
    return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
}

/**
 * @struct BenchResult
 * @brief Результат замера для одного размера массива.
 */
struct BenchResult {
    int size; ///< Размер массива
    double linear_ms; ///< Среднее время линейного поиска (мс)
    double bst_ms; ///< Среднее время BST-поиска (мс)
    double rbtree_ms; ///< Среднее время RB-дерева (мс)
    double hash_ms; ///< Среднее время хэш-таблицы (мс)
    double multimap_ms; ///< Среднее время std::multimap (мс)
    std::size_t collisions; ///< Число коллизий хэш-таблицы
};

/**
 * @brief Выполняет полный бенчмарк для одного размера массива.
 *
 * @param size Размер массива.
 * @return Заполненный BenchResult.
 */
BenchResult benchmark(int size) {
    std::string filename = DATA_DIR + "genealogy_" + std::to_string(size) + ".csv";

    std::cout << " Загрузка: " << filename << " ... " << std::flush;
    std::vector<Person> data = load_csv(filename);
    std::cout << data.size() << " записей\n";

    auto keys = pick_keys(data, REPEAT);

    BenchResult res{};
    res.size = size;

    {
        std::vector<double> times;
        for (const auto& key : keys) {
            Timer t;
            auto r = linear_search(data, key);
            times.push_back(t.elapsed_ms());
            (void)r;
        }
        res.linear_ms = mean(times);
    }

    {
        BST bst;
        bst.build(data);

        std::vector<double> times;
        for (const auto& key : keys) {
            Timer t;
            auto r = bst.search(key);
            times.push_back(t.elapsed_ms());
            (void)r;
        }
        res.bst_ms = mean(times);
    }

    {
        RBTree rbt;
        rbt.build(data);

        std::vector<double> times;
        for (const auto& key : keys) {
            Timer t;
            auto r = rbt.search(key);
            times.push_back(t.elapsed_ms());
            (void)r;
        }
        res.rbtree_ms = mean(times);
    }

    {
        std::size_t cap = static_cast<std::size_t>(size * 1.5);
        HashTable ht(cap);
        ht.build(data);
        res.collisions = ht.collisions();

        std::vector<double> times;
        for (const auto& key : keys) {
            Timer t;
            auto r = ht.search(key);
            times.push_back(t.elapsed_ms());
            (void)r;
        }
        res.hash_ms = mean(times);
    }

    {
        MultimapSearch mm;
        mm.build(data);

        std::vector<double> times;
        for (const auto& key : keys) {
            Timer t;
            auto r = mm.search(key);
            times.push_back(t.elapsed_ms());
            (void)r;
        }
        res.multimap_ms = mean(times);
    }

    return res;
}

/**
 * @brief Сохраняет результаты бенчмарка в CSV-файл.
 * @param results Вектор результатов.
 * @param filename Путь к выходному файлу.
 */
void save_results(const std::vector<BenchResult>& results,
    const std::string& filename)
{
    std::ofstream out(filename);
    out << "size,linear_ms,bst_ms,rbtree_ms,hash_ms,multimap_ms,"
        << "collisions\n";
    for (const auto& r : results) {
        out << r.size << ','
            << r.linear_ms << ','
            << r.bst_ms << ','
            << r.rbtree_ms << ','
            << r.hash_ms << ','
            << r.multimap_ms << ','
            << r.collisions << '\n';
    }
    std::cout << "Результаты сохранены: " << filename << '\n';
}

/**
 * @brief Выводит таблицу результатов в stdout.
 * @param results Вектор результатов.
 */
void print_table(const std::vector<BenchResult>& results) {
    std::cout << "\nРезультаты поиска в мс\n";
    std::cout << std::setw(8) << "N"
        << std::setw(12) << "Линейный"
        << std::setw(20) << "Бинарное дерево"
        << std::setw(25) << "Красно-черное дерево"
        << std::setw(10) << "Хэши"
        << std::setw(16) << "std::multimap"
        << std::setw(12) << "Коллизии"
        << '\n';
    for (const auto& r : results) {
        std::cout << std::fixed << std::setprecision(4)
            << std::setw(8) << r.size
            << std::setw(12) << r.linear_ms
            << std::setw(20) << r.bst_ms
            << std::setw(25) << r.rbtree_ms
            << std::setw(10) << r.hash_ms
            << std::setw(16) << r.multimap_ms
            << std::setw(12) << r.collisions
            << '\n';
    }
}

/**
 * @brief Точка входа программы.
 */

int main() {
	setlocale(LC_ALL, "rus");
    fs::current_path(fs::path(__FILE__).parent_path().parent_path());
    fs::create_directories(OUT_DIR);

    std::vector<BenchResult> results;
    results.reserve(SIZES.size());

    std::cout << "Бенчмарк алгоритмов поиска\n\n";

    for (int sz : SIZES) {
        std::cout << "[N = " << sz << "]\n";
        try {
            results.push_back(benchmark(sz));
        }
        catch (const std::exception& e) {
            std::cerr << " Ошибка: " << e.what() << '\n';
        }
        std::cout << '\n';
    }

    print_table(results);
    save_results(results, OUT_DIR + "benchmark.csv");

    return 0;
}
