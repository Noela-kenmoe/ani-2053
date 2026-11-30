#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

#include <iostream>

namespace {

struct ScenarioResult {
    int touchCall = 150;
    int backupCall = -1;
    int window = -1;
    bool beforeLeaving = false;
};

template <typename AutosaveT>
bool RunDistinguishTest(float interval = 60.0f) {
    AutosaveT autosave(interval);

    // 600 appels Tick(1.0f) sans rien changer
    for (int i = 0; i < 600; ++i) {
        if (autosave.Tick(1.0f)) {
            autosave.Saved();
        }
    }

    autosave.Touch();
    return autosave.Tick(1.0f);
}

template <typename AutosaveT>
ScenarioResult RunLunchScenario(float interval = 60.0f) {
    AutosaveT autosave(interval);
    ScenarioResult res;

    for (int call = 1; call <= 3600; ++call) {
        if (call == 150) {
            autosave.Touch();
        }

        if (autosave.Tick(1.0f)) {
            autosave.Saved();
            if (call >= 150 && res.backupCall == -1) {
                res.backupCall = call;
                res.window = res.backupCall - 150;
                res.beforeLeaving = (res.backupCall <= 170);
            }
        }
    }

    return res;
}

void PrintScenarioLine(const char* prefix, const ScenarioResult& r) {
    std::cout << prefix << " : touche " << r.touchCall
              << ", secours " << r.backupCall
              << ", fenetre " << r.window
              << ", avant le depart : " << (r.beforeLeaving ? "oui" : "non")
              << "\n";
}

} // namespace

int main() {
    const bool saveDistinguishes = RunDistinguishTest<NkRefAutosave>(60.0f);
    const bool changeDistinguishes = RunDistinguishTest<NkRefAutosaveModif>(60.0f);

    std::cout << "distingue : sauvegarde " << (saveDistinguishes ? "OK" : "ECHEC")
              << ", modification " << (changeDistinguishes ? "OK" : "ECHEC")
              << "\n";

    const ScenarioResult fromSave = RunLunchScenario<NkRefAutosave>(60.0f);
    const ScenarioResult fromChange = RunLunchScenario<NkRefAutosaveModif>(60.0f);

    PrintScenarioLine("depuis la sauvegarde", fromSave);
    PrintScenarioLine("depuis la modification", fromChange);

    return 0;
}

