#pragma once

#include "axioms.h"
#include "impression.h"
#include "palettes/oscilla_palette.h"

using namespace cosmology;


namespace skummer {
class Wave : public Name {
public:
    Luon &luon;
    Point origin;
    HSLColor color;

    Wave(Luon &luon, Point origin, HSLColor color)
        : luon{luon},
          origin{origin},
          color{color} {
    }

    void paint(Lattice &lattice) {
        auto width = cyclic_embind(0, 2 * luon.delta, 2);
        for (int i = 0; i < width; i++) {
            color.hue += Randomizer::generate_proportion() * ACCENT;
            color.lightness = embind(0, luon.energy * 9, 90);
            lattice.set_pith(origin.x, origin.y, Pith{color.convert_to_rgb(), 10});
        }
    }
};


class Skummer : public Impression {
private:
    Psyche &psyche;
    lst<uptr<Wave>> waves;
    uptr<OscillaPalette> palette;
    uptr<Harmony> harmony;

public:
    Skummer(Psyche &psyche)
        : psyche{psyche},
          waves{} {
        vect<int> luon_indices{};
        luon_indices.reserve(LUON_COUNT);
        for (int i = 0; i < LUON_COUNT; i++) {
            luon_indices.push_back(i);
        }
        harmony = this->psyche.create_harmony(luon_indices);
        auto palette_harmony = this->psyche.create_harmony(luon_indices);
        palette = mkuptr<OscillaPalette>(mv(palette_harmony));
    }

    uptr<Lattice> experience() override {
        auto lattice = mkuptr<Lattice>(OBSERVATION_WIDTH, OBSERVATION_HEIGHT, Pith{Color{0, 0, 0}}, true);
        palette->step();
        for (auto &luon: *harmony->luons) {
            if (luon->energy > TWIST) {
                auto x = Randomizer::generate(OBSERVATION_WIDTH);
                auto origin = Point{x, scint(floor(scflt(OBSERVATION_HEIGHT) / 2))};
                auto wave = mkuptr<Wave>(*luon, origin, palette->get_color());;
                waves.push_back(mv(wave));
            }
        }
        for (auto &wave: waves) {
            wave->paint(*lattice);
        }
        while (waves.size() > 33) {
            waves.pop_front();
        }
        return lattice;
    }
};
}
