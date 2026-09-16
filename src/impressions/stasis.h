#pragma once

#include "axioms.h"
#include "impression.h"

using namespace cosmology;

namespace stasis {
class Stasis : public Impression {
private:
    Psyche &psyche;

public:
    Stasis(Psyche &psyche)
        : psyche{psyche} {
    }

    uptr<Lattice> experience() override {
        auto lattice = mkuptr<Lattice>(OBSERVATION_WIDTH, OBSERVATION_HEIGHT, Pith{Color{0, 0, 0}}, true);
        for (int y = 0; y < lattice->height; y++) {
            for (int x = 0; x < lattice->width; x++) {
                auto color = HSLColor{60, 80, 77};
                lattice->set_pith(x, y, Pith{color.convert_to_rgb(), 1});
            }
        }
        return lattice;
    }
};
}
