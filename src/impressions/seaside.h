#pragma once

#include "axioms.h"
#include "impression.h"

using namespace cosmology;


namespace seaside {
class Seaside : public Impression {
private:
    Psyche &psyche;
    uptr<Harmony> harmony;

public:
    Seaside(Psyche &psyche)
        : psyche{psyche} {
    }

    uptr<Lattice> experience() override {
        auto background = HSLColor{128, 77, 77};
        auto lattice = mkuptr<Lattice>(OBSERVATION_WIDTH, OBSERVATION_HEIGHT, Pith{background.convert_to_rgb()}, true);
        return lattice;
    }
};
}
