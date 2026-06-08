/**
 * @file main.cpp
 * @brief Практическое задание по теме «Алгоритмы сортировок»
 *
 * Вариант 26: Генеалогический фонд.
 * Структура данных: ФИО, год рождения, год смерти (если нет, то 0), число детей.
 * Сравнение: по году рождения -> ФИО -> число детей.
 *
 * Реализованные алгоритмы: пузырёк (bubble sort), шейкер (shaker sort), пирамидальная (heap sort), std::sort.
 *
 * @author Стародубцев Вадим, вариант 26
 * @date may, 2026
 */

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>


 /**
  * @struct Person
  * @brief Запись генеалогического фонда.
  *
  * Порядок сравнения (лексикографический):
  *   1. birth_year (по возрастанию)
  *   2. full_name   (алфавитный порядок)
  *   3. children    (по возрастанию)
  */
struct Person {
    std::string full_name;  ///< ФИО (Фамилия Имя Отчество)
    int         birth_year; ///< Год рождения
    int         death_year; ///< Год смерти (0 = живёт)
    int         children;   ///< Число детей

    /// @brief Меньше
    bool operator<(const Person& o) const {
        if (birth_year != o.birth_year) return birth_year < o.birth_year;
        if (full_name != o.full_name)  return full_name < o.full_name;
        return children < o.children;
    }

    /// @brief Больше
    bool operator>(const Person& o) const { return o < *this; }

    /// @brief Меньше или равно
    bool operator<=(const Person& o) const { return !(o < *this); }

    /// @brief Больше или равно
    bool operator>=(const Person& o) const { return !(*this < o); }

    /// @brief Равенство
    bool operator==(const Person& o) const {
        return birth_year == o.birth_year &&
            full_name == o.full_name &&
            children == o.children;
    }
};

/**
 * @brief Читает записи из CSV-файла.
 *
 * Формат строки: full_name,birth_year,death_year,children
 * Первая строка — заголовок, пропускается.
 *
 * @param filename Путь к файлу.
 * @return Вектор Person.
 */
std::vector<Person> readCSV(const std::string& filename) {
    std::ifstream f(filename);
 

    std::vector<Person> data;
    std::string line;
    std::getline(f, line); 

    while (std::getline(f, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        Person p;
        std::string token;

        std::getline(ss, p.full_name, ',');
        std::getline(ss, token, ','); p.birth_year = std::stoi(token);
        std::getline(ss, token, ','); p.death_year = std::stoi(token);
        std::getline(ss, token, ','); p.children = std::stoi(token);

        data.push_back(p);
    }
    return data;
}

/**
 * @brief Записывает отсортированный массив в CSV-файл.
 *
 * @param data     Вектор записей.
 * @param filename Путь к выходному файлу.
 */
void writeCSV(const std::vector<Person>& data, const std::string& filename) {
    std::ofstream f(filename);
    f << "full_name,birth_year,death_year,children\n";
    for (const auto& p : data)
        f << p.full_name << ',' << p.birth_year << ','
        << p.death_year << ',' << p.children << '\n';
}

/**
 * @brief Сортировка пузырьком (Bubble Sort).
 *
 * Алгоритм: O(n²) в среднем и худшем случае, O(n) в лучшем.
 * На каждом проходе «всплывает» наибольший элемент.
 * Оптимизация: ранний выход, если обменов не было.
 *
 * @param arr Массив для сортировки (изменяется на месте).
 */
void bubbleSort(std::vector<Person>& arr) {
    const int n = static_cast<int>(arr.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/**
 * @brief Шейкерная (двунаправленная пузырьковая) сортировка (Cocktail Sort).
 *
 * Алгоритм: O(n²) в среднем и худшем, O(n) в лучшем.
 * Проход идёт попеременно слева направо и справа налево,
 * что ускоряет работу с «черепашками».
 *
 * @param arr Массив для сортировки (изменяется на месте).
 */
void shakerSort(std::vector<Person>& arr) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    while (left < right) {
        bool swapped = false;
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        --right;

        for (int i = right; i > left; --i) {
            if (arr[i] < arr[i - 1]) {
                std::swap(arr[i], arr[i - 1]);
                swapped = true;
            }
        }
        ++left;
        if (!swapped) break;
    }
}

/**
 * @brief Вспомогательная функция: восстановление кучи (heapify).
 *
 * @param arr   Массив.
 * @param n     Размер кучи.
 * @param root  Индекс корня поддерева.
 */
static void heapify(std::vector<Person>& arr, int n, int root) {
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;

    if (left  < n && arr[left]  > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != root) {
        std::swap(arr[root], arr[largest]);
        heapify(arr, n, largest);
    }
}

/**
 * @brief Пирамидальная сортировка (Heap Sort).
 *
 * Алгоритм: O(n log n) во всех случаях.
 * Фаза 1: построение max-кучи.
 * Фаза 2: последовательное извлечение максимума.
 *
 * @param arr Массив для сортировки (изменяется на месте).
 */
void heapSort(std::vector<Person>& arr) {
    const int n = static_cast<int>(arr.size());

    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

/**
 * @brief Тип функции-сортировщика.
 */
using SortFn = void(*)(std::vector<Person>&);

/**
 * @brief Запускает сортировку и возвращает время выполнения в миллисекундах.
 *
 * @param data Оригинальный массив (не изменяется).
 * @param fn   Функция сортировки.
 * @return Время в мс (double).
 */
double measureSort(const std::vector<Person>& data, SortFn fn) {
    auto copy = data;
    auto t0 = std::chrono::high_resolution_clock::now();
    fn(copy);
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

/**
 * @brief Специализированный замер для std::sort.
 */
double measureStdSort(const std::vector<Person>& data) {
    auto copy = data;
    auto t0 = std::chrono::high_resolution_clock::now();
    std::sort(copy.begin(), copy.end());
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

int main(int argc, char* argv[]) {
	setlocale(LC_ALL, "rus");
    std::string inputFile = (argc > 1) ? argv[1] : "data/genealogy.csv";
    std::string outputDir = (argc > 2) ? argv[2] : "output/";

    std::vector<Person> data;
    data = readCSV(inputFile);
    std::cout << "Загружено " << data.size() << " записей из " << inputFile << '\n';

    struct AlgoInfo { std::string name; SortFn fn; };
    std::vector<AlgoInfo> algos = {
        {"bubble", bubbleSort},
        {"shaker", shakerSort},
        {"heap",   heapSort  },
    };

    for (const auto& a : algos) {
        auto copy = data;
        a.fn(copy);
        writeCSV(copy, outputDir + "sorted_" + a.name + ".csv");
        std::cout << "Сортировка при помощи " << a.name << " -> "
            << outputDir << "sorted_" << a.name << ".csv\n";
    }

    {
        auto copy = data;
        std::sort(copy.begin(), copy.end());
        writeCSV(copy, outputDir + "sorted_stdsort.csv");
        std::cout << "Сортировка при помощи std::sort -> " << outputDir << "sorted_stdsort.csv\n";
    }
    
    std::cout << "\nВремя в милисекундах \n";
    std::cout << std::fixed << std::setprecision(3);
    for (const auto& a : algos) {
        double ms = measureSort(data, a.fn);
        std::cout << std::setw(8) << a.name << ": " << ms << " мс\n";
    }
    std::cout << std::setw(8) << "std::sort" << ": " << measureStdSort(data) << " мс\n";
    return 0;
}