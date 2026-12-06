#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string kw_texture;
    int w = 0, h = 0;
    if (!(std::cin >> kw_texture >> w >> h)) {
        return 0;
    }

    std::vector<std::vector<long long>> tex(
        static_cast<size_t>(h), std::vector<long long>(static_cast<size_t>(w), 0));

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            std::cin >> tex[static_cast<size_t>(y)][static_cast<size_t>(x)];
        }
    }

    int k_tests = 0;
    if (!(std::cin >> k_tests)) {
        k_tests = 0;
    }

    long long aveugles = 0;
    long long echecs = 0;

    for (int t = 0; t < k_tests; ++t) {
        std::string nom, flip;
        if (!(std::cin >> nom >> flip)) {
            break;
        }

        std::vector<std::vector<long long>> actual(
            static_cast<size_t>(h), std::vector<long long>(static_cast<size_t>(w), 0));
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                std::cin >> actual[static_cast<size_t>(y)][static_cast<size_t>(x)];
            }
        }

        const bool flip_x = (flip.find('X') != std::string::npos);
        const bool flip_y = (flip.find('Y') != std::string::npos);

        std::vector<std::vector<long long>> expected(
            static_cast<size_t>(h), std::vector<long long>(static_cast<size_t>(w), 0));

        bool found_distinguishing = false;
        int dist_x = 0;
        int dist_y = 0;
        long long dist_val = 0;

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                const int src_x = flip_x ? (w - 1 - x) : x;
                const int src_y = flip_y ? (h - 1 - y) : y;
                const long long exp_val =
                    tex[static_cast<size_t>(src_y)][static_cast<size_t>(src_x)];
                expected[static_cast<size_t>(y)][static_cast<size_t>(x)] = exp_val;

                const long long orig_val =
                    tex[static_cast<size_t>(y)][static_cast<size_t>(x)];
                if (!found_distinguishing && exp_val != orig_val) {
                    found_distinguishing = true;
                    dist_x = x;
                    dist_y = y;
                    dist_val = exp_val;
                }
            }
        }

        if (!found_distinguishing) {
            std::cout << nom << " AVEUGLE\n";
            ++aveugles;
            continue;
        }

        long long diff_count = 0;
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                if (actual[static_cast<size_t>(y)][static_cast<size_t>(x)] !=
                    expected[static_cast<size_t>(y)][static_cast<size_t>(x)]) {
                    ++diff_count;
                }
            }
        }

        if (diff_count == 0) {
            std::cout << nom << " PIXEL " << dist_x << " " << dist_y
                      << " ATTENDU " << dist_val << " OK\n";
        } else {
            std::cout << nom << " PIXEL " << dist_x << " " << dist_y
                      << " ATTENDU " << dist_val << " ECHEC " << diff_count << "\n";
            ++echecs;
        }
    }

    std::cout << "AVEUGLES " << aveugles << "\n";
    std::cout << "ECHECS " << echecs << "\n";

    return 0;
}
