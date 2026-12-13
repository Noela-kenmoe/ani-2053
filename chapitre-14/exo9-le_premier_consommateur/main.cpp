#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main() {
    std ::set<std ::string> offres ;
    std ::vector<std ::string> calculs_ordre ;
    std ::map<std ::string, long long> comptes_calculs ;
    long long nb_appels = 0 ;

    std ::string premier_jeton ;
    while (std ::cin >> premier_jeton) {
    if (premier_jeton == "OFFRE") {
            std ::string nom ;
            if (std ::cin >> nom) {
                offres.insert(nom) ;
            }
        } else {
            // Forme : lieu CALCULE nom | lieu APPELLE nom
            std ::string verbe ;
            std ::string nom ;
            if ( !(std ::cin >> verbe >> nom)) {
                break ;
            }
            if (verbe == "CALCULE") {
                if (comptes_calculs.find(nom) == comptes_calculs.end()) {
                    calculs_ordre.push_back(nom) ;
                }
                ++comptes_calculs[nom] ;
            } else if (verbe == "APPELLE") {
                ++nb_appels ;
            }
        }
    }

    long long nb_manques = 0 ;
    long long nb_doublons = 0 ;
    std ::string premier_manque = "AUCUNS" ;
    long long max_calculs_manque = 0 ;

    for (const std ::string& nom : calculs_ordre) {
        const long long k = comptes_calculs[nom] ;
        if (offres.count(nom) > 0) {
            ++nb_doublons ;
            std ::cout << nom << " DOUBLON "  << k << "\n" ;
        } else {
            ++nb_manques ;
            std ::cout << nom << " MANQUE "  << k << "\n" ;
            if (k > max_calculs_manque) {
                max_calculs_manque = k ;
                premier_manque = nom ;
            }
        }
    }

    std ::cout << "APPELS "  << nb_appels << "\n" ;
    std ::cout << "MANQUES "  << nb_manques << "\n" ;
    std ::cout << "DOUBLONS "  << nb_doublons << "\n" ;
    std ::cout << "PREMIER_MANQUE "  << premier_manque << "\n" ;

    return 0 ;
}
