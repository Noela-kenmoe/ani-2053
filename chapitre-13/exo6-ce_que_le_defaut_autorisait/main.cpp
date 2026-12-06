#include <iostream>
#include <string>

namespace {

long long project_x(long long x, long long cx, long long z, long long w) {
    return (x - cx) * z + (w / 2) ;
}

long long project_y(long long y, long long cy, long long z, long long h) {
    return (y - cy) * z + (h / 2) ;
}

} 
int main() {
    std ::string kw_fenetre ;
    long long w = 0, h = 0 ;
    if ( !(std ::cin >> kw_fenetre >> w >> h)) {
        return 0 ;
    }

    std ::string kw_vue, kw_zoom ;
    long long cx = 0, cy = 0, z = 1 ;
    if ( !(std ::cin >> kw_vue >> cx >> cy >> kw_zoom >> z)) {
        return 0 ;
    }

    int n = 0 ;
    if ( !(std ::cin >> n)) {
        n = 0 ;
    }

    long long repares = 0 ;
    long long casses = 0 ;
    long long intacts = 0 ;

    for (int i = 0 ; i < n ; ++i) {
        std ::string nom, genre ;
        long long x = 0, y = 0 ;
        if ( !(std ::cin >> nom >> genre >> x >> y)) {
            break ;
        }

        const long long px = project_x(x, cx, z, w) ;
        const long long py = project_y(y, cy, z, h) ;

        // Pixel voulu
        long long want_x = 0 ;
        long long want_y = 0 ;
        if (genre == "ECRAN") {
            want_x = x ;
            want_y = y ;
        } else {
            want_x = px ;
            want_y = py ;
        }
        long long given_x = x ;
        long long given_y = y ;
        if (genre == "MAIN") {
            given_x = px ;
            given_y = py ;
        }
        const long long ax = given_x ;
        const long long ay = given_y ;
        const long long bx = project_x(given_x, cx, z, w) ;
        const long long by = project_y(given_y, cy, z, h) ;

        const bool ok_before = (ax == want_x) && (ay == want_y) ;
        const bool ok_after = (bx == want_x) && (by == want_y) ;

        std ::string statut ;
        if (ok_before && ok_after) {
            statut = "INTACT" ;
            ++intacts ;
        } else if ( !ok_before && ok_after) {
            statut = "REPARE" ;
            ++repares ;
        } else if (ok_before && !ok_after) {
            statut = "CASSE" ;
            ++casses ;
        } else {
            statut = "CASSE" ;
            ++casses ;
        }

        std ::cout << nom << " AVANT "  << ax << " "  << ay
                  << " APRES "  << bx << " "  << by
                  << " "  << statut << "\n" ;
    }

    std ::cout << "REPARES "  << repares << "\n" ;
    std ::cout << "CASSES "  << casses << "\n" ;
    std ::cout << "INTACTS "  << intacts << "\n" ;

    return 0 ;
}
