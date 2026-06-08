#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct NISTResult {
    std::string name;
    double pValue;
    bool passed;
};

// Тест 1: Frequency
// Проверяет, что единиц и нулей в битовой последовательности примерно поровну
NISTResult frequencyTest(const std::vector<uint64_t>& rawWords);

// Тест 2: Runs
// Проверяет количество «пробегов» (непрерывных серий 0 или 1) на соответствие ожидаемому для равномерного распределения
NISTResult runsTest(const std::vector<uint64_t>& rangedNums, double range);

// Тест 3: Serial
// Проверяет равномерность пар последовательных чисел (перекрывающиеся пары, разбивка на 4 квартиля)
NISTResult serialTest(const std::vector<uint64_t>& rangedNums, uint64_t range);

// Тест 4: Poker
// Разбивает выборку на группы по 5 и проверяет распределение числа уникальных последних цифр в каждой группе
NISTResult pokerTest(const std::vector<uint64_t>& rangedNums, uint64_t range);

// Тест 5: Gap
// Проверяет длины интервалов между попаданиями числа в фиксированный подинтервал [0, range/4)
NISTResult gapTest(const std::vector<uint64_t>& rangedNums, uint64_t range);

// Тест 6: Longest Runs
// Проверяет длины самых длинных серий единичных бит в блоках
NISTResult longestRunsTest(const std::vector<uint64_t>& rawWords);
