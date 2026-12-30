#include "stats.hpp"
#include "z_test.hpp"
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Usage: " << argv[ 0 ] << " <baseline.csv> <treatment.csv> [target_col_index]\n";
        return 1;
    }

    size_t target_col = 2;
    if (argc >= 4) {
        target_col = static_cast<size_t>(stoi(argv[ 3 ]));
    }

    const ParseResult res = load_paired_files(argv[ 1 ], argv[ 2 ], target_col);
    if (!res.ok()) {
        cerr << "Error: " << res.error << '\n';
        return 1;
    }

    const double alpha = 0.05; // 95% Confidence Level
    const DifferenceStats stats = compute_paired_differences(res.samples);
    const ZTestResult z_res = perform_z_test(stats, alpha);

    cout << fixed << setprecision(6);
    cout << "=== Paired Sample Statistics ===\n";
    cout << "Sample Size (N)     : " << stats.count << "\n";
    cout << "Mean Difference (d̄) : " << stats.mean_d << " s\n";
    cout << "Sample Variance (s²): " << stats.variance_d << "\n";
    cout << "Sample Std Dev (s_d): " << stats.stddev_d << " s\n\n";

    cout << "=== Paired Z-Test Results (α = " << alpha << ") ===\n";
    cout << "Standard Error (SE) : " << z_res.std_error << " s\n";
    cout << "Z-Statistic         : " << z_res.z_stat << "\n";
    cout << "p-value (two-tailed): " << z_res.p_value << "\n";
    cout << "Critical Z (z_crit) : " << z_res.z_critical << "\n";
    cout << "Margin of Error (ME): ±" << z_res.margin_of_error << " s\n";
    cout << "95.0% Confidence Int: [" << z_res.ci_lower << " s, " << z_res.ci_upper << " s]\n";
    cout << "Hypothesis Decision : " 
         << (z_res.reject_null ? "REJECT Null Hypothesis (Statistically Significant)" 
                               : "FAIL TO REJECT Null Hypothesis (No Significant Difference)") 
         << "\n";

    return 0;
}
