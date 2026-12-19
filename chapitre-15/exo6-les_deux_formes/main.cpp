 #include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t count = 0;
    std::uint64_t itemSize = 0;
    if (!(std::cin >> count >> itemSize)) {
        return 0;
    }

    std::size_t m = 0;
    if (!(std::cin >> m)) {
        m = 0;
    }

    std::uint64_t totalInverse = 0;
    std::uint64_t totalSnapshot = 0;
    std::uint64_t moreExpensiveCount = 0;
    std::unordered_set<std::string> distinctOps;

    for (std::size_t i = 0; i < m; ++i) {
        std::string op;
        if (!(std::cin >> op)) {
            break;
        }

        std::uint64_t k = 0;
        std::uint64_t inverseCost = 0;

        if (op == "DEPLACER") {
            std::cin >> k;
            inverseCost = 8ULL + 4ULL * k;
        } else if (op == "TOURNER") {
            std::cin >> k;
            inverseCost = 4ULL + 4ULL * k;
        } else if (op == "REORDONNER") {
            inverseCost = 8ULL;
        } else if (op == "SUPPRIMER") {
            std::cin >> k;
            inverseCost = k * (itemSize + 4ULL);
        } else if (op == "RANGER") {
            std::cin >> k;
            inverseCost = 12ULL * k;
        } else if (op == "AJOUTER") {
            std::cin >> k;
            inverseCost = 4ULL * k;
        } else {
            continue;
        }

        const std::uint64_t snapshotCost = count * itemSize;
        const bool keepInverse = inverseCost < snapshotCost;
        const char* retained = keepInverse ? "INVERSE" : "INSTANTANE";

        distinctOps.insert(op);
        totalInverse += inverseCost;
        totalSnapshot += snapshotCost;
        if (!keepInverse) {
            ++moreExpensiveCount;
        }

        std::cout << op << " INVERSE " << inverseCost
                  << " INSTANTANE " << snapshotCost
                  << " RETENU " << retained << '\n';

        if (op == "SUPPRIMER") {
            count = (k <= count) ? (count - k) : 0ULL;
        } else if (op == "AJOUTER") {
            count += k;
        }
    }

    std::cout << "TOTAL_INVERSE " << totalInverse << '\n';
    std::cout << "TOTAL_INSTANTANE " << totalSnapshot << '\n';
    std::cout << "INVERSES_A_ECRIRE " << distinctOps.size() << '\n';
    std::cout << "PLUS_CHERES " << moreExpensiveCount << '\n';
    std::cout << "ELEMENTS " << count << '\n';

    return 0;
}
