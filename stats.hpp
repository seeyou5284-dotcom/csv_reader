#pragma once

#include "csv_loader.hpp"
#include <cstddef>
#include <vector>

struct DifferenceStats {
    std::size_t count = 0;
    double mean_d = 0.0;
    double variance_d = 0.0;
    double stddev_d = 0.0;
    std::vector<double> differences; // d_i = baseline_i - treatment_i
};


DifferenceStats compute_paired_differences(const std::vector<PairedSample>& samples);