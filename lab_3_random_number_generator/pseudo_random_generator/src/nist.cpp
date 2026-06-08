#include "nist.h"
#include "stats.h"
#include <cmath>
#include <numeric>
#include <algorithm>

NISTResult frequencyTest(const std::vector<uint64_t>& rawWords) {
    long long S = 0;
    long long n = 0;
    for (uint64_t v : rawWords) {
        for (int b = 0; b < 64; ++b) {
            S += ((v >> b) & 1) ? 1 : -1;
            ++n;
        }
    }
    double Sobs = std::fabs(static_cast<double>(S)) / std::sqrt(static_cast<double>(n));
    double pval = std::erfc(Sobs / std::sqrt(2.0));
    return { "Frequency (Monobit)", pval, pval >= 0.01 };
}

NISTResult runsTest(const std::vector<uint64_t>& rangedNums, double range) {
    std::vector<int> seq;
    seq.reserve(rangedNums.size());
    double mid = range / 2.0;
    for (uint64_t v : rangedNums)
        seq.push_back(static_cast<double>(v) >= mid ? 1 : 0);

    int n = static_cast<int>(seq.size());
    double pi = std::count(seq.begin(), seq.end(), 1) / static_cast<double>(n);

    if (std::fabs(pi - 0.5) > 2.0 / std::sqrt(static_cast<double>(n)))
        return { "Runs", 0.0, false };

    int runs = 1;
    for (int i = 1; i < n; ++i)
        if (seq[i] != seq[i - 1]) ++runs;

    double Vobs = (runs - 2.0 * n * pi * (1.0 - pi))
        / std::sqrt(2.0 * n * pi * (1.0 - pi));
    double pval = std::erfc(std::fabs(Vobs) / std::sqrt(2.0));
    return { "Runs", pval, pval >= 0.01 };
}

NISTResult serialTest(const std::vector<uint64_t>& rangedNums, uint64_t range) {
    uint64_t q = range / 4;
    std::vector<int> cnt4(4, 0);
    std::vector<std::vector<int>> cnt16(4, std::vector<int>(4, 0));
    int n = static_cast<int>(rangedNums.size());

    for (int i = 0; i < n; ++i) {
        int s1 = static_cast<int>(rangedNums[i] / q);
        int s2 = static_cast<int>(rangedNums[(i + 1) % n] / q);
        if (s1 >= 4) s1 = 3;
        if (s2 >= 4) s2 = 3;
        cnt4[s1]++;
        cnt16[s1][s2]++;
    }

    double psi2 = 0.0, psi1 = 0.0;
    double exp16 = n / 16.0, exp4 = n / 4.0;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            double d = cnt16[i][j] - exp16;
            psi2 += d * d / exp16;
        }
        double d1 = cnt4[i] - exp4;
        psi1 += d1 * d1 / exp4;
    }

    double pval = chi2pvalue(psi2 - psi1, 12);
    return { "Serial", pval, pval >= 0.01 };
}

NISTResult pokerTest(const std::vector<uint64_t>& rangedNums, uint64_t) {
    const int d = 5;
    int groups = static_cast<int>(rangedNums.size()) / d;
    std::vector<int> catCount(d + 1, 0);

    for (int g = 0; g < groups; ++g) {
        std::vector<int> digits(d);
        for (int j = 0; j < d; ++j)
            digits[j] = static_cast<int>(rangedNums[g * d + j] % 10);
        std::sort(digits.begin(), digits.end());
        int uniq = static_cast<int>(
            std::unique(digits.begin(), digits.end()) - digits.begin());
        if (uniq <= d) catCount[uniq]++;
    }

    const double stirl[6] = { 0, 1, 15, 25, 10, 1 };
    const double binom[6] = { 0, 1, 45, 120, 210, 252 };
    const double denom = std::pow(10.0, d);
    double p[6] = { 0 };
    for (int k = 1; k <= d; ++k) {
        double fact = 1.0;
        for (int f = 1; f <= k; ++f) fact *= f;
        p[k] = binom[k] * stirl[k] * fact / denom;
    }

    double chi2stat = 0.0;
    for (int k = 1; k <= d; ++k) {
        double exp = groups * p[k];
        if (exp < 5.0) continue;
        double diff = catCount[k] - exp;
        chi2stat += diff * diff / exp;
    }
    double pval = chi2pvalue(chi2stat, d - 1);
    return { "Poker", pval, pval >= 0.01 };
}

NISTResult gapTest(const std::vector<uint64_t>& rangedNums, uint64_t range) {
    const double alpha = 0.25;
    std::vector<int> gapCounts(20, 0);
    int gap = 0;

    for (uint64_t v : rangedNums) {
        if (v < range / 4) {
            gapCounts[std::min(gap, 19)]++;
            gap = 0;
        }
        else {
            ++gap;
        }
    }

    int total = std::accumulate(gapCounts.begin(), gapCounts.end(), 0);
    if (total < 30) return { "Gap", 0.5, true };

    double beta = 1.0 - alpha;
    double chi2stat = 0.0;
    for (int i = 0; i < 19; ++i) {
        double expVal = total * alpha * std::pow(beta, i);
        if (expVal < 5.0) continue;
        double diff = gapCounts[i] - expVal;
        chi2stat += diff * diff / expVal;
    }
    double expTail = total * std::pow(beta, 19);
    if (expTail >= 5.0) {
        double diff = gapCounts[19] - expTail;
        chi2stat += diff * diff / expTail;
    }

    double pval = chi2pvalue(chi2stat, 10);
    return { "Gap", pval, pval >= 0.01 };
}

NISTResult longestRunsTest(const std::vector<uint64_t>& rawWords) {
    int totalBits = static_cast<int>(rawWords.size()) * 64;
    if (totalBits < 128) return { "Longest Runs", 0.5, true };

    const int M = 8;
    int N = totalBits / M;
    std::vector<int> nu(5, 0);

    int bitIdx = 0;
    for (int block = 0; block < N; ++block) {
        int maxRun = 0, curRun = 0;
        for (int j = 0; j < M; ++j) {
            int wordIdx = bitIdx / 64;
            int bPos = bitIdx % 64;
            ++bitIdx;
            if (wordIdx >= static_cast<int>(rawWords.size())) break;
            int bit = (rawWords[wordIdx] >> bPos) & 1;
            if (bit == 1) { ++curRun; maxRun = std::max(maxRun, curRun); }
            else curRun = 0;
        }
        int cat = std::min(maxRun, 4);
        nu[cat]++;
    }

    const double pi[5] = { 0.2148, 0.3672, 0.2305, 0.1172, 0.0703 };
    double chi2stat = 0.0;
    for (int i = 0; i < 5; ++i) {
        double expVal = N * pi[i];
        if (expVal < 5.0) continue;
        double diff = nu[i] - expVal;
        chi2stat += diff * diff / expVal;
    }
    double pval = chi2pvalue(chi2stat, 4);
    return { "Longest Runs", pval, pval >= 0.01 };
}
