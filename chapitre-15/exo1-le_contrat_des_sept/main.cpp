#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

std ::string MakeKey(const std ::string& format, const std ::string& property) {
    std ::string key ;
    key.reserve(format.size() + 1 + property.size()) ;
    key.append(format) ;
    key.push_back('\x1f') ;
    key.append(property) ;
    return key ;
}

} // namespace

int main() {
    std ::ios ::sync_with_stdio(false) ;
    std ::cin.tie(nullptr) ;

    std ::size_t n = 0 ;
    if ( !(std ::cin >> n)) {
        return 0 ;
    }

    std ::unordered_map<std ::string, std ::string> contract ;
    contract.reserve(n * 2) ;

    for (std ::size_t i = 0 ; i < n ; ++i) {
        std ::string format ;
        std ::string property ;
        std ::string state ;
        if ( !(std ::cin >> format >> property >> state)) {
            break ;
        }
        contract[MakeKey(format, property)] = state ;
    }

    std ::size_t m = 0 ;
    if ( !(std ::cin >> m)) {
        m = 0 ;
    }

    std ::size_t ported = 0 ;
    std ::size_t definitive = 0 ;
    std ::size_t revisable = 0 ;
    std ::size_t silent = 0 ;

    std ::vector<std ::string> toDocument ;
    std ::unordered_set<std ::string> seenSilentFormats ;

    for (std ::size_t i = 0 ; i < m ; ++i) {
        std ::string format ;
        std ::string property ;
        if ( !(std ::cin >> format >> property)) {
            break ;
        }

        std ::string verdict = "MUET" ;
        const auto it = contract.find(MakeKey(format, property)) ;
        if (it != contract.end()) {
            const std ::string& state = it->second ;
            if (state == "LU") {
                verdict = "PORTE";
                ++ported ;
            } else if (state == "FORMAT_NON") {
                verdict = "PERDU_DEFINITIF" ;
                ++definitive ;
            } else if (state == "CHARGEUR_NON") {
                verdict = "PERDU_REVISABLE" ;
                ++revisable ;
            } else {
                ++silent ;
                if (seenSilentFormats.insert(format).second) {
                    toDocument.push_back(format) ;
                }
            }
        } else {
            ++silent ;
            if (seenSilentFormats.insert(format).second) {
                toDocument.push_back(format) ;
            }
        }

        std ::cout << format << " " << property << " " << verdict << "\n" ;
    }

    std ::cout << "PORTEES "  << ported << "\n" ;
    std ::cout << "DEFINITIVES "  << definitive << "\n" ;
    std ::cout << "REVISABLES "  << revisable << "\n" ;
    std ::cout << "MUETTES "  << silent << "\n" ;

    std ::cout << "A_DOCUMENTER" ;
    if (toDocument.empty()) {
        std ::cout << " AUCUN\n" ;
    } else {
        for (const std ::string& format : toDocument) {
            std ::cout << " " << format ;
        }
        std ::cout << "\n" ;
    }

    return 0 ;
}
