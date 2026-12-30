#include "csv_loader.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <fstream>
#include <string_view>

using namespace std;

namespace {

string_view trim(string_view sv) noexcept {
    while (!sv.empty() && isspace(static_cast<unsigned char>(sv.front()))) {
        sv.remove_prefix(1);
    }
    while (!sv.empty() && isspace(static_cast<unsigned char>(sv.back()))) {
        sv.remove_suffix(1);
    }
    return sv;
}

vector<string_view> split_csv_line(string_view line) {
    if (!line.empty() && line.back() == '\r') {
        line.remove_suffix(1);
    }

    vector<string_view> fields;
    size_t start = 0;
    while (start <= line.size()) {
        const size_t comma = line.find(',', start);
        if (comma == string_view::npos) {
            fields.push_back(trim(line.substr(start)));
            break;
        }
        fields.push_back(trim(line.substr(start, comma - start)));
        start = comma + 1;
    }
    return fields;
}

bool parse_double(string_view sv, double& out) noexcept {
    if (sv.empty()) return false;
    if (sv.front() == '+') sv.remove_prefix(1);
    
    double value = 0.0;
    const auto* begin = sv.data();
    const auto* end = begin + sv.size();
    const auto [ptr, ec] = from_chars(begin, end, value);
    if (ec != errc{} || ptr != end) return false;
    
    out = value;
    return true;
}

struct ColumnResult {
    vector<double> values;
    size_t skipped_rows = 0;
    string error;
};

ColumnResult extract_column(const fs::path& path, size_t target_col) {
    ColumnResult res;
    ifstream input(path, ios::in);
    if (!input.is_open()) {
        res.error = "Failed to open file: " + path.string();
        return res;
    }

    string line;
    size_t line_number = 0;
    bool saw_data_row = false;

    while (getline(input, line)) {
        ++line_number;
        const string_view trimmed = trim(line);

        // 1. Skip comment/metadata lines starting with '#'
        if (trimmed.empty() || trimmed.front() == '#') {
            continue;
        }

        const auto fields = split_csv_line(line);

        // 2. Skip non-CSV title/header lines prior to reaching data rows
        if (target_col >= fields.size()) {
            if (!saw_data_row) {
                ++res.skipped_rows;
                continue; // Auto-skip title/preamble line
            }
            res.error = "Row at line " + to_string(line_number) + 
                        " does not contain column index " + to_string(target_col) + 
                        " in file " + path.string();
            res.values.clear();
            return res;
        }

        double val = 0.0;
        if (!parse_double(fields[target_col], val)) {
            // 3. Skip header text row (e.g. #status, reason, decode_s...) if not caught by '#'
            if (!saw_data_row) {
                ++res.skipped_rows;
                continue;
            }
            res.error = "Non-numeric value '" + string(fields[target_col]) + 
                        "' at line " + to_string(line_number) + " in file " + path.string();
            res.values.clear();
            return res;
        }

        saw_data_row = true;
        res.values.push_back(val);
    }

    if (res.values.empty() && res.error.empty()) {
        res.error = "No valid data rows found in file: " + path.string();
    }

    return res;
}

}  // namespace

ParseResult load_paired_files(
    const fs::path& baseline_path,
    const fs::path& treatment_path,
    size_t target_col
) {
    ParseResult result;

    const auto base_res = extract_column(baseline_path, target_col);
    if (!base_res.error.empty()) {
        result.error = "Baseline File Error: " + base_res.error;
        return result;
    }

    const auto treat_res = extract_column(treatment_path, target_col);
    if (!treat_res.error.empty()) {
        result.error = "Treatment File Error: " + treat_res.error;
        return result;
    }

    if (base_res.values.size() != treat_res.values.size()) {
        result.error = "Sample size mismatch! Baseline has " + 
                       to_string(base_res.values.size()) + 
                       " rows, but Treatment has " + 
                       to_string(treat_res.values.size()) + " rows.";
        return result;
    }

    result.baseline_skipped = base_res.skipped_rows;
    result.treatment_skipped = treat_res.skipped_rows;

    result.samples.reserve(base_res.values.size());
    for (size_t i = 0; i < base_res.values.size(); ++i) {
        result.samples.push_back(PairedSample{
            i + 1,
            base_res.values[i],
            treat_res.values[i]
        });
    }

    return result;
}