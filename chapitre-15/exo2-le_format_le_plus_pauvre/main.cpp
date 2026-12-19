#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool IsKeptInStl(const std ::string& prop) {
    return prop == "POSITION" || prop == "NORMALE" ;
}

} // namespace

int main() {
    std ::ios ::sync_with_stdio(false) ;
    std ::cin.tie(nullptr) ;

    std ::uint64_t binaries = 0 ;
    std ::uint64_t texts = 0 ;
    std ::uint64_t vertices = 0 ;

    std ::string line ;
    while (std ::getline(std ::cin, line)) {
        if (line.empty()) {
            continue ;
        }

        std ::istringstream iss(line) ;
        std ::string kind ;
        if ( !(iss >> kind)) {
            continue ;
        }

        if (kind == "FICHIER") {
            std ::string name ;
            std ::uint64_t size = 0 ;
            std ::uint64_t n = 0 ;
            if ( !(iss >> name >> size >> n)) {
                continue ;
            }

            const std ::uint64_t expectedSize = 84ULL + 50ULL * n ;
            if (size >= 84ULL && size == expectedSize) {
                const std ::uint64_t triVertices = 3ULL * n ;
                std ::cout << name << " BINAIRE " << n
                          << " TRIANGLES "  << triVertices << " SOMMETS\n" ;
                ++binaries ;
                vertices += triVertices ;
            } else {
                std ::cout << name << " TEXTE\n" ;
                ++texts ;
            }
        } else if (kind == "EXPORT") {
            std ::string name ;
            std ::uint64_t t = 0 ;
            if ( !(iss >> name >> t)) {
                continue ;
            }

            const std ::uint64_t exportSize = 84ULL + 50ULL * t ;
            std ::cout << name << " TAILLE "  << exportSize << "\n" ;
        } else if (kind == "SOURCE") {
            std::vector<std ::string> kept ;
            std::vector<std ::string> lost ;
            std::string prop ;
            while (iss >> prop) {
                if (IsKeptInStl(prop)) {
                    kept.push_back(prop) ;
                } else {
                    lost.push_back(prop) ;
                }
            }

            std ::cout << "GARDE" ;
            if (kept.empty()) {
                std ::cout << " AUCUNE\n" ;
            } else {
                for (const std ::string& p : kept) {
                    std::cout << " " << p ;
                }
                std::cout << "\n" ;
            }

            std::cout << "PERDU" ;
            if (lost.empty()) {
                std::cout << " AUCUNE\n" ;
            } else {
                for (const std ::string& p : lost) {
                    std::cout << " " << p ;
                }
                std::cout << "\n" ;
            }
        }
    }

    std::cout << "BINAIRES "  << binaries << "\n" ;
    std::cout << "TEXTES "  << texts << "\n" ;
    std::cout << "SOMMETS "  << vertices << "\n" ;

    return 0 ;
}
