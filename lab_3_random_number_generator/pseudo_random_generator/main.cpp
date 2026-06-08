#include <filesystem>

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <random>
#include <chrono>
#include <string>

#include "lcg.h"
#include "xorshift.h"
#include "lfg.h"
#include "stats.h"
#include "nist.h"

static constexpr int NUM_SAMPLES = 20;
static constexpr int SAMPLE_SIZE = 1000;
static constexpr uint64_t RANGE = 6000;
static constexpr int NIST_WORDS = 2000;

template<typename RNG>
double measureTime(RNG rng, int n, uint64_t range) {
    using clock = std::chrono::high_resolution_clock;
    auto start = clock::now();
    volatile uint64_t sink = 0;
    for (int i = 0; i < n; ++i) sink = rng.nextRange(range);
    auto end = clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double measureStd(int n, uint64_t range) {
    std::mt19937_64 rng(42);
    std::uniform_int_distribution<uint64_t> dist(0, range - 1);
    using clock = std::chrono::high_resolution_clock;
    auto start = clock::now();
    volatile uint64_t sink = 0;
    for (int i = 0; i < n; ++i) sink = dist(rng);
    auto end = clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

template<typename RNG>
void runAnalysis(const std::string& genName, RNG rng, std::ofstream& report) {
    std::cout << "Генератор: " << genName << "\n";
    std::cout << std::left
        << std::setw(4) << "№"
        << std::setw(12) << "Mean"
        << std::setw(12) << "StdDev"
        << std::setw(10) << "CV%"
        << std::setw(14) << "Chi^2"
        << std::setw(10) << "p-value"
        << "Uniform\n";
    std::cout << std::string(70, '-') << "\n";

    int passedChi = 0;
    for (int s = 0; s < NUM_SAMPLES; ++s) {
        SampleStats st = analyzeSample(rng, SAMPLE_SIZE, RANGE);
        if (st.chi2.uniform) ++passedChi;

        std::cout << std::fixed << std::setprecision(4)
            << std::setw(4) << (s + 1)
            << std::setw(12) << st.mean
            << std::setw(12) << st.stddev
            << std::setw(10) << st.cv
            << std::setw(14) << st.chi2.chiStat
            << std::setw(10) << st.chi2.pValue
            << (st.chi2.uniform ? "YES" : "NO") << "\n";

        report << genName << "," << (s + 1) << ","
            << st.mean << "," << st.stddev << "," << st.cv << ","
            << st.chi2.chiStat << "," << st.chi2.pValue << ","
            << st.chi2.df << "," << (st.chi2.uniform ? "1" : "0") << "\n";
    }
    std::cout << "\n  Прошли тест: " << passedChi << "/" << NUM_SAMPLES
        << " (alpha = 0.05)\n";
}

template<typename RNG>
void runNIST(const std::string& genName, RNG rng, std::ofstream& report) {
    std::vector<uint64_t> rawWords(NIST_WORDS);
    for (auto& w : rawWords) w = rng.next();

    RNG rng2 = rng;
    std::vector<uint64_t> ranged(NIST_WORDS);
    for (auto& v : ranged) v = rng2.nextRange(RANGE);

    std::vector<NISTResult> results = {
        frequencyTest(rawWords),
        runsTest(ranged, RANGE),
        serialTest(ranged, RANGE),
        pokerTest(ranged, RANGE),
        gapTest(ranged, RANGE),
        longestRunsTest(rawWords)
    };

    std::cout << "\n NIST тесты для " << genName << "\n";
    report << "\nNIST тесты: " << genName << "\n";
    report << "Тест,p-value,Результат\n";

    int passed = 0;
    for (const auto& r : results) {
        std::string res = r.passed ? "PASSED" : "FAILED";
        if (r.passed) ++passed;
        std::cout << "  " << std::left << std::setw(22) << r.name
            << "  p=" << std::fixed << std::setprecision(4) << r.pValue
            << "  [" << res << "]\n";
        report << r.name << "," << r.pValue << "," << res << "\n";
    }
    std::cout << "  Пройдено: " << passed << "/" << results.size() << "\n";
}

int main() {
	setlocale(LC_ALL, "Russian");

    // Тоже чисто для теста, убедиться, что папка в правильном месте создастся
    std::cout << "Текущая директория: " << std::filesystem::current_path() << "\n\n";

    // Тестил, чтобы output создавалась корректно
    try {
        std::filesystem::create_directories("output");
        std::cout << "Папка output создана\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка создания папки: " << e.what() << "\n";
    }

    std::string output_path = OUTPUT_DIR;
    std::ofstream report(output_path + "prng_report.csv");
    std::ofstream timing(output_path + "prng_timing.csv");

    if (!report.is_open()) {
        std::cerr << "Ошибка открытия output/prng_report.csv\n";
        return 1;
    }
    if (!timing.is_open()) {
        std::cerr << "Ошибка открытия output/prng_timing.csv\n";
        return 1;
    }

    std::cout << "Файлы успешно открыты\n\n";

    report << "Generator,Sample,Mean,StdDev,CV%,Chi2,pValue,df,Uniform\n";
    timing << "Size,LCG_ms,XorShift_ms,LFG_ms,STD_ms\n";

    runAnalysis("ModLCG", ModifiedLCG(42ULL), report);
    runAnalysis("ModXorshift", ModifiedXorshift(987654321ULL, 123456789ULL), report);
    runAnalysis("ModLFG", ModifiedLFG(777777777ULL), report);

    runNIST("ModLCG", ModifiedLCG(99999ULL), report);
    runNIST("ModXorshift", ModifiedXorshift(111111ULL, 222222ULL), report);
    runNIST("ModLFG", ModifiedLFG(333333ULL), report);

    std::cout << "Замер времени генерации (мс)\n";
    std::cout << std::setw(10) << "N"
        << std::setw(14) << "ModLCG"
        << std::setw(14) << "ModXorShift"
        << std::setw(14) << "ModLFG"
        << std::setw(14) << "std::mt19937\n";
    std::cout << std::string(66, '-') << "\n";

    std::vector<int> sizes;
    for (int n = 1000; n < 1000000; n = static_cast<int>(n * 1.8))
        sizes.push_back(n);
    sizes.push_back(1000000);

    for (int sz : sizes) {
        double tl = measureTime(ModifiedLCG(12345ULL), sz, RANGE);
        double tx = measureTime(ModifiedXorshift(987654321ULL, 123456789ULL), sz, RANGE);
        double tf = measureTime(ModifiedLFG(777777777ULL), sz, RANGE);
        double ts = measureStd(sz, RANGE);

        std::cout << std::fixed << std::setprecision(4)
            << std::setw(10) << sz
            << std::setw(14) << tl
            << std::setw(14) << tx
            << std::setw(14) << tf
            << std::setw(14) << ts << "\n";
        timing << sz << "," << tl << "," << tx << "," << tf << "," << ts << "\n";
    }

    report.close();
    timing.close();

    std::cout << "Файлы записаны:\n";
    std::cout << "\nОтчёт: prng_report.csv\n";
    std::cout << "Тайминг: prng_timing.csv\n";

    return 0;
}
