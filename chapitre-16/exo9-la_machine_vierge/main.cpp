#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct Need {
    std::string file;
    std::string moment;
};

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Need> needs;
    std::unordered_set<std::string> delivered;
    std::unordered_set<std::string> present;
    std::vector<std::string> session_actions;
    std::unordered_set<std::string> session_moments;
    session_moments.insert("LANCEMENT");

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) {
            continue;
        }

        if (cmd == "BESOIN") {
            std::string file;
            std::string moment;
            if (iss >> file >> moment) {
                needs.push_back(Need{file, moment});
            }
        } else if (cmd == "LIVRE") {
            std::string file;
            if (iss >> file) {
                delivered.insert(file);
                present.insert(file);
            }
        } else if (cmd == "SEANCE") {
            std::string action;
            while (iss >> action) {
                session_actions.push_back(action);
                session_moments.insert(action);
            }
        }
    }

    std::vector<std::string> moments;
    moments.reserve(1 + session_actions.size());
    moments.push_back("LANCEMENT");
    for (const std::string& action : session_actions) {
        moments.push_back(action);
    }

    std::unordered_map<std::string, std::vector<std::string>> needs_by_moment;
    for (const Need& need : needs) {
        needs_by_moment[need.moment].push_back(need.file);
    }

    int trial_count = 0;
    int added_count = 0;

    while (true) {
        ++trial_count;
        bool found_missing = false;
        std::string missing_moment;
        std::string missing_file;

        for (const std::string& moment : moments) {
            const auto it = needs_by_moment.find(moment);
            if (it == needs_by_moment.end()) {
                continue;
            }
            for (const std::string& file : it->second) {
                if (present.find(file) == present.end()) {
                    found_missing = true;
                    missing_moment = moment;
                    missing_file = file;
                    break;
                }
            }
            if (found_missing) {
                break;
            }
        }

        if (!found_missing) {
            std::cout << "ESSAI " << trial_count << " OK\n";
            break;
        }

        std::cout << "ESSAI " << trial_count << ' ' << missing_moment
                  << " MANQUE " << missing_file << '\n';
        present.insert(missing_file);
        ++added_count;
    }

    std::vector<std::string> risks;
    std::unordered_set<std::string> seen_risks;
    for (const Need& need : needs) {
        const bool touched = (session_moments.find(need.moment) != session_moments.end());
        const bool was_delivered = (delivered.find(need.file) != delivered.end());
        if (!touched && !was_delivered) {
            if (seen_risks.insert(need.file).second) {
                risks.push_back(need.file);
            }
        }
    }

    std::cout << "ESSAIS " << trial_count << '\n';
    std::cout << "AJOUTES " << added_count << '\n';
    std::cout << "RISQUES";
    if (risks.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& risk : risks) {
            std::cout << ' ' << risk;
        }
    }
    std::cout << '\n';

    return 0;
}
