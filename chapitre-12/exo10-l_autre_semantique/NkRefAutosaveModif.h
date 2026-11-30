#pragma once

class NkRefAutosaveModif {
public:
    explicit NkRefAutosaveModif(float intervalSeconds = 60.0f)
        : mInterval(intervalSeconds > 0.0f ? intervalSeconds : 60.0f),
          mElapsedSinceChange(0.0f) {}

    void Touch() {
        // Seule différence avec NkRefAutosave : remet le temps écoulé à zéro
        // afin de compter l'intervalle depuis la dernière modification.
        mElapsedSinceChange = 0.0f;
    }

    bool Tick(float dt) {
        if (dt > 0.0f) {
            mElapsedSinceChange += dt;
        }
        return mElapsedSinceChange >= mInterval;
    }

    void Saved() {
        mElapsedSinceChange = 0.0f;
    }

    float Elapsed() const {
        return mElapsedSinceChange;
    }

    float Interval() const {
        return mInterval;
    }

private:
    float mInterval;
    float mElapsedSinceChange;
};
