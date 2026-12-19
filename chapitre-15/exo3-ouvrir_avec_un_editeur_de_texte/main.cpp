#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool CornerUsesUv(const std ::string& corner) {
    const std ::size_t firstSlash = corner.find("/") ;
    if (firstSlash == std ::string ::npos) {
        return false ;
    }
    const std ::size_t secondSlash = corner.find("/", firstSlash + 1) ;
    if (secondSlash == std ::string ::npos) {
        // Forme a/b : b non vide si après le premier ‘/’
        return firstSlash + 1 < corner.size() ;
    }
    // Forme a/b/c ou a//c : b non vide si au moins un caractère entre les deux ‘/’
    return secondSlash > firstSlash + 1 ;
}

} // namespace

int main() {
    std ::ios ::sync_with_stdio(false) ;
    std ::cin.tie(nullptr) ;

    std ::size_t vertices = 0 ;
    std ::size_t uvs = 0 ;
    std ::size_t normals = 0 ;
    std ::size_t faces = 0 ;
    std ::size_t triangles = 0 ;
    bool uvUsed = false ;
    std ::vector<std ::string> objects ;

    std ::string line ;
    while (std ::getline(std ::cin, line)) {
        if (line.empty()) {
            continue ;
        }

        std ::istringstream iss(line) ;
        std ::string tag ;
        if ( !(iss >> tag)) {
            continue ;
        }

        if (tag == "v") {
            ++vertices ;
        } else if (tag == "vt") {
            ++uvs ;
        } else if (tag == "vn") {
            ++normals ;
        } else if (tag == "o") {
            std ::string name ;
            if (iss >> name) {
                objects.push_back(name) ;
            }
        } else if (tag == "f") {
            std ::vector<std ::string> corners ;
            std ::string corner ;
            while (iss >> corner) {
                if (CornerUsesUv(corner)) {
                    uvUsed = true ;
                }
                corners.push_back(corner) ;
            }

            if (corners.size() >= 3) {
                ++faces ;
                triangles += corners.size() - 2 ;
            }
        }
    }

    std ::cout << "SOMMETS "  << vertices << "\n" ;
    std ::cout << "UV "  << uvs << "\n" ;
    std ::cout << "NORMALES "  << normals << "\n" ;
    std ::cout << "FACES "  << faces << "\n" ;
    std ::cout << "TRIANGLES "  << triangles << "\n" ;
    std ::cout << "UV_UTILISEES "  << (uvUsed ? "OUI" : "NON") << "\n" ;

    std ::cout << "OBJETS "  << objects.size() ;
    for (const std ::string& name : objects) {
        std ::cout << " " << name ;
    }
    std ::cout << "\n" ;

    return 0 ;
}
