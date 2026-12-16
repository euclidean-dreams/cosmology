#pragma once

#include "axioms.h"
#include "impression.h"
#include "palettes/damper_palette.h"

using namespace cosmology;


namespace helix {
int LANTERN_COUNT = 222;
int UPPER_PARTIAL_COUNT = 8;

int COLOR_COUNT = 2;


class Trilo : public Name {
private:
    uptr<Harmony> harmony;
    Point origin;
    float excitement = 0;
    float damper = 0;
    float damper_delta = 0.01;
    int palette_index = 0;

public:
    Trilo(Psyche &psyche, Luon &root_luon, Point origin)
        : origin{origin} {
        vect<int> luon_indices{};
        for (int upper_partial_index = 1; upper_partial_index < UPPER_PARTIAL_COUNT; upper_partial_index++) {
            auto luon_index = upper_partial_index * (root_luon.index + 1);
            if (luon_index < psyche.size()) {
                luon_indices.push_back(luon_index);
            }
        }
        harmony = psyche.create_harmony(luon_indices);
    }

    void show(Lattice &lattice, vect<uptr<DamperPalette>> &palettes) {
        float harmony_energy = 0;
        for (auto &luon: *harmony->luons) {
            harmony_energy += luon->smooth_log * 11;
        }
        excitement = embind_flt(0, excitement + harmony_energy - damper, 100);
        if (excitement >= 70) {
            damper_delta += 0.01;
        }
        if (excitement >= 10) {
            damper += damper_delta * 2;
        }
        if (excitement <= 10) {
            damper -= damper_delta * 4;
        }
        damper_delta -= 0.001;
        if (damper_delta < 0.01) {
            damper_delta = 0.01;
        }


        palette_index = embind(0, scflt(damper_delta * 5), COLOR_COUNT - 1);
        auto color = HSLColor{palettes[palette_index]->get_color().hue, 100, scint(excitement / 2)};
        auto adjusted_origin = ovufy(origin);
        lattice.set_pith(scint(adjusted_origin.x), scint(adjusted_origin.y), Pith{color.convert_to_rgb(), 1});
    }
};


class Helix : public Impression {
private:
    Psyche &psyche;
    vect<uptr<Trilo>> trilae;
    vect<uptr<DamperPalette>> palettes;

public:
    Helix(Psyche &psyche)
        : psyche{psyche} {
        vect<int> luon_indices{};
        luon_indices.reserve(LANTERN_COUNT);
        // ignore the bottom three, since they're significantly more volatile than the others
        for (int i = 3; i < LANTERN_COUNT; i++) {
            luon_indices.push_back(i);
        }
        auto harmony = this->psyche.create_harmony(luon_indices);
        auto index = 0;
        for (auto &luon: *harmony->luons) {
            int x = index;
            int y = 0;
            auto trilo = mkuptr<Trilo>(psyche, *luon, Point{x, y});
            trilae.push_back(mv(trilo));
            index++;
        }

        for (int i = 0; i < COLOR_COUNT; i++) {
            auto palette_harmony = psyche.create_harmony(luon_indices);
            palettes.push_back(mkuptr<DamperPalette>(mv(palette_harmony), i * HSL_HUE_MAX / COLOR_COUNT));
        }
    }

    uptr<Lattice> experience() override {
        auto background = HSLColor{0, 0, 0};
        auto lattice = mkuptr<Lattice>(OBSERVATION_WIDTH, OBSERVATION_HEIGHT, Pith{background.convert_to_rgb()}, true);
        for (auto &palette: palettes) {
            palette->step();
        }
        for (auto &trilo: trilae) {
            trilo->show(*lattice, palettes);
        }
        return lattice;
    }
};
}
