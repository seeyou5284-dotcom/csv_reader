#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct PairedSample {
    std::size_t line_number = 0;
    double baseline = 0.0;   // Set 1 (x_i) from File 1
    double treatment = 0.0;  // Set 2 (y_i) from File 2
};

struct ParseResult {
    std::vector<PairedSample> samples;
    std::size_t baseline_skipped = 0;
    std::size_t treatment_skipped = 0;
    std::string error;

    [[nodiscard]] bool ok() const noexcept {
        return error.empty();
    }
};

// Ingests two CSV/log files, extracting values at target_col (0-indexed; default 2 = 3rd column "decode_s").
ParseResult load_paired_files(
    const fs::path& baseline_path,
    const fs::path& treatment_path,
    std::size_t target_col = 2
);