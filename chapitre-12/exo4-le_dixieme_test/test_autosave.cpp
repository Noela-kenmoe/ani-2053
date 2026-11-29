#include "NkRefAutosave.h"
#include <cstring>
#include <iostream>
#include <string>

namespace {

bool starts_with(const std ::string& full, const std ::string& prefix) {
    return full.size() >= prefix.size() &&
           full.compare(0, prefix.size(), prefix) == 0 ;
}

}  // namespace

int main() {
    using nkref::NkRefAutosave ;
    using nkref::NkString ;
    using nkref::float32 ;

    int passed = 0 ;

    // 1. Sans modification, aucune sauvegarde en une heure (3600s)
    {
        NkRefAutosave autoSave(60.0f) ;
        bool triggered = false ;
        for (int i = 0 ; i < 3600 ; ++i) {
            if (autoSave.Tick(1.0f)) {
                triggered = true ;
            }
        }
        const bool ok = !triggered ;
        std ::cout << "1. sans modification, aucune sauvegarde en une heure " 
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 2. Une modification n’est pas sauvée avant l’intervalle
    {
        NkRefAutosave autoSave(60.0f) ;
        autoSave.Touch() ;
        const bool ok = !autoSave.Tick(59.0f) ;
        std ::cout << "2. Une modification n'est pas sauvee avant l'intervalle "
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 3. Elle est sauvée à l’intervalle
    {
        NkRefAutosave autoSave(60.0f) ;
        autoSave.Touch() ;
        const bool ok = autoSave.Tick(60.0f) ;
        std ::cout << "3. Elle est sauvee a l'intervalle " 
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 4. Après une sauvegarde, plus rien sans modification
    {
        NkRefAutosave autoSave(60.0f) ;
        autoSave.Touch() ;
        (void)autoSave.Tick(60.0f) ;
        autoSave.Saved() ;
        bool triggered = false ;
        for (int i = 0 ; i < 120 ; ++i) {
            if (autoSave.Tick(1.0f)) {
                triggered = true ;
            }
        }
        const bool ok = !triggered ;
        std ::cout << "4. apres une sauvegarde, plus rien sans modification " 
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 5. Après une longue attente, une modification est sauvée tout de suite
    {
        NkRefAutosave autoSave(60.0f) ;
        (void)autoSave.Tick(300.0f) ;
        autoSave.Touch() ;
        const bool ok = autoSave.Tick(0.0f) ;
        std ::cout << "5. apres une longue attente, une modification est sauvee tout de suite " 
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 6. Saved() annule une sauvegarde en attente
    {
        NkRefAutosave autoSave(60.0f) ;
        autoSave.Touch() ;
        (void)autoSave.Tick(60.0f) ;
        autoSave.Saved() ;
        const bool ok = !autoSave.Tick(0.0f) ;
        std ::cout << "6. Saved() annule une sauvegarde en attente "
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 7. Le secours n’est pas le document
    {
        const std ::string doc = "D:/planches/personnages.nkref" ;
        const std ::string backup = NkRefAutosave::BackupPath(NkString(doc)).Str() ;
        const bool ok = (backup != doc) ;
        std ::cout << "7. le secours n’est pas le document "
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 8. Il commence par le chemin du document
    {
        const std ::string doc = "D:/planches/personnages.nkref" ;
        const std ::string backup = NkRefAutosave::BackupPath(NkString(doc)).Str() ;
        const bool ok = starts_with(backup, doc) ;
        std ::cout << "8. il commence par le chemin du document "
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 9. Une planche sans nom a quand même un secours
    {
        const std ::string backup = NkRefAutosave::BackupPath(NkString("")).Str() ;
        const bool ok = !backup.empty() ;
        std ::cout << "9. une planche sans nom a quand meme un secours " 
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    // 10. Un dt négatif ne fait pas reculer le temps écoulé ni ne déclenche à tort
    {
        NkRefAutosave autoSave(60.0f) ;
        autoSave.Touch() ;
        (void)autoSave.Tick(50.0f) ;
        (void)autoSave.Tick(-20.0f) ;
        const bool still_not_ready = !autoSave.Tick(0.0f) ;
        const bool ready_at_60 = autoSave.Tick(10.0f) ;
        const bool ok = still_not_ready && ready_at_60 ;
        std ::cout << "10. un dt negatif ne fait pas reculer le temps ecoule " 
                  << (ok ? "OK" : "ECHEC") << "\n" ;
        if (ok) ++passed ;
    }

    if (passed == 10) {
        std ::cout << "TOUS LES TESTS PASSENT\n" ;
        return 0 ;
    }
    return 1 ;
}




