#include "z_test.hpp"
#include <cmath>

using namespace std;

namespace {

// Normal cumulative distribution function using std::erf
double normal_cdf(double z) {
    return 0.5 * (1.0 + erf(z / sqrt(2.0)));
}

} // namespace

ZTestResult perform_z_test(const DifferenceStats& stats, double alpha, double mu_0) {
    ZTestResult res;
    if (stats.count == 0 || stats.stddev_d == 0.0) {
        return res;
    }

    const double n = static_cast<double>(stats.count);
    res.std_error = stats.stddev_d / sqrt(n);
    res.z_stat = (stats.mean_d - mu_0) / res.std_error;

    // Two-tailed p-value calculation
    const double tail_prob = 1.0 - normal_cdf(fabs(res.z_stat));
    res.p_value = 2.0 * tail_prob;

    res.reject_null = (res.p_value < alpha);
    return res;
}
