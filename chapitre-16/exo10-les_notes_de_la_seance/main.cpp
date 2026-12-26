#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct FixItem {
    std::string name;
    int max_value = 0;
    long long cost = 0;
    int first_rank = 0;
};

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int notes_count = 0;
    int hesitations_count = 0;
    int questions_count = 0;
    int workarounds_count = 0;
    int untried_count = 0;
    int abandons_count = 0;
    int undos_count = 0;

    std::string first_undo_time;
    bool has_undo = false;

    std::vector<std::string> most_severe;
    std::unordered_set<std::string> seen_severe;

    std::vector<FixItem> fixes;
    std::unordered_map<std::string, std::size_t> fix_index;

    int kept_rank = 0;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string time_str;
        std::string genre;
        long long seconds = 0;
        int value = 0;
        long long cost = 0;
        std::string name;

        if (!(iss >> time_str >> genre >> seconds >> value >> cost >> name)) {
            continue;
        }

        if (genre == "HESITATION" && seconds < 3) {
            continue;
        }

        ++notes_count;
        if (genre == "HESITATION") {
            ++hesitations_count;
        } else if (genre == "QUESTION") {
            ++questions_count;
        } else if (genre == "CONTOURNEMENT") {
            ++workarounds_count;
        } else if (genre == "NON_ESSAYE") {
            ++untried_count;
        } else if (genre == "ABANDON") {
            ++abandons_count;
            if (seen_severe.insert(name).second) {
                most_severe.push_back(name);
            }
        } else if (genre == "ANNULATION") {
            ++undos_count;
            if (!has_undo) {
                has_undo = true;
                first_undo_time = time_str;
            }
        }

        auto it = fix_index.find(name);
        if (it == fix_index.end()) {
            const std::size_t idx = fixes.size();
            fix_index[name] = idx;
            fixes.push_back(FixItem{name, value, cost, kept_rank});
        } else {
            FixItem& item = fixes[it->second];
            if (value > item.max_value) {
                item.max_value = value;
            }
            item.cost = cost;
        }

        ++kept_rank;
    }

    std::vector<FixItem> same_day;
    std::vector<FixItem> later;

    for (const FixItem& item : fixes) {
        if (item.cost <= 5) {
            same_day.push_back(item);
        } else {
            later.push_back(item);
        }
    }

    std::sort(same_day.begin(), same_day.end(), [](const FixItem& a, const FixItem& b) {
        return a.first_rank < b.first_rank;
    });

    std::sort(later.begin(), later.end(), [](const FixItem& a, const FixItem& b) {
        if (a.max_value != b.max_value) {
            return a.max_value > b.max_value;
        }
        if (a.cost != b.cost) {
            return a.cost < b.cost;
        }
        return a.first_rank < b.first_rank;
    });

    std::cout << "NOTES " << notes_count << '\n';
    std::cout << "HESITATIONS " << hesitations_count << '\n';
    std::cout << "QUESTIONS " << questions_count << '\n';
    std::cout << "CONTOURNEMENTS " << workarounds_count << '\n';
    std::cout << "NON_ESSAYES " << untried_count << '\n';
    std::cout << "ABANDONS " << abandons_count << '\n';
    std::cout << "ANNULATIONS " << undos_count << '\n';
    std::cout << "PREMIERE_ANNULATION " << (has_undo ? first_undo_time : "AUCUNE") << '\n';

    std::cout << "LE_PLUS_GRAVE";
    if (most_severe.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& s : most_severe) {
            std::cout << ' ' << s;
        }
    }
    std::cout << '\n';

    std::cout << "JOUR_MEME";
    if (same_day.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const FixItem& item : same_day) {
            std::cout << ' ' << item.name;
        }
    }
    std::cout << '\n';

    std::cout << "ENSUITE";
    if (later.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const FixItem& item : later) {
            std::cout << ' ' << item.name;
        }
    }
    std::cout << '\n';

    return 0;
}


