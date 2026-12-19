#include <cstddef>
#include <iostream>
#include <string>

namespace {

struct Verdict {
    const char* cause;
    const char* action;
    int questions;
    int bucket; // 0: FORMAT, 1: EXPORTATEUR, 2: CHARGEUR, 3: INEXPLIQUE, 4: A_VERIFIER
};

Verdict EvaluateLoss(const std::string& r1, const std::string& r2, const std::string& r3) {
    const std::string* responses[3] = {&r1, &r2, &r3};
    const char* unknownActions[3] = {
        "LIRE_LA_NORME",
        "OUVRIR_LES_OCTETS",
        "LIRE_LE_CHARGEUR"
    };
    const char* noCauses[3] = {
        "FORMAT",
        "EXPORTATEUR",
        "CHARGEUR"
    };
    const char* noActions[3] = {
        "CHANGER_DE_FORMAT",
        "PARLER_A_L_ARTISTE",
        "CORRIGER_LE_CHARGEUR"
    };
    const int noBuckets[3] = {0, 1, 2};

    for (int i = 0; i < 3; ++i) {
        const std::string& r = *responses[i];
        if (r == "OUI") {
            continue;
        }
        if (r == "NON") {
            return Verdict{noCauses[i], noActions[i], i + 1, noBuckets[i]};
        }
        return Verdict{"A_VERIFIER", unknownActions[i], i + 1, 4};
    }

    return Verdict{"INEXPLIQUE", "CHERCHER_AILLEURS", 3, 3};
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::size_t countFormat = 0;
    std::size_t countExporter = 0;
    std::size_t countLoader = 0;
    std::size_t countUnexplained = 0;
    std::size_t countToVerify = 0;
    std::size_t totalQuestions = 0;

    for (std::size_t i = 0; i < n; ++i) {
        std::string prop;
        std::string r1;
        std::string r2;
        std::string r3;
        if (!(std::cin >> prop >> r1 >> r2 >> r3)) {
            break;
        }

        const Verdict v = EvaluateLoss(r1, r2, r3);
        totalQuestions += static_cast<std::size_t>(v.questions);

        switch (v.bucket) {
            case 0: ++countFormat; break;
            case 1: ++countExporter; break;
            case 2: ++countLoader; break;
            case 3: ++countUnexplained; break;
            case 4: ++countToVerify; break;
            default: break;
        }

        std::cout << prop << ' ' << v.cause << ' ' << v.action << ' ' << v.questions << '\n';
    }

    const std::size_t loaderNotAtFault = countFormat + countExporter;

    std::cout << "FORMAT " << countFormat << '\n';
    std::cout << "EXPORTATEUR " << countExporter << '\n';
    std::cout << "CHARGEUR " << countLoader << '\n';
    std::cout << "INEXPLIQUE " << countUnexplained << '\n';
    std::cout << "A_VERIFIER " << countToVerify << '\n';
    std::cout << "QUESTIONS " << totalQuestions << '\n';
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << loaderNotAtFault << '\n';

    return 0;
}
