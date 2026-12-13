#include <iostream>
#include <map>
#include <string>

namespace {

std ::string trouver_debordement(const std ::map<std ::string, std ::size_t>& dossiers) {
    if (dossiers.size() < 2) {
        return "AUCUN" ;
    }

    std ::string meilleur_dossier ;
    std ::size_t max_count = 0 ;
    bool egalite_en_tete = false ;

    for (const auto& [nom, compte] : dossiers) {
        if (compte > max_count) {
            max_count = compte ;
            meilleur_dossier = nom ;
            egalite_en_tete = false ;
        } else if (compte == max_count && max_count > 0) {
            egalite_en_tete = true ;
        }
    }

    if (egalite_en_tete || max_count < 6) {
        return "AUCUN" ;
    }

    for (const auto& [nom, compte] : dossiers) {
        if (nom == meilleur_dossier) {
            continue ;
        }
        // Condition : max_count >= 3 * compte (evite toute division)
        if (max_count < 3 * compte) {
            return "AUCUN" ;
        }
    }

    return meilleur_dossier ;
}

} 

int main() {
    std::map<std ::string, std ::size_t> dossiers ;
    std::size_t racine = 0 ;
    std::size_t total_fichiers = 0 ;

    std::string chemin ;
    while (std ::cin >> chemin) {
        if (chemin.empty()) {
            continue ;
        }
        ++total_fichiers ;
        const std ::size_t slash_pos = chemin.find("/") ;
        if (slash_pos == std ::string ::npos) {
            ++racine ;
        } else {
            const std ::string dossier = chemin.substr(0, slash_pos) ;
            ++dossiers[dossier] ;
        }
    }

    for (const auto& [nom, compte] : dossiers) {
        std::cout << nom << " " << compte << "\n" ;
    }

    const std ::string deborde = trouver_debordement(dossiers) ;

    std::cout << "RACINE "  << racine << "\n" ;
    std::cout << "DOSSIERS "   << dossiers.size() << "\n" ;
    std::cout << "FICHIERS "  << total_fichiers << "\n" ;
    std::cout << "DEBORDE "  << deborde << "\n" ;

    return 0 ;
}
