#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct LineInfo {
    int num = 0;
    std::string author;
    std::vector<int> deps;
    std::string text;
};

}  

int main() {
    std::string kw_defaut;
    int r = 0;
    if (!(std::cin >> kw_defaut >> r)) {
        return 0;
    }

    std::vector<bool> is_fault_line(100005, false);
    std::vector<int> fault_lines;
    fault_lines.reserve(static_cast<size_t>(std::max(0, r)));

    for (int i = 0; i < r; ++i) {
        int l = 0;
        if (std::cin >> l) {
            fault_lines.push_back(l);
            if (l >= 0 && l < static_cast<int>(is_fault_line.size())) {
                is_fault_line[static_cast<size_t>(l)] = true;
            }
        }
    }

    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    std::string dummy;
    std::getline(std::cin, dummy);
    std::vector<LineInfo> lines(static_cast<size_t>(std::max(0, n)));
    for (int i = 0; i < n; ++i) {
        std::string raw_line;
        if (!std::getline(std::cin, raw_line)) {
            break;
        }
        if (!raw_line.empty() && raw_line.back() == '\r') {
            raw_line.pop_back();
        }
        std::istringstream iss(raw_line);
        LineInfo info;
        int d = 0;
        iss >> info.num >> info.author >> d;
        if (info.num >= static_cast<int>(is_fault_line.size())) {
            is_fault_line.resize(static_cast<size_t>(info.num + 16), false);
        }

        info.deps.reserve(static_cast<size_t>(std::max(0, d)));
        for (int j = 0; j < d; ++j) {
            int dep = 0;
            if (iss >> dep) {
                info.deps.push_back(dep);
            }
        }

        std::string rest;
        std::getline(iss, rest);
        if (!rest.empty() && rest.front() == ' ') {
            rest.erase(rest.begin());
        }
        info.text = rest;
        lines[static_cast<size_t>(i)] = info;
    }
    int max_k = 0;
    for (const auto& info : lines) {
        if (info.num > max_k) {
            max_k = info.num;
        }
    }
    std::vector<int> num_to_idx(static_cast<size_t>(max_k + 1), -1);
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].num >= 0 && lines[i].num <= max_k) {
            num_to_idx[static_cast<size_t>(lines[i].num)] = static_cast<int>(i);
        }
    }

    std::vector<bool> kept(lines.size(), true);
    long long essais = 0;
    long long refus = 0;
    std::vector<int> decisives;

    for (int idx = static_cast<int>(lines.size()) - 1; idx >= 0; --idx) {
        if (!kept[static_cast<size_t>(idx)]) {
            continue;
        }

        ++essais;
        kept[static_cast<size_t>(idx)] = false;

        bool compiles = true;
        for (size_t m = 0; m < lines.size(); ++m) {
            if (!kept[m]) {
                continue;
            }
            for (int dep : lines[m].deps) {
                if (dep < 0 || dep > max_k || num_to_idx[static_cast<size_t>(dep)] < 0) {
                    compiles = false;
                    break;
                }
                const int dep_idx = num_to_idx[static_cast<size_t>(dep)];
                if (!kept[static_cast<size_t>(dep_idx)]) {
                    compiles = false;
                    break;
                }
            }
            if (!compiles) {
                break;
            }
        }

        if (!compiles) {
            kept[static_cast<size_t>(idx)] = true;
            ++refus;
            continue;
        }

        bool fault_present = true;
        for (int fl : fault_lines) {
            if (fl < 0 || fl > max_k) {
                fault_present = false;
                break;
            }
            const int fl_idx = num_to_idx[static_cast<size_t>(fl)];
            if (fl_idx < 0 || !kept[static_cast<size_t>(fl_idx)]) {
                fault_present = false;
                break;
            }
        }

        if (!fault_present) {
            kept[static_cast<size_t>(idx)] = true;
            decisives.push_back(lines[static_cast<size_t>(idx)].num);
        }
    }

    std::sort(decisives.begin(), decisives.end());

    long long kept_count = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (kept[i]) {
            ++kept_count;
            std::cout << lines[i].num << " " << lines[i].text << "\n";
        }
    }

    std::cout << "LIGNES " << kept_count << "\n";
    std::cout << "ESSAIS " << essais << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "DECISIVES";
    for (int d_num : decisives) {
        std::cout << " " << d_num;
    }
    std::cout << "\n";

    int smallest_app_decisive = -1;
    for (int d_num : decisives) {
        if (d_num >= 0 && d_num <= max_k) {
            const int d_idx = num_to_idx[static_cast<size_t>(d_num)];
            if (d_idx >= 0 && lines[static_cast<size_t>(d_idx)].author == "APP") {
                if (smallest_app_decisive == -1 || d_num < smallest_app_decisive) {
                    smallest_app_decisive = d_num;
                }
            }
        }
    }

    if (smallest_app_decisive != -1) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << smallest_app_decisive << "\n";
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}

