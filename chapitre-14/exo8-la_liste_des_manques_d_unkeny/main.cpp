#include <iostream>
#include <string>
#include <vector>

namespace {

std ::string classer_verdict(const std ::string& valeur, const std ::string& cout) {
    if (valeur == "FORTE" && cout == "FAIBLE") {
        return "MAINTENANT" ;
    }
    if (valeur == "FORTE" && cout == "ELEVE") {
        return "DECOUPER" ;
    }
    if (valeur == "FAIBLE" && cout == "FAIBLE") {
        return "EN_PASSANT" ;
    }
    return "JAMAIS" ;
}

std ::string determiner_liste(std ::size_t nb_manques, std ::size_t nb_jamais) {
    if (nb_manques == 0) {
        return "VIDE" ;
    }
    if (nb_manques >= 3 && nb_jamais == 0) {
        return "SANS_REFUS" ;
    }
    return "DECIDEE" ;
}

} // namespace

int main() {
    std ::size_t n = 0 ;
    if ( !(std ::cin >> n)) {
        return 0 ;
    }

    std ::vector<std ::string> maintenant ;
    std ::vector<std ::string> decouper ;
    std ::vector<std ::string> en_passant ;
    std ::vector<std ::string> jamais ;

    long long offerts = 0 ;
    long long dettes = 0 ;
    long long ecartes = 0 ;

    for (std ::size_t i = 0 ; i < n ; ++i) {
        std ::string type_entree ;
        if ( !(std ::cin >> type_entree)) {
            break ;
        }

        if (type_entree == "QUESTION") {
            std ::string nom ;
            std ::string reponse ;
            std ::string valeur ;
            std ::string cout ;
            if ( !(std ::cin >> nom >> reponse >> valeur >> cout)) {
                break ;
            }

            if (reponse == "OUI") {
                ++offerts ;
            } else if (reponse == "NON") {
                const std ::string verdict = classer_verdict(valeur, cout) ;
                if (verdict == "MAINTENANT") {
                    maintenant.push_back(nom) ;
                } else if (verdict == "DECOUPER") {
                    decouper.push_back(nom) ;
                } else if (verdict == "EN_PASSANT") {
                    en_passant.push_back(nom) ;
                } else {
                    jamais.push_back(nom) ;
                }
            }
        } else {
            // Forme GENRE nom (DETTE, REECRITURE, ENVIE, CHOIX)
            std ::string nom ;
            if ( !(std ::cin >> nom)) {
                break ;
            }

            if (type_entree == "DETTE") {
                ++dettes ;
            } else if (type_entree == "REECRITURE" || type_entree == "ENVIE" || type_entree == "CHOIX") {
                ++ecartes ;
            }
        }
    }

    for (const std ::string& nom : maintenant) {
        std ::cout << nom << " MAINTENANT\n" ;
    }
    for (const std ::string& nom : decouper) {
        std ::cout << nom << " DECOUPER\n" ;
    }
    for (const std ::string& nom : en_passant) {
        std ::cout << nom << " EN_PASSANT\n" ;
    }
    for (const std ::string& nom : jamais) {
        std ::cout << nom << " JAMAIS\n" ;
    }

    const std ::size_t nb_manques =
        maintenant.size() + decouper.size() + en_passant.size() + jamais.size() ;
    const std ::string etat_liste = determiner_liste(nb_manques, jamais.size()) ;

    std ::cout << "OFFERTS "  << offerts << "\n" ;
    std ::cout << "MANQUES "  << nb_manques << "\n" ;
    std ::cout << "DETTES " << dettes << "\n" ;
    std ::cout << "ECARTES "  << ecartes << "\n" ;
    std ::cout << "LISTE " << etat_liste << "\n" ;

    return 0 ;
}
