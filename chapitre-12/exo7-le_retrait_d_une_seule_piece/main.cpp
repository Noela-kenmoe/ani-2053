#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct PatchStats {
    std::string name ;
    long long lignes = 0 ;
    long long contacts = 0 ;
    long long touchees = 0 ;

    long long risque() const {
        return contacts + touchees ;
    }

    const char* verdict() const {
        return (touchees == 0) ? "AJOUT" : "MODIFICATION" ;
    }
} ;

std::string TrimRightCr(std::string s) {
    while ( !s.empty() && (s.back() == '\r' || s.back() == '\n')) {
        s.pop_back() ;
    }
    return s ;
}

bool IsBlank(const std::string& s) {
    for (char ch : s) {
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false ;
        }
    }
    return true ;
}

} 

int main() {
    std::vector<PatchStats> patches ;
    bool hasPatch = false ;
    bool isExistingFile = false ;
    bool inContactBlock = false ;

    std::string line ;
    while (std ::getline(std::cin, line)) {
        line = TrimRightCr(line) ;
        if (IsBlank(line)) {
            continue ;
        }

        std::istringstream iss(line) ;
        std::string firsttoken ;
        iss >> firsttoken ;

        if (firsttoken == "PATCH") {
            std::string patchName ;
            iss >> patchName ;
            patches.push_back(PatchStats{patchName, 0, 0, 0}) ;
            hasPatch = true ;
            isExistingFile = false ;
            inContactBlock = false ;
        } else if (firsttoken == "FICHIER") {
            std::string fileName ;
            std::string kind ;
            iss >> fileName >> kind ;
            isExistingFile = (kind == "EXISTANT") ;
            inContactBlock = false ;
        } else if (hasPatch) {
            if (firsttoken == "+" || firsttoken == "-" ) {
                PatchStats& current = patches.back() ;
                ++current.lignes ;
                if (isExistingFile) {
                    if ( !inContactBlock) {
                        ++current.contacts ;
                        inContactBlock = true ;
                    }
                    if (firsttoken == "-" ) {
                        ++current.touchees ;
                    }
                }
            } else if (firsttoken == "=") {
                inContactBlock = false ;
            }
        }
    }

    if (patches.empty()) {
        std ::cout << "AUCUN\n" ;
        return 0 ;
    }

    std::size_t safestIdx = 0 ;
    std::size_t shortestIdx = 0 ;

    for (std ::size_t i = 0 ; i < patches.size() ; ++i) {
        const PatchStats& p = patches[i] ;
        std::cout << p.name
                  << " LIGNES "  << p.lignes
                  << " CONTACTS "  << p.contacts
                  << " TOUCHEES "  << p.touchees
                  << " RISQUE "  << p.risque()
                  << " VERDICT "  << p.verdict()
                  << '\n' ;

        if (p.risque() < patches[safestIdx].risque()) {
            safestIdx = i ;
        }
        if (p.lignes < patches[shortestIdx].lignes) {
            shortestIdx = i ;
        }
    }

    std ::cout << "LE_PLUS_SUR "  << patches[safestIdx].name << '\n' ;
    std ::cout << "LE_PLUS_COURT "  << patches[shortestIdx].name << '\n' ;

    return 0 ;
}



