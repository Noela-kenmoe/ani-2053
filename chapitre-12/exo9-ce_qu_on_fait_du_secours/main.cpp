#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

std ::string FormatMinutesSeconds(long long totalSeconds) {
    const long long minutes = totalSeconds / 60 ;
    const long long seconds = totalSeconds % 60 ;

    std ::ostringstream oss ;
    oss << minutes << ':' << std ::setw(2) << std ::setfill('0') << seconds ;
    return oss.str() ;
}

} // namespace

int main() {
    long long proposes = 0 ;
    long long effaces = 0 ;
    long long lectureSeule = 0 ;

    std ::string nom ;
    std ::string docLabel ;
    std ::string dToken ;
    std ::string secoursLabel ;
    std ::string bToken ;
    std ::string verrouLabel ;
    std ::string vToken ;

    while (std ::cin >> nom >> docLabel >> dToken >> secoursLabel >> bToken >> verrouLabel >> vToken) {
        const bool hasDoc = (dToken != "-" ) ;
        const bool hasBackup = (bToken != "-") ;

        std ::string action ;

        if (vToken == "PRIS") {
            action = "LECTURE_SEULE" ;
            ++lectureSeule ;
        } else if ( !hasBackup) {
            action = hasDoc ? "OUVRIR_DOCUMENT" : "PLANCHE_VIDE" ;
        } else if ( !hasDoc) {
            action = "PROPOSER SANS_NOM" ;
            ++proposes ;
        } else {
            const long long d = std ::stoll(dToken) ;
            const long long b = std ::stoll(bToken) ;

            if (b <= d) {
                action = "EFFACER_SECOURS" ;
                ++effaces ;
            } else {
                const long long advance = b - d ;
                action = "PROPOSER "  + FormatMinutesSeconds(advance) ;
                ++proposes ;
            }
        }

        std ::cout << nom << ' ' << action << '\n' ;
    }

    std ::cout << "PROPOSES "  << proposes << '\n' ;
    std ::cout << "EFFACES "  << effaces << '\n' ;
    std ::cout << "LECTURE_SEULE "  << lectureSeule << '\n' ;

    return 0 ;
}
