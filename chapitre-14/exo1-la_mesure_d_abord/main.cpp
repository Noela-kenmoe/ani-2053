#include <iostream>
#include <set>
#include <string>

namespace {

std ::string extraire_dossier(const std ::string& chemin) {
    const std ::size_t pos = chemin.rfind("/") ;
    if (pos == std ::string ::npos) {
        return "." ;
    }
    return chemin.substr(0, pos) ;
}

long long arrondi_demi_vers_haut(long long numerateur, long long denominateur) {
    return (numerateur + denominateur / 2) / denominateur ;
}

std ::string calculer_rapport(long long regles, long long glue) {
    if (regles == 0 && glue == 0) {
        return "AUCUN" ;
    }
    if (regles == 0) {
        return "SANS_REGLES" ;
    }
    if (glue == 0) {
        return "SANS_GLUE" ;
    }
    if (glue >= regles) {
        const long long k = arrondi_demi_vers_haut(glue, regles) ;
        return "1:" + std ::to_string(k) ;
    }
    const long long k = arrondi_demi_vers_haut(regles, glue) ;
    return std ::to_string(k) + ":1" ;
}

std ::string determiner_lecture(long long fichiers, std ::size_t dossiers) {
    if (fichiers == 0) {
        return "AUCUNE" ;
    }
    if (dossiers >= 2) {
        return "PAR_DOSSIERS" ;
    }
    return "BOUT_EN_BOUT" ;
}

} // namespace

int main() {
    std ::size_t n = 0 ;
    if ( !(std ::cin >> n)) {
        return 0 ;
    }

    long long fichiers = 0 ;
    long long lignes_regles = 0 ;
    long long lignes_glue = 0 ;
    std ::set<std ::string> dossiers_vus ;

    for (std ::size_t i = 0 ; i < n ; ++i) {
        std ::string chemin ;
        long long lignes = 0 ;
        std ::string genre ;

        if ( !(std ::cin >> chemin >> lignes >> genre)) {
            break ;
        }

        if (genre == "PROJET") {
            continue ;
        }

        ++fichiers ;
        if (genre == "REGLES") {
            lignes_regles += lignes ;
        } else if (genre == "GLUE") {
            lignes_glue += lignes ;
        }

        dossiers_vus.insert(extraire_dossier(chemin)) ;
    }

    const long long total_lignes = lignes_regles + lignes_glue ;
    const std ::string rapport = calculer_rapport(lignes_regles, lignes_glue) ;
    const std ::size_t nb_dossiers = dossiers_vus.size() ;
    const std ::string lecture = determiner_lecture(fichiers, nb_dossiers) ;

    std ::cout << "fichiers "  << fichiers << "\n" ;
    std ::cout << "lignes "  << total_lignes << "\n" ;
    std ::cout << "regles "  << lignes_regles << "\n" ;
    std ::cout << "glue "  << lignes_glue << "\n" ;
    std ::cout << "rapport "  << rapport << "\n" ;
    std ::cout << "dossiers "  << nb_dossiers << "\n" ;
    std ::cout << "LECTURE " << lecture << "\n";
    return 0;
}

