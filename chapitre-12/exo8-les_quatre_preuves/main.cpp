#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string kw_warn;
    long long before_warn = 0;
    long long after_warn = 0;
    if (!(std::cin >> kw_warn >> before_warn >> after_warn)) {
        return 0;
    }

    std::string kw_tests;
    long long total_tests = 0;
    long long failed_tests = 0;
    if (!(std::cin >> kw_tests >> total_tests >> failed_tests)) {
        return 0;
    }

    std::string kw_cap;
    int h = 0;
    int w = 0;
    if (!(std::cin >> kw_cap >> h >> w)) {
        return 0;
    }

    std::vector<std::string> before_cap(static_cast<size_t>(h));
    for (int r = 0; r < h; ++r) {
        std::cin >> before_cap[static_cast<size_t>(r)];
    }

    std::vector<std::string> after_cap(static_cast<size_t>(h));
    for (int r = 0; r < h; ++r) {
        std::cin >> after_cap[static_cast<size_t>(r)];
    }

    std::string kw_usage;
    std::string usage_status;
    std::cin >> kw_usage >> usage_status;

    long long total_cost = 0;
    int broken_proof = 0;

    std::string res_1;
    std::string res_2 = "NON_JOUEE";
    std::string res_3 = "NON_JOUEE";
    std::string res_4 = "NON_JOUEE";

    total_cost += 30;
    if (after_warn <= before_warn) {
        res_1 = "OK";
    } else {
        const long long diff = after_warn - before_warn;
        res_1 = "ECHEC +" + std::to_string(diff);
        broken_proof = 1;
    }

    if (broken_proof == 0) {
        total_cost += 60;
        if (total_tests == 0) {
            res_2 = "ECHEC AUCUN_TEST";
            broken_proof = 2;
        } else if (failed_tests > 0) {
            res_2 = "ECHEC " + std::to_string(failed_tests);
            broken_proof = 2;
        } else {
            res_2 = "OK " + std::to_string(total_tests);
        }
    }

    if (broken_proof == 0) {
        total_cost += 180;
        long long diff_pixels = 0;
        int first_row = 0;
        int first_col = 0;

        for (int r = 0; r < h; ++r) {
            const std::string& row_b = before_cap[static_cast<size_t>(r)];
            const std::string& row_a = after_cap[static_cast<size_t>(r)];
            for (int c = 0; c < w; ++c) {
                const char pb = (c < static_cast<int>(row_b.size())) ? row_b[static_cast<size_t>(c)] : '\0';
                const char pa = (c < static_cast<int>(row_a.size())) ? row_a[static_cast<size_t>(c)] : '\0';
                if (pb != pa) {
                    if (diff_pixels == 0) {
                        first_row = r + 1;
                        first_col = c + 1;
                    }
                    ++diff_pixels;
                }
            }
        }

        if (diff_pixels == 0) {
            res_3 = "OK";
        } else {
            res_3 = "ECHEC " + std::to_string(diff_pixels) + " " +
                    std::to_string(first_row) + " " +
                    std::to_string(first_col);
            broken_proof = 3;
        }
    }

    if (broken_proof == 0) {
        total_cost += 600;
        if (usage_status == "RAS") {
            res_4 = "OK";
        } else {
            res_4 = "ECHEC";
            broken_proof = 4;
        }
    }
    std::cout << "1 COMPILATION " << res_1 << "\n";
    std::cout << "2 TESTS " << res_2 << "\n";
    std::cout << "3 CAPTURES " << res_3 << "\n";
    std::cout << "4 USAGE " << res_4 << "\n";
    std::cout << "COUT " << total_cost << "\n";
    if (broken_proof == 0) {
        std::cout << "VERDICT RIEN_CASSE\n";
    } else {
        std::cout << "VERDICT CASSE " << broken_proof << "\n";
    }

    return 0;
}
