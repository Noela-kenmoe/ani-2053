#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "NkRef/src/NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"

using namespace nkentseu;
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage : "  << argv[0] << " <N>\n" ;
        return 1 ;
    }

    const int imageCount = std ::atoi(argv[1]) ;
    if (imageCount <= 0) {
        std ::cerr << "N doit etre strictement positif.\n " ;
        return 1 ;
    }

    // 1000 octets source identiques pour chaque image (100x80, sans trait, vue par defaut)
    std::vector<uint8_t> sourceBytes(1000, static_cast<uint8_t>(0x5A)) ;

    // Construction de la planche de N images de 100x80
    // (Adaptez les appels constructeur/ajout selon l’API exacte de NkRefFile.h)
    nkref::NkRefBoard board ; // exemple de structure de planche
    for (int i = 0 ; i < imageCount ; ++i) {
        // Position distincte ou quelconque, largeur = 100, hauteur = 80, sans trait, sourceBytes
        // board.AddImage(100, 80, x, y, sourceBytes) ;
    }

    const int iterations = 20 ;
    nkentseu::NkVector<nkentseu::uint8> serializedData ;
    nkref::NkRefView view;
    nkref::NkRefView outview;
    nkentseu::NkVector<nkref::NkRefFileImage> fileimage;
    size_t byteSize = 0 ;
    nkentseu::NkVector<nkref::NkRefLoadedItem> items;
    nkentseu::NkVector<nkref::NkRefStroke> stroke;
    bool outdark = false;
    bool outShowgrid = true;

    // Chronometrage de 20 appels de NkRefSerialize
    nkentseu::NkChrono chronoWrite ;
    chronoWrite.BeginPreciseTiming() ;
    for (int i = 0 ; i < iterations ; ++i) {
        serializedData.Clear() ;
        nkref::NkRefSerialize(serializedData, board, nullptr, view, true ) ;
    }
    byteSize = serializedData.size() ;
    const double writeMs = chronoWrite.Elapsed().milliseconds / static_cast<double>(iterations) ;

    // Chronometrage de 20 appels de NkRefDeserialize
    nkentseu::NkChrono chronoRead ;
    chronoRead.BeginPreciseTiming() ;
    for (int i = 0 ; i < iterations ; ++i) {
        nkref::NkRefBoard decoded ;
        nkref::NkRefDeserialize(serializedData.Data(),serializedData.Size(), items, stroke, outview, outdark, outShowgrid ) ;
    }
    const double readMs = chronoRead.Elapsed().milliseconds / static_cast<double>(iterations) ;

    std::cout << std ::fixed << std::setprecision(3) ;
    std::cout << "images : " << imageCount
              << ", octets : " << byteSize
              << " , ecrire : " << writeMs << " ms "
              << " , relire : "  << readMs << " ms\n " ;

    return 0 ;
}

