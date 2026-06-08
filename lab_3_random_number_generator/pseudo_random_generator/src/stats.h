#pragma once
#include <vector>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <cstdint>

double calcMean(const std::vector<double>& data);
double calcStdDev(const std::vector<double>& data, double mean);
double calcCV(double mean, double stddev);

double incompleteGamma(double a, double x);

double chi2pvalue(double chi2, int df);

struct ChiSquareResult {
    double chiStat;
    double pValue;
    int df;
    bool uniform;
};

ChiSquareResult chiSquareTest(const std::vector<double>& data,
    int numBins,
    double minVal,
    double maxVal);

struct SampleStats {
    double mean;
    double stddev;
    double cv;
    ChiSquareResult chi2;
};

template<typename RNG>
SampleStats analyzeSample(RNG& rng, int size, uint64_t range) {
    std::vector<double> data(size);
    for (int i = 0; i < size; ++i)
        data[i] = static_cast<double>(rng.nextRange(range));

    double m = calcMean(data);
    double s = calcStdDev(data, m);
    double cv = calcCV(m, s);
    auto c = chiSquareTest(data, 50, 0.0, static_cast<double>(range));
    return { m, s, cv, c };
}
