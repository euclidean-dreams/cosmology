#pragma once

#include "axioms.h"
#include "impressions/transformations.h"
#include "palettes/oscilla_palette.h"

using namespace cosmology;


namespace allegory {
class Allegorion : public Name {
protected:
    vect<uptr<Harmony>> &chorus;
    Luon &fundamental;
    HSLColor color;
    float hue_augment;
    Point origin;
    float direction;

public:
    Allegorion(vect<uptr<Harmony>> &chorus, Luon &fundamental, Point origin, HSLColor color)
        : chorus{chorus},
          fundamental{fundamental},
          color{color},
          origin{origin},
          direction{scflt(2 * M_PI * Randomizer::generate_proportion())} {
    }

    virtual void sing(Lattice &lattice, OscillaPalette &palette) = 0;
};

class Fireflies : public Allegorion {
public:
    Fireflies(vect<uptr<Harmony>> &chorus, Luon &fundamental, Point origin, HSLColor color)
        : Allegorion(chorus, fundamental, origin, color) {
    }

    void sing(Lattice &lattice, OscillaPalette &palette) override {
        float movement_magnitude = 0.01 + 0.01 * fundamental.energy;
        origin = Point::from_polar(origin, movement_magnitude, direction);
        direction += 0.01 * fundamental.delta;

        auto cardinal = toroidalize(origin);

        auto color_magnitude = fundamental.smooth_log * 33;
        color.hue = scint(color_magnitude) / 3 + palette.get_color().hue;
        color.hue %= HSL_HUE_MAX;
        auto saturation_magnitude = 33 + fundamental.energy * 333;
        color.saturation = embind_flt(0, saturation_magnitude, 100);;
        color.lightness = embind_flt(0, color_magnitude, 100);
        lattice.set_pith(scint(cardinal.x), scint(cardinal.y), Pith{color.convert_to_rgb(), 1});
    }
};

class Toroidaloids : public Allegorion {
public:
    Toroidaloids(vect<uptr<Harmony>> &chorus, Luon &fundamental, Point origin, HSLColor color)
        : Allegorion(chorus, fundamental, origin, color) {
    }

    void sing(Lattice &lattice, OscillaPalette &palette) override {
        float movement_magnitude = 0.01 + 0.01 * fundamental.energy;
        origin = Point::from_polar(origin, movement_magnitude, direction);
        direction += 0.01 * fundamental.delta;

        auto cardinal = toroidalize(origin);

        auto color_magnitude = fundamental.smooth_log * 33;
        color.hue = scint(color_magnitude) / 3 + palette.get_color().hue;
        color.hue %= HSL_HUE_MAX;
        auto saturation_magnitude = 33 + fundamental.energy * 333;
        color.saturation = embind_flt(0, saturation_magnitude, 100);;
        color.lightness = embind_flt(0, color_magnitude, 100);
        lattice.set_pith(scint(cardinal.x), scint(cardinal.y), Pith{color.convert_to_rgb(), 1});
    }
};
}
