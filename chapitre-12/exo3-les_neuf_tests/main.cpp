#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct faults {
    bool sans_salete = false ;
    bool depuis_modif = false ;
    bool saved_garde_temps = false ;
    bool saved_garde_salete = false ;
    bool strict = false ;
    bool zero_ignore = false ;
    bool negatif_compte = false ;
    bool secours_fixe = false ;
    bool secours_est_doc = false ;
    bool sans_nom_vide = false ;

    bool any() const {
        return sans_salete || depuis_modif || saved_garde_temps ||
               saved_garde_salete || strict || zero_ignore ||
               negatif_compte || secours_fixe || secours_est_doc ||
               sans_nom_vide ;
    }

    void apply(const std ::string& token) {
        if (token == "SANS_SALETE") {
            sans_salete = true ;
        } else if (token == "DEPUIS_MODIF") {
            depuis_modif = true ;
        } else if (token == "SAVED_GARDE_TEMPS") {
            saved_garde_temps = true ;
        } else if (token == "SAVED_GARDE_SALETE") {
            saved_garde_salete = true ;
        } else if (token == "STRICT") {
            strict = true ;
        } else if (token == "ZERO_IGNORE") {
            zero_ignore = true ;
        } else if (token == "NEGATIF_COMPTE") {
            negatif_compte = true ;
        } else if (token == "SECOURS_FIXE") {
            secours_fixe = true ;
        } else if (token == "SECOURS_EST_DOC") {
            secours_est_doc = true ;
        } else if (token == "SANS_NOM_VIDE") {
            sans_nom_vide = true ;
        }
    }
} ;

class autosavecomponent {
public :
    autosavecomponent(long long interval, const faults& faults)
        : interval_(interval), faults_(faults) {}

    void touch() {
        changed_ = true ;
        if (faults_.depuis_modif) {
            elapsed_ = 0 ;
        }
    }

    bool tick(long long d) {
        if (faults_.zero_ignore && d <= 0) {
            return false ;
        }

        if (d > 0) {
            elapsed_ += d ;
        } else if (faults_.negatif_compte && d < 0) {
            elapsed_ += d ;
        }

        const bool ok_changed = faults_.sans_salete ? true : changed_ ;
        const bool ok_elapsed = faults_.strict ? (elapsed_ > interval_)
                                               : (elapsed_ >= interval_) ;
        return ok_changed && ok_elapsed ;
    }

    void saved() {
        if ( !faults_.saved_garde_salete) {
            changed_ = false ;
        }
        if ( !faults_.saved_garde_temps) {
            elapsed_ = 0 ;
        }
    }

    std ::string secours(const std ::string& doc) const {
        if (faults_.secours_fixe) {
            return "secours.nkref.auto" ;
        }
        if (faults_.secours_est_doc) {
            return doc ;
        }
        if (faults_.sans_nom_vide && doc.empty()) {
            return " " ;
        }
        if (doc.empty()) {
            return "planche-sans-nom.nkref.auto" ;
        }
        return doc + ".auto";
    }

private :
    long long interval_ ;
    faults faults_ ;
    long long elapsed_ = 0 ;
    bool changed_ = false ;
} ;

bool run_n_ticks_never_true(autosavecomponent& comp, int count) {
    for (int i = 0 ; i < count ; ++i) {
        if (comp.tick(1)) {
            return false ;
        }
    }
    return true ;
}

std ::vector<int> run_nine_tests(const faults& faults) {
    std ::vector<int> failed ;

    {
        autosavecomponent comp(60, faults) ;
        if ( !run_n_ticks_never_true(comp, 3600)) {
            failed.push_back(1) ;
        }
    }
    {
        autosavecomponent comp(60, faults) ;
        comp.touch() ;
        if ( !run_n_ticks_never_true(comp, 59)) {
            failed.push_back(2) ;
        }
        if ( !comp.tick(1)) {
            failed.push_back(3) ;
        }
    }
    {
        autosavecomponent comp(60, faults) ;
        comp.touch() ;
        for (int i = 0 ; i < 60 ; ++i) {
            (void)comp.tick(1) ;
        }
        comp.saved() ;
        if ( !run_n_ticks_never_true(comp, 120)) {
            failed.push_back(4) ;
        }
        comp.touch() ;
        if ( !comp.tick(0)) {
            failed.push_back(5) ;
        }
    }
    {
        autosavecomponent comp(10, faults) ;
        comp.touch() ;
        comp.saved() ;
        if ( !run_n_ticks_never_true(comp, 100)) {
            failed.push_back(6) ;
        }
    }
    {
        autosavecomponent comp(60, faults) ;
        const std ::string path = "D:/planches/personnages.nkref" ;
        const std ::string sec_path = comp.secours(path) ;
        if (sec_path == path) {
            failed.push_back(7) ;
        }
        const bool starts_with =
            (sec_path.size() >= path.size()) &&
            (sec_path.compare(0, path.size(), path) == 0) ;
        if ( !starts_with) {
            failed.push_back(8) ;
        }
        if (comp.secours("").empty()) {
            failed.push_back(9) ;
        }
    }

    return failed ;
}

}  

int main() {
    std ::string line ;
    int detected = 0 ;
    int undetected = 0 ;
    std ::vector<std ::string> blind_spots ;

    while (std ::getline(std ::cin, line)) {
        std ::istringstream iss(line) ;
        std ::string name ;
        if ( !(iss >> name)) {
            continue ;
        }

        faults faults ;
        std ::string token ;
        while (iss >> token) {
            if (token != "AUCUN") {
                faults.apply(token) ;
            }
        }

        const std ::vector<int> failed = run_nine_tests(faults) ;

        if (failed.empty()) {
            std ::cout << name << " PASSE\n " ;
        } else {
            std ::cout << name << " ECHOUE" ;
            for (int test_num : failed) {
                std ::cout << " "  << test_num ;
            }
            std ::cout << "\n" ;
        }

        if (faults.any()) {
            if (failed.empty()) {
                ++undetected ;
                blind_spots.push_back(name) ;
            } else {
                ++detected ;
            }
        }
    }

    std ::cout << "DETECTES " << detected << "\n" ;
    std ::cout << "NON_DETECTTES "  << undetected << " \n" ;
    std ::cout << "ANGLE_MORT" ;
    if (blind_spots.empty()) {
        std ::cout << " AUCUN\n " ;
    } else {
        for (const std ::string& variant_name : blind_spots) {
            std ::cout << " "  << variant_name ;
        }
        std ::cout << "\n" ;
    }

    return 0 ;
}







