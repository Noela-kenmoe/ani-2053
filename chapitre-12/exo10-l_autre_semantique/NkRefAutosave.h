#pragma once

class NkRefAutosave {
public:
    explicit NkRefAutosave(float intervalSeconds = 60.0f)
        : mInterval(intervalSeconds > 0.0f ? intervalSeconds : 60.0f),
          mElapsedSinceSave(0.0f) {}

    void Touch() {
        // Intentionnellement sans effet sur mElapsedSinceSave :
        // l'intervalle se compte depuis la dernière sauvegarde.
    }

    bool Tick(float dt) {
        if (dt > 0.0f) {
            mElapsedSinceSave += dt;
        }
        return mElapsedSinceSave >= mInterval;
    }

    void Saved() {
        mElapsedSinceSave = 0.0f;
    }

    float Elapsed() const {
        return mElapsedSinceSave;
    }

    float Interval() const {
        return mInterval;
    }

private:
    float mInterval;
    float mElapsedSinceSave;
};
