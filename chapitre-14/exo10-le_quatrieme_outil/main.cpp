#include <iostream>
#include <string>
#include <vector>

namespace {

struct Evenement {
    long long minute = 0;
    std::string action;
};

int rang_pas(const std::string& action) {
    if (action == "MESURE") {
        return 0;
    }
    if (action == "CARTE") {
        return 1;
    }
    if (action == "LISTE") {
        return 2;
    }
    if (action == "PROPOSITION") {
        return 3;
    }
    return -1;
}

} // namespace

int main() {
    std::vector<Evenement> journal;
    long long minute = 0;
    std::string action;

    while (std::cin >> minute >> action) {
        journal.push_back(Evenement{minute, action});
        if (action == "FIN") {
            break;
        }
    }

    if (journal.empty()) {
        return 0;
    }

    long long duree_mesure = 0;
    long long duree_carte = 0;
    long long duree_liste = 0;
    long long duree_proposition = 0;
    long long duree_source = 0;
    long long source_avant_carte = 0;

    long long premiere_minute_carte = -1;
    for (const Evenement& ev : journal) {
        if (ev.action == "CARTE") {
            premiere_minute_carte = ev.minute;
            break;
        }
    }

    long long premiere_app[4] = {-1, -1, -1, -1};
    bool vu_pas[4] = {false, false, false, false};

    for (std::size_t i = 0; i + 1 < journal.size(); ++i) {
        const long long debut = journal[i].minute;
        const long long duree = journal[i + 1].minute - debut;
        const std::string& act = journal[i].action;

        const int idx = rang_pas(act);
        if (idx >= 0) {
            if (!vu_pas[idx]) {
                vu_pas[idx] = true;
                premiere_app[idx] = debut;
            }
            if (idx == 0) {
                duree_mesure += duree;
            } else if (idx == 1) {
                duree_carte += duree;
            } else if (idx == 2) {
                duree_liste += duree;
            } else if (idx == 3) {
                duree_proposition += duree;
            }
        } else if (act == "SOURCE") {
            duree_source += duree;
            if (premiere_minute_carte < 0 || debut < premiere_minute_carte) {
                source_avant_carte += duree;
            }
        }
    }

    int livrables = 0;
    for (int k = 0; k < 4; ++k) {
        if (vu_pas[k]) {
            ++livrables;
        }
    }

    const long long temps_total = journal.back().minute - journal.front().minute;

    std::string verdict = "METHODE_TENUE";
    if (livrables < 4) {
        verdict = "INCOMPLET";
    } else if (!(premiere_app[0] < premiere_app[1] &&
                 premiere_app[1] < premiere_app[2] &&
                 premiere_app[2] < premiere_app[3])) {
        verdict = "DESORDRE";
    } else if (source_avant_carte > 0) {
        verdict = "SOURCE_TROP_TOT";
    } else if (temps_total > 120) {
        verdict = "HORS_TEMPS";
    }

    std::cout << "MESURE " << duree_mesure << '\n';
    std::cout << "CARTE " << duree_carte << '\n';
    std::cout << "LISTE " << duree_liste << '\n';
    std::cout << "PROPOSITION " << duree_proposition << '\n';
    std::cout << "SOURCE " << duree_source << '\n';
    std::cout << "SOURCE_AVANT_CARTE " << source_avant_carte << '\n';
    std::cout << "LIVRABLES " << livrables << '\n';
    std::cout << "TEMPS " << temps_total << '\n';
    std::cout << "VERDICT " << verdict << '\n';

    return 0;
}

