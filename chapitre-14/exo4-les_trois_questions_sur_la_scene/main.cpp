#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace {

bool ajoute_unique(const std ::string& valeur, std ::vector<std ::string>& ordre, std ::set<std ::string>& vus) {
    if (vus.insert(valeur).second) {
        ordre.push_back(valeur) ;
        return true ;
    }
    return false ;
}

std ::string extraire_nom_application(const std ::string& chemin) {
    // format garanti : applications/<nomapp>/…
    const std ::string prefixe = "Applications/" ;
    if (chemin.rfind(prefixe, 0) != 0) {
        return " " ;
    }
    const std ::size_t debut = prefixe.size() ;
    const std ::size_t fin = chemin.find("/", debut) ;
    if (fin == std ::string ::npos) {
        return chemin.substr(debut) ;
    }
    return chemin.substr(debut, fin - debut) ;
}

std ::string formater_appelants_verdict(const std ::set<std ::string>& appelants_uniques) {
    if (appelants_uniques.empty()) {
        return "PERSONNE " ;
    }

    std ::set<std ::string> applications ;
    for (const std ::string& chemin : appelants_uniques) {
        if (chemin.rfind("Engine/", 0) == 0 || chemin.rfind("Kernel/", 0) == 0) {
            return "MOTEUR"  ;
        }
        const std ::string app = extraire_nom_application(chemin) ;
        if ( !app.empty()) {
            applications.insert(app) ;
        }
    }

    if (applications.size() == 1) {
        return "UNE_APPLICATION " + *applications.begin() ;
    }
    return "APPLICATION"  + std ::to_string(applications.size()) ;
}

} // namespace

int main() {
    std ::vector<std ::string> membres_ordre ;
    std ::set<std ::string> membres_vus ;

    std ::vector<std ::string> promesses_ordre ;
    std ::set<std ::string> promesses_vues ;

    std ::set<std ::string> appelants_uniques ;
    long long corps_evites = 0 ;

    std ::string genre ;
    while (std ::cin >> genre) {
        if (genre == "MEMEBRE") {
            std ::string nom ;
            if (std ::cin >> nom) {
                ajoute_unique(nom, membres_ordre, membres_vus) ;
            }
        } else if (genre == "METHODE") {
            std ::string nom ;
            std ::string acces ;
            if (std ::cin >> nom >> acces) {
                if (acces == "PUBLIQUE") {
                    ajoute_unique(nom, promesses_ordre, promesses_vues) ;
                }
            }
        } else if (genre == "CORPS") {
            std ::string nom ;
            long long lignes = 0 ;
            if (std ::cin >> nom >> lignes) {
                corps_evites += lignes ;
            }
        } else if (genre == "APPEL") {
            std ::string chemin ;
            if (std ::cin >> chemin) {
                appelants_uniques.insert(chemin) ;
            }
        }
    }

    std ::cout << "POSSEDE "  << membres_ordre.size() ;
    for (const std ::string& m : membres_ordre) {
        std ::cout <<" " << m ;
    }
    std ::cout << "\n" ;

    std ::cout << "APPELE_PAR "  << formater_appelants_verdict(appelants_uniques) << "\n";
    std ::cout << "APPELANTS "  << appelants_uniques.size() << "\n" ;

    std ::cout << "PROMET "  << promesses_ordre.size() ;
    for (const std ::string& p : promesses_ordre) {
        std ::cout << " " << p ;
    }
    std ::cout << "\n" ;

    std ::cout << "CORPS_EVITES "  << corps_evites << "\n" ;

    const std ::string verdict = (membres_ordre.size() <= 3) ? "SIMPLE" : "RICHE" ;
    std::cout << "VERDICT "  << verdict << "\n" ;

    return 0 ;
}
