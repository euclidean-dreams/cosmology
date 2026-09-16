#pragma once

#include "axioms.h"
#include "luon.h"


namespace cosmology {
class OscillaPalette : public Name {
private:
    uptr<Harmony> harmony;
    HSLColor current_color;
    float radiance = 0;

public:
    OscillaPalette(uptr<Harmony> harmony) :
        harmony{mv(harmony)},
        current_color{determine_current_color()} {
    }


    HSLColor determine_current_color() {
        int base_hue = HSL_HUE_MAX * COLOR / 10;

        radiance += harmony->energy() * ACCENT;
        if (radiance > MAXFLOAT * 0.75) {
            radiance = 0;
        }
        auto hue_mod = cos(radiance / 7777) * HSL_HUE_MAX / 32 * RESONANCE;

        int hue = base_hue + hue_mod;
        int saturation = 77;
        int lightness = 33;
        return {hue, saturation, lightness};
    }

    HSLColor get_color() {
        return current_color;
    }

    void step() {
        current_color = determine_current_color();
    }
};
}
