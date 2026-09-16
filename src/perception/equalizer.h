#pragma once

#include "axioms.h"

namespace cosmology {

class Equalizer : public Name {
public:
    uptr<Signal<float>> equalize(uptr<Signal<float>> origin) {
        auto output = mkuptr<Signal<float>>();
        for (auto &sample: *origin) {
            output->push_back(sample * GAIN);
        }
        return output;
    }
};

}
