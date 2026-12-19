#include <cstddef>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t depth = 0;
    long long value = 0;
    if (!(std::cin >> depth >> value)) {
        return 0;
    }

    std::deque<long long> past;
    std::vector<long long> future;
    long long lastGesture = 0;

    std::size_t pushedCount = 0;
    std::size_t mergedCount = 0;
    std::size_t forgottenCount = 0;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "AVANT") {
            long long g = 0;
            if (!(std::cin >> g)) {
                break;
            }
            if (g != 0 && g == lastGesture && !past.empty()) {
                ++mergedCount;
            } else {
                lastGesture = g;
                past.push_back(value);
                ++pushedCount;
                future.clear();

                while (past.size() > depth) {
                    past.pop_front();
                    ++forgottenCount;
                }
            }
        } else if (cmd == "POSER") {
            long long v = 0;
            if (!(std::cin >> v)) {
                break;
            }
            value = v;
        } else if (cmd == "FIN") {
            lastGesture = 0;
        } else if (cmd == "ANNULER") {
            if (past.empty()) {
                std::cout << "ANNULER RIEN\n";
            } else {
                future.push_back(value);
                value = past.back();
                past.pop_back();
                lastGesture = 0;
                std::cout << "ANNULER " << value << '\n';
            }
        } else if (cmd == "REFAIRE") {
            if (future.empty()) {
                std::cout << "REFAIRE RIEN\n";
            } else {
                past.push_back(value);
                value = future.back();
                future.pop_back();
                lastGesture = 0;
                std::cout << "REFAIRE " << value << '\n';
            }
        } else if (cmd == "VIDER") {
            past.clear();
            future.clear();
            lastGesture = 0;
        }
    }

    std::cout << "VALEUR " << value << '\n';
    std::cout << "PASSES " << past.size() << '\n';
    std::cout << "FUTURS " << future.size() << '\n';
    std::cout << "EMPILES " << pushedCount << '\n';
    std::cout << "FUSIONNES " << mergedCount << '\n';
    std::cout << "OUBLIES " << forgottenCount << '\n';

    return 0;
}
