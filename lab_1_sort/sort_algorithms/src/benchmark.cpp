/**
 * @file benchmark.cpp
 * @brief Замер времени сортировок на наборах данных разного размера.
 *
 * Читает файлы genealogy_N.csv, прогоняет все четыре алгоритма,
 * выводит результаты в benchmark_results.csv.
 */

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Person {
    std::string full_name;
    int birth_year, death_year, children;

    bool operator<(const Person& o) const {
        if (birth_year != o.birth_year) return birth_year < o.birth_year;
        if (full_name != o.full_name)  return full_name < o.full_name;
        return children < o.children;
    }
    bool operator>(const Person& o)  const { return o < *this; }
    bool operator<=(const Person& o) const { return !(o < *this); }
    bool operator>=(const Person& o) const { return !(*this < o); }
};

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

void bubbleSort(std::vector<Person>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j)
            if (arr[j] > arr[j + 1]) { std::swap(arr[j], arr[j + 1]); swapped = true; }
        if (!swapped) break;
    }
}

void shakerSort(std::vector<Person>& arr) {
    int left = 0, right = static_cast<int>(arr.size()) - 1;
    while (left < right) {
        bool swapped = false;
        for (int i = left; i < right; ++i)
            if (arr[i] > arr[i + 1]) { std::swap(arr[i], arr[i + 1]); swapped = true; }
        --right;
        for (int i = right; i > left; --i)
            if (arr[i] < arr[i - 1]) { std::swap(arr[i], arr[i - 1]); swapped = true; }
        ++left;
        if (!swapped) break;
    }
}

static void heapify(std::vector<Person>& arr, int n, int root) {
    int largest = root, left = 2 * root + 1, right = 2 * root + 2;
    if (left  < n && arr[left]  > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
    if (largest != root) { std::swap(arr[root], arr[largest]); heapify(arr, n, largest); }
}

void heapSort(std::vector<Person>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = n / 2 - 1; i >= 0; --i) heapify(arr, n, i);
    for (int i = n - 1; i > 0; --i) { std::swap(arr[0], arr[i]); heapify(arr, i, 0); }
}

template<typename Fn>
double measure(const std::vector<Person>& data, Fn fn) {
    auto copy = data;
    auto t0 = std::chrono::high_resolution_clock::now();
    fn(copy);
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

int main() {
	setlocale(LC_ALL, "rus");
    const std::vector<int> sizes =
    { 100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 75000, 100000 };

    std::ofstream out("output/benchmark_results.csv");
    if (!out.is_open()) {
        std::cerr << "Не удалось открыть файл для записи!\n";
        return 1;
    }

    out << "size,bubble,shaker,heap,stdsort\n";
    out << std::fixed << std::setprecision(4);

    std::cout << std::setw(8) << "N"
        << std::setw(12) << "Bubble"
        << std::setw(12) << "Shaker"
        << std::setw(12) << "Heap"
        << std::setw(12) << "std::sort"
        << " (мс)\n";
    std::cout << std::string(56, '-') << '\n';

    for (int n : sizes) {
        std::string fname = "data/genealogy_" + std::to_string(n) + ".csv";
        auto data = readCSV(fname);
        if (data.empty()) {
            std::cerr << "Skipping " << fname << " (not found)\n";
            continue;
        }

        double t_bubble = (n <= 20000) ? measure(data, bubbleSort) : -1;
        double t_shaker = (n <= 20000) ? measure(data, shakerSort) : -1;
        double t_heap = measure(data, heapSort);
        double t_std = measure(data, [](std::vector<Person>& v) {
            std::sort(v.begin(), v.end()); });

        auto fmt = [](double v) -> std::string {
            if (v < 0) return "N/A";
            std::ostringstream ss;
            ss << std::fixed << std::setprecision(4) << v;
            return ss.str();
            };

        out << n << ','
            << fmt(t_bubble) << ','
            << fmt(t_shaker) << ','
            << fmt(t_heap) << ','
            << fmt(t_std) << '\n';

        std::cout << std::setw(8) << n
            << std::setw(12) << fmt(t_bubble)
            << std::setw(12) << fmt(t_shaker)
            << std::setw(12) << fmt(t_heap)
            << std::setw(12) << fmt(t_std)
            << '\n';
    }

    std::cout << "\nРезультаты записаны в путь: output/benchmark_results.csv\n";
    return 0;
}