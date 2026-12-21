#include "NkRefHistorique.h"

#include <iostream>

namespace {

nkref::NkVec2f V2(float x, float y) {
    nkref::NkVec2f v;
    v.x = x;
    v.y = y;
    return v;
}

nkref::uint32 AjouterCarte(nkref::NkRefBoard& board, float x, float y) {
    return board.AddItem(V2(x, y), 64u, 64u, "carte.png");
}

void SelectionnerIndex(nkref::NkRefBoard& board, nkref::usize index) {
    for (nkref::usize i = 0; i < board.items.Size(); ++i) {
        board.items[i].selected = (i == index);
    }
    board.active = (index < board.items.Size()) ? static_cast<nkref::int32>(index) : -1;
}

void AfficherResultat(int numero, const char* libelle, bool ok, bool& toutOk) {
    if (!ok) {
        toutOk = false;
    }
    std::cout << numero << ". " << libelle << " : " << (ok ? "OK" : "ECHEC") << "\n";
}

} // namespace

int main() {
    using nkref::NkRefBoard;
    using nkref::NkRefHistorique;
    using nkref::NkVector;
    using nkref::int32;
    using nkref::uint32;

    bool toutOk = true;
 std::cout<< "[DBG] debut" ;
    // 1. Rien à annuler au départ
    {
        NkRefBoard board;
        NkRefHistorique hist;
        const bool ok = (!hist.PeutAnnuler()) && (!hist.PeutRefaire()) && (!hist.Annuler(board));
        AfficherResultat(1, "rien a annuler au depart", ok, toutOk);
    }

    // 2. Une suppression
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 10.0f, 20.0f);
        SelectionnerIndex(board, 0);
        const auto avantCount = board.items.Size();
        hist.Avant(board, "supprimer");
        NkVector<int32> removed;
        board.RemoveSelected(removed);
        const bool ok = (board.items.Size() + 1 == avantCount) && hist.PeutAnnuler();
        AfficherResultat(2, "une suppression", ok, toutOk);
    }

    // 3. Son annulation
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 10.0f, 20.0f);
        SelectionnerIndex(board, 0);
        const auto itemsAvant = board.items;
        const auto strokesAvant = board.strokes;
        const int32 activeAvant = board.active;
        hist.Avant(board, "supprimer");
        NkVector<int32> removed;
        board.RemoveSelected(removed);
        const bool annule = hist.Annuler(board);
        const bool ok = annule &&
                        (board.items.Size() == itemsAvant.Size()) &&
                        (board.strokes.Size() == strokesAvant.Size()) &&
                        (board.active == activeAvant);
        AfficherResultat(3, "annulation de la suppression", ok, toutOk);
    }

    // 4. Refaire
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 10.0f, 20.0f);
        SelectionnerIndex(board, 0);
        hist.Avant(board, "supprimer");
        NkVector<int32> removed;
        board.RemoveSelected(removed);
        const auto apresSupp = board.items.Size();
        hist.Annuler(board);
        const bool refait = hist.Refaire(board);
        const bool ok = refait && (board.items.Size() == apresSupp);
        AfficherResultat(4, "refaire la suppression", ok, toutOk);
    }

    // 5. Un futur après annulation
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 1.0f, 2.0f);
        hist.Avant(board, "ajouter");
        AjouterCarte(board, 3.0f, 4.0f);
        hist.Annuler(board);
        const bool ok = hist.PeutRefaire();
        AfficherResultat(5, "futur present apres annulation", ok, toutOk);
    }

    // 6. Action nouvelle qui efface le futur
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 1.0f, 2.0f);
        hist.Avant(board, "ajouter");
        AjouterCarte(board, 3.0f, 4.0f);
        hist.Annuler(board);
        hist.Avant(board, "nouvelle_action");
        AjouterCarte(board, 9.0f, 9.0f);
        const bool ok = (!hist.PeutRefaire()) && (!hist.Refaire(board));
        AfficherResultat(6, "action nouvelle efface le futur", ok, toutOk);
    }

    // 7. Un glisser de cent pas en une annulation
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 0.0f, 0.0f);
        SelectionnerIndex(board, 0);
        for (int i = 0; i < 100; ++i) {
            hist.Avant(board, "glisser");
            board.MoveSelected(V2(1.0f, 0.0f));
        }
        hist.FinDuGeste();
        const auto pileAvant = hist.TailleUndo();
        hist.Annuler(board);
        const bool ok = (pileAvant == 1) && (!hist.PeutAnnuler());
        AfficherResultat(7, "glisser de cent pas en une annulation", ok, toutOk);
    }

    // 8. Position de départ rendue après le glisser
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 5.0f, 7.0f);
        SelectionnerIndex(board, 0);
        const auto depart = board.items;
        for (int i = 0; i < 100; ++i) {
            hist.Avant(board, "glisser");
            board.MoveSelected(V2(1.5f, -0.5f));
        }
        hist.FinDuGeste();
        hist.Annuler(board);
        const bool ok = (board.items.Size() == depart.Size()) &&
                        (board.items[0].pos.x == depart[0].pos.x) &&
                        (board.items[0].pos.y == depart[0].pos.y);
        AfficherResultat(8, "position de depart rendue", ok, toutOk);
    }

    // 9. Deux gestes en deux annulations
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 0.0f, 0.0f);
        SelectionnerIndex(board, 0);
        const auto etat0 = board.items;

        hist.Avant(board, "geste1");
        board.MoveSelected(V2(10.0f, 0.0f));
        hist.FinDuGeste();
        const auto etat1 = board.items;

        hist.Avant(board, "geste2");
        board.MoveSelected(V2(0.0f, 20.0f));
        hist.FinDuGeste();

        const bool a1 = hist.Annuler(board) &&
                        (board.items[0].pos.x == etat1[0].pos.x) &&
                        (board.items[0].pos.y == etat1[0].pos.y);
        const bool a2 = hist.Annuler(board) &&
                        (board.items[0].pos.x == etat0[0].pos.x) &&
                        (board.items[0].pos.y == etat0[0].pos.y);
        AfficherResultat(9, "deux gestes en deux annulations", a1 && a2, toutOk);
    }

    // 10. Pile bornée (profondeur 3 -> oublie le plus vieux)
    {
        NkRefBoard board;
        NkRefHistorique hist(3);
        for (int i = 0; i < 6; ++i) {
            hist.Avant(board, nullptr);
            AjouterCarte(board, static_cast<float>(i), 0.0f);
        }
        int annulations = 0;
        while (hist.Annuler(board)) {
            ++annulations;
        }
        const bool ok = (annulations == 3);
        AfficherResultat(10, "pile bornee oublie le plus vieux", ok, toutOk);
    }

    // 11. Annuler puis refaire redonne exactement l'état
    {
        NkRefBoard board;
        NkRefHistorique hist;
        AjouterCarte(board, 2.0f, 4.0f);
        SelectionnerIndex(board, 0);
        hist.Avant(board, "deplacer");
        board.MoveSelected(V2(8.0f, 12.0f));
        const auto avantUndo = board.items;
        const auto strokesAvantUndo = board.strokes;
        const int32 activeAvantUndo = board.active;

        hist.Annuler(board);
        hist.Refaire(board);

        const bool ok = (board.items.Size() == avantUndo.Size()) &&
                        (board.strokes.Size() == strokesAvantUndo.Size()) &&
                        (board.items[0].pos.x == avantUndo[0].pos.x) &&
                        (board.items[0].pos.y == avantUndo[0].pos.y) &&
                        (board.active == activeAvantUndo);
        AfficherResultat(11, "annuler puis refaire exact", ok, toutOk);
    }

    if (toutOk) {
        std::cout << "TOUS LES TESTS PASSENT\n";
        return 0;
    }
    return 1;
}

