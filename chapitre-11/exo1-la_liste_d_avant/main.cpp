#include <iostream>
#include <vector>
#include <string>
#include <set>

int main() {
    // Optimisation des flux d’E/S
    std::ios_base ::sync_with_stdio(false) ;
    std::cin.tie(NULL) ;

    // 1. Lecture de la liste AVANT
    std::string mot ;
    int n = 0 ;
    if ( !(std::cin >> mot >> n)) return 0 ;
    
    std::vector<std ::string> avant(n) ;
    for (int i = 0 ; i < n ; ++i) {
        std ::cin >> avant[i] ;
    }

    // 2. Lecture de la liste CORRIGE
    int c = 0 ;
    std::cin >> mot >> c ;
    std::set<std ::string> corrige ;
    for (int i = 0 ; i < c ; ++i) {
        std::string cle ;
        std::cin >> cle ;
        corrige.insert(cle) ;
    }

    // 3. Lecture de la liste APRES
    int a = 0 ;
    std::cin >> mot >> a ;
    std::set<std ::string> apres ;
    std::set<std ::string> apres_original ;
    for (int i = 0 ; i < a ; ++i) {
        std::string cle ;
        std::cin >> cle ;
        apres.insert(cle) ;
        apres_original.insert(cle) ;
    }

    int v = 0 ; // Vraies (encore vraies)
    int f = 0 ; // Fausses (devenues fausses)
    int o = 0 ; // Oubliées

    // Analyse de chaque clé de AVANT dans l’ordre d’origine
    for (int i = 0 ; i < n ; ++i) {
        const std ::string& cle = avant[i] ;
        std::string categorie ;

        if (corrige.count(cle)) {
            categorie = "DEVENUE_FAUSSE" ;
            f++ ;
        } else if (apres.count(cle)) {
            categorie = "ENCORE_VRAIE" ;
            v++ ;
            // On la retire de ‘apres’ pour pouvoir compter les NOUVELLES par la suite
            apres.erase(cle) ;
        } else {
            categorie = "OUBLIEE" ;
            o++ ;
        }

        std::cout << (i + 1) << " "  << cle << " "  << categorie << "\n" ;
    }

    // Ce qu’il reste dans ‘apres’ sont les clés NOUVELLES (absentes de AVANT)
    int nouvelles = apres.size() ;

    // Calcul de la part oubliée
    int part_oubliee = 0 ;
    if ((v + o) > 0) {
        part_oubliee = (100 * o) / (v + o) ;
    }

    // Affichage des statistiques finales
    std::cout << "VRAIES "  << v << "\n" ;
    std::cout << "FAUSSES "  << f << "\n" ;
    std::cout << "OUBLIEES "  << o << "\n" ;
    std::cout << "NOUVELLES "  << nouvelles << "\n" ;
    std::cout << "PART_OUBLIEE "  << part_oubliee << "\n" ;

    return 0 ;
}
