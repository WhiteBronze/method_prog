#include "stats.h"

double calcMean(const std::vector<double>& data) {
    return std::accumulate(data.begin(), data.end(), 0.0) / data.size();
}

double calcStdDev(const std::vector<double>& data, double mean) {
    double sum = 0.0;
    for (double x : data)
        sum += (x - mean) * (x - mean);
    return std::sqrt(sum / (data.size() - 1));
}

double calcCV(double mean, double stddev) {
    return (mean != 0.0) ? (stddev / mean) * 100.0 : 0.0;
}

double incompleteGamma(double a, double x) {
    if (x < 0.0) return 0.0;
    double sum = 1.0 / a;
    double term = 1.0 / a;
    for (int i = 1; i < 200; ++i) {
        term *= x / (a + i);
        sum += term;
        if (std::fabs(term) < 1e-10 * std::fabs(sum)) break;
    }
    double lgamma_a = std::lgamma(a);
    return std::exp(-x + a * std::log(x) - lgamma_a) * sum;
}

double chi2pvalue(double chi2, int df) {
    double p = incompleteGamma(df / 2.0, chi2 / 2.0);
    return std::min(1.0, std::max(0.0, 1.0 - p));
}

ChiSquareResult chiSquareTest(const std::vector<double>& data,
    int numBins,
    double minVal,
    double maxVal)
{
    std::vector<int> observed(numBins, 0);
    double binWidth = (maxVal - minVal) / numBins;

    for (double x : data) {
        int bin = static_cast<int>((x - minVal) / binWidth);
        if (bin < 0) bin = 0;
        if (bin >= numBins) bin = numBins - 1;
        observed[bin]++;
    }

    double expected = static_cast<double>(data.size()) / numBins;
    double chi2stat = 0.0;
    for (int i = 0; i < numBins; ++i) {
        double diff = observed[i] - expected;
        chi2stat += diff * diff / expected;
    }

    int df = numBins - 1;
    double pval = chi2pvalue(chi2stat, df);

    const double z = 1.6449;
    double h = 2.0 / (9.0 * df);
    double chiCrit = df * std::pow(1.0 - h + z * std::sqrt(h), 3.0);

    return { chi2stat, pval, df, chi2stat <= chiCrit };
}
