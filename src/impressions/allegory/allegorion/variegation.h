#pragma once

#include <iostream>

#include "axioms.h"


class Variegation : public allegory::Allegorion {
private:
    Harmony &harmony;
    float radiance = 0;

public:
    Variegation(vect<uptr<Harmony>> &chorus, Luon &fundamental, Point origin, HSLColor color)
        : Allegorion(chorus, fundamental, origin, color),
          harmony{(*chorus[fundamental.index])} {
    }

    void sing(Lattice &lattice, OscillaPalette &palette) override {
        auto palette_color = palette.get_color();

        auto base_hue = scflt(palette_color.hue);
        radiance += fundamental.smooth_log * ACCENT;
        if (radiance > MAXFLOAT * 0.75) {
            radiance = 0;
        }
        auto hue_mod = cos(radiance / 7777) * HSL_HUE_MAX / 32 * RESONANCE;
        auto hue = base_hue + hue_mod;

        auto saturation = palette_color.saturation;
        auto lightness = palette_color.lightness;

        color = {scint(hue), saturation, lightness};

        auto existing_pith = lattice.get_pith(origin.x, origin.y);
        auto existing_color_sum = existing_pith.color.red + existing_pith.color.green + existing_pith.color.blue;
        auto current_rgb_color = color.convert_to_rgb();
        auto current_color_sum = current_rgb_color.red + current_rgb_color.green + current_rgb_color.blue;
        if (current_color_sum > existing_color_sum) {
            lattice.set_pith(origin.x, origin.y, Pith{color.convert_to_rgb(), 1});
        }
    }
};
