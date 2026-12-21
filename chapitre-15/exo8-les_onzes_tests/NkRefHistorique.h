#pragma once
#include "NkRef/src/NkRef/NkRefBoard.h"

#include <cstddef>
#include <string>
#include <vector>

namespace nkref {

class NkRefHistorique {
public:

    struct Instantane {
        std::string geste;
        decltype(NkRefBoard{}.items) items{};
        decltype(NkRefBoard{}.strokes) strokes{};
        int32 active = -1;
    };

    explicit NkRefHistorique(std::size_t profondeurMax = 50)
        : m_profondeurMax(profondeurMax == 0 ? 1 : profondeurMax),
          m_undo(CAPACITE_MAX),
          m_redo(CAPACITE_MAX) {}

    // Enregistrer l'etat avant une action
    void Avant(const NkRefBoard& planche, const char* geste) {

        const char* nomGeste = (geste != nullptr) ? geste : "";
        const bool gesteNonNul = (nomGeste[0] != '\0');

        if (m_gesteActif && gesteNonNul &&
            m_gesteCourant == nomGeste) {
            return;
        }

        Instantane snap;

        snap.geste = nomGeste;
        snap.items = planche.items;
        snap.strokes = planche.strokes;
        snap.active = planche.active;

        EmpilerUndo(snap);
        m_redoCount = 0;
        m_redoHead = 0;

        if (gesteNonNul) {
            m_gesteActif = true;
            m_gesteCourant = nomGeste;
        } else {
            m_gesteActif = false;
            m_gesteCourant.clear();
        }
    }

    // Terminer un geste
    void FinDuGeste() {
        m_gesteActif = false;
        m_gesteCourant.clear();
    }

    bool PeutAnnuler() const {
        return m_undoCount > 0;
    }

    bool PeutRefaire() const {
        return m_redoCount > 0;
    }

    // Annuler la derniere action
    bool Annuler(NkRefBoard& planche) {

        if (m_undoCount == 0) {
            return false;
        }

        FinDuGeste();

        Instantane courant;

        courant.items = planche.items;
        courant.strokes = planche.strokes;
        courant.active = planche.active;

        EmpilerRedo(courant);

        const Instantane snap = DepilerUndo();

        planche.items = snap.items;
        planche.strokes = snap.strokes;
        planche.active = snap.active;

        return true;
    }

    // Refaire la derniere action annulee
    bool Refaire(NkRefBoard& planche) {

        if (m_redoCount == 0) {
            return false;
        }

        FinDuGeste();

        Instantane courant;

        courant.items = planche.items;
        courant.strokes = planche.strokes;
        courant.active = planche.active;

        EmpilerUndo(courant);

        const Instantane snap = DepilerRedo();

        planche.items = snap.items;
        planche.strokes = snap.strokes;
        planche.active = snap.active;

        return true;
    }

    // Vider l'historique
    void Vider() {

        m_undoCount = 0;
        m_undoHead = 0;

        m_redoCount = 0;
        m_redoHead = 0;

        m_gesteActif = false;
        m_gesteCourant.clear();
    }

    std::size_t TailleUndo() const {
        return m_undoCount;
    }

    std::size_t TailleRedo() const {
        return m_redoCount;
    }

    std::size_t ProfondeurMax() const {
        return m_profondeurMax;
    }

private:

    static constexpr std::size_t CAPACITE_MAX = 4096;

    // Empiler un etat dans Undo
    void EmpilerUndo(const Instantane& snap) {

        const std::size_t cap =
            (m_profondeurMax < CAPACITE_MAX)
            ? m_profondeurMax
            : CAPACITE_MAX;

        if (m_undoCount < cap) {

            const std::size_t idx =
                (m_undoHead + m_undoCount) % CAPACITE_MAX;

            m_undo[idx] = snap;
            ++m_undoCount;

        } else {

            m_undo[m_undoHead] = snap;
            m_undoHead = (m_undoHead + 1) % CAPACITE_MAX;
        }
    }

    // Depiler un etat de Undo
    Instantane DepilerUndo() {

        const std::size_t idx =
            (m_undoHead + m_undoCount - 1) % CAPACITE_MAX;

        Instantane snap = m_undo[idx];

        --m_undoCount;

        return snap;
    }

    // Empiler un etat dans Redo
    void EmpilerRedo(const Instantane& snap) {

        const std::size_t cap =
            (m_profondeurMax < CAPACITE_MAX)
            ? m_profondeurMax
            : CAPACITE_MAX;

        if (m_redoCount < cap) {

            const std::size_t idx =
                (m_redoHead + m_redoCount) % CAPACITE_MAX;

            m_redo[idx] = snap;
            ++m_redoCount;

        } else {

            m_redo[m_redoHead] = snap;
            m_redoHead = (m_redoHead + 1) % CAPACITE_MAX;
        }
    }

    // Depiler un etat de Redo
    Instantane DepilerRedo() {

        const std::size_t idx =
            (m_redoHead + m_redoCount - 1) % CAPACITE_MAX;

        Instantane snap = m_redo[idx];

        --m_redoCount;

        return snap;
    }

    // Attributs
    std::size_t m_profondeurMax = 50;

    // Stockage dynamique pour eviter le debordement de pile
    std::vector<Instantane> m_undo;

    std::size_t m_undoHead = 0;
    std::size_t m_undoCount = 0;

    std::vector<Instantane> m_redo;

    std::size_t m_redoHead = 0;
    std::size_t m_redoCount = 0;

    bool m_gesteActif = false;

    std::string m_gesteCourant;
};

} 










