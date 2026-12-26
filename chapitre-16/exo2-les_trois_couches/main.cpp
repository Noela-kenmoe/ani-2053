#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

enum class RuleKind {
    Use,
    Test
};

struct RuleLine {
    RuleKind kind;
    std::string a;
    std::string b_or_word;
    std::string raw;
};

} 

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::unordered_map<std::string, int> layers;
    std::vector<RuleLine> rules;

    int count_layer1 = 0;
    int count_layer2 = 0;
    int count_layer3 = 0;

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

        if (cmd == "COMPOSANT") {
            std::string name;
            int layer = 0;
            if (iss >> name >> layer) {
                layers[name] = layer;
                if (layer == 1) {
                    ++count_layer1;
                } else if (layer == 2) {
                    ++count_layer2;
                } else if (layer == 3) {
                    ++count_layer3;
                }
            }
        } else if (cmd == "UTILISE") {
            std::string a;
            std::string b;
            if (iss >> a >> b) {
                rules.push_back(RuleLine{RuleKind::Use, a, b, line});
            }
        } else if (cmd == "TESTE") {
            std::string a;
            std::string word;
            if (iss >> a >> word) {
                rules.push_back(RuleLine{RuleKind::Test, a, word, line});
            }
        }
    }

    int mounts = 0;
    int guard_rails = 0;
    int unknowns = 0;

    std::vector<std::string> to_review;
    std::unordered_set<std::string> seen_review;

    auto mark_review = [&](const std::string& comp) {
        if (seen_review.insert(comp).second) {
            to_review.push_back(comp);
        }
    };

    for (const RuleLine& rule : rules) {
        const auto it_a = layers.find(rule.a);

        if (rule.kind == RuleKind::Use) {
            const auto it_b = layers.find(rule.b_or_word);
            if (it_a == layers.end() || it_b == layers.end()) {
                std::cout << rule.raw << " INCONNU\n";
                ++unknowns;
            } else if (it_a->second < it_b->second) {
                std::cout << rule.raw << " MONTEE\n";
                ++mounts;
                mark_review(rule.a);
            } else {
                std::cout << rule.raw << " OK\n";
            }
        } else {
            if (it_a == layers.end()) {
                std::cout << rule.raw << " INCONNU\n";
                ++unknowns;
            } else if (it_a->second == 1 || it_a->second == 2) {
                std::cout << rule.raw << " GARDE_FOU\n";
                ++guard_rails;
                mark_review(rule.a);
            } else {
                std::cout << rule.raw << " OK\n";
            }
        }
    }

    std::cout << "COUCHE1 " << count_layer1 << '\n';
    std::cout << "COUCHE2 " << count_layer2 << '\n';
    std::cout << "COUCHE3 " << count_layer3 << '\n';
    std::cout << "MONTEES " << mounts << '\n';
    std::cout << "GARDE_FOU " << guard_rails << '\n';
    std::cout << "INCONNUS " << unknowns << '\n';

    std::cout << "A_REVOIR";
    if (to_review.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& comp : to_review) {
            std::cout << ' ' << comp;
        }
    }
    std::cout << '\n';

    return 0;
}
