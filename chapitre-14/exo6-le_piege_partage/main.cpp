#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {

struct Correction {
    std ::string endroit ;
    long long appelants = 0 ;
} ;

struct InfoPiege {
    std ::set<std ::string> applications ;
    long long nb_commentaires = 0 ;
} ;

} // namespace

int main() {
    std ::size_t n = 0 ;
    if ( !(std ::cin >> n)) {
        return 0 ;
    }

    std ::vector<std ::string> ordre_etiquettes ;
    std ::set<std ::string> etiquettes_vues ;
    std ::map<std ::string, InfoPiege> pieges ;

    for (std ::size_t i = 0 ; i < n ; ++i) {
        std ::string application ;
        std ::string lieu ;
        std ::string etiquette ;

        if ( !(std ::cin >> application >> lieu >> etiquette)) {
            break ;
        }

        if (etiquettes_vues.insert(etiquette).second) {
            ordre_etiquettes.push_back(etiquette) ;
        }

        InfoPiege& info = pieges[etiquette] ;
        info.applications.insert(application) ;
        ++info.nb_commentaires ;
    }

    std ::size_t m = 0 ;
    std ::map<std ::string, Correction> meilleure_correction ;
    if (std ::cin >> m) {
        for (std ::size_t j = 0 ; j < m ; ++j) {
            std ::string etiquette ;
            std ::string endroit ;
            long long appelants = 0 ;

            if ( !(std ::cin >> etiquette >> endroit >> appelants)) {
                break ;
            }

            auto it = meilleure_correction.find(etiquette) ;
            if (it == meilleure_correction.end() || appelants < it->second.appelants) {
                meilleure_correction[etiquette] = Correction{endroit, appelants} ;
            }
        }
    }

    long long nb_bibliotheque = 0 ;
    long long nb_locaux = 0 ;
    long long commentaires_evites = 0 ;
    long long casse_total = 0 ;

    for (const std ::string& etiquette : ordre_etiquettes) {
        const InfoPiege& info = pieges[etiquette] ;
        const long long k = static_cast<long long>(info.applications.size()) ;

        if (k >= 2) {
            ++nb_bibliotheque ;
            commentaires_evites += info.nb_commentaires ;

            auto corr_it = meilleure_correction.find(etiquette) ;
            if (corr_it != meilleure_correction.end()) {
                const Correction& corr = corr_it->second ;
                casse_total += corr.appelants ;
                std ::cout << etiquette << " BIBLIOTHEQUE "  << k
                          << " CORRIGER "  << corr.endroit
                          << " CASSE "  << corr.appelants << "\n" ;
            } else {
                std ::cout << etiquette << " BIBLIOTHEQUE "  << k
                          << " CORRIGER AUCUN\n" ;
            }
        } else {
            ++nb_locaux ;
            std ::cout << etiquette << " LOCAL "  << k << "\n" ;
        }
    }

    std ::cout << "BIBLIOTHEQUE "  << nb_bibliotheque << "\n"   ;
    std ::cout << "LOCAUX "  << nb_locaux << "\n" ;
    std ::cout << "COMMENTAIRES_EVITES "  << commentaires_evites << "\n" ;
    std ::cout << "CASSE_TOTAL "  << casse_total << "\n" ;

    return 0 ;
}
