#pragma once

#include "stats.hpp"

struct ZTestResult {
    double z_stat = 0.0;
    double p_value = 0.0;
    double std_error = 0.0;
    bool reject_null = false; // True if p_value &lt; alpha
};

// Computes paired Z-test metrics. Default alpha = 0.05 (95% confidence interval).
ZTestResult perform_z_test(const DifferenceStats& stats, double alpha = 0.05, double mu_0 = 0.0);

