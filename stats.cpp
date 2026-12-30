#include "stats.hpp"
#include <cmath>
#include <numeric>

using namespace std;

DifferenceStats compute_paired_differences(const vector<PairedSample>& samples) {
    DifferenceStats stats;
    stats.count = samples.size();
    if (stats.count == 0) return stats;

    stats.differences.reserve(stats.count);
    double sum = 0.0;
    for (const auto& s : samples) {
        double d = s.baseline - s.treatment;
        stats.differences.push_back(d);
        sum += d;
    }

    stats.mean_d = sum / static_cast<double>(stats.count);

    if (stats.count > 1) {
        double sq_sum = 0.0;
        for (double d : stats.differences) {
            double diff = d - stats.mean_d;
            sq_sum += diff * diff;
        }
        // Sample variance with Bessel's correction (N - 1)
        stats.variance_d = sq_sum / static_cast<double>(stats.count - 1);
        stats.stddev_d = sqrt(stats.variance_d);
    }

    return stats;
}
