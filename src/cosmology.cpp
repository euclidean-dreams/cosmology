#include "cosmology.h"
#include "impressions/watercolor.h"
#include "impressions/juice.h"
#include "impressions/barometer.h"
#include "impressions/bubbles.h"
#include "impressions/calibration.h"
#include "impressions/happy_pink_hearts.h"
#include "impressions/puff.h"
#include "impressions/workshop.h"
#include "impressions/here_there_be_dragons.h"
#include "impressions/obsidian.h"
#include "impressions/curvature.h"
#include "impressions/linework.h"
#include "impressions/gnarl.h"
#include "impressions/knit.h"
#include "impressions/meshwork.h"
#include "impressions/spherics.h"
#include "impressions/ambiance.h"
#include "impressions/skummer.h"
#include "impressions/helix.h"
#include "impressions/seaside.h"
#include "impressions/stasis.h"
#include "impressions/allegory/allegory.h"

#ifdef threads_found
#include "impressions/hymn.h"
#include "impressions/tyr.h"
#endif

namespace cosmology {
int OBSERVATION_WIDTH;
int OBSERVATION_HEIGHT;
int LUON_COUNT;
float GAIN = 1.0;
float MOVEMENT = 1.0;
float MAGNITUDE = 1.0;
float RESONANCE = 1.0;
float TWIST = 1.0;
float CHAOS = 1.0;
float COLOR = 1.0;
float ACCENT = 1.0;
uint64_t WORLD_SEED[4] = {333777333, 333999333, 999333999, 999777999};
int THREAD_COUNT = std::thread::hardware_concurrency();
int RENDER_TIMEOUT_MICROSECONDS = 5000;

Cosmology::Cosmology(int observation_width, int observation_height, int luon_count, Impressions impression_choice)
    : current_observation{} {
    OBSERVATION_WIDTH = observation_width;
    OBSERVATION_HEIGHT = observation_height;
    LUON_COUNT = luon_count;
    psyche = mkuptr<Psyche>(LUON_COUNT);
    if (impression_choice == Impressions::barometer) {
        impression = mkuptr<barometer::Barometer>(*psyche);
    } else if (impression_choice == Impressions::bubbles) {
        impression = mkuptr<bubbles::Effervescence>(*psyche);
    } else if (impression_choice == Impressions::calibration) {
        impression = mkuptr<calibration::Calibration>(*psyche);
    } else if (impression_choice == Impressions::happy_pink_hearts) {
        impression = mkuptr<happy_pink_hearts::HappyPinkHearts>(*psyche);
    } else if (impression_choice == Impressions::juice) {
        impression = mkuptr<juice::Juice>(*psyche);
    } else if (impression_choice == Impressions::puff) {
        impression = mkuptr<puff::Puff>(*psyche);
    } else if (impression_choice == Impressions::watercolor) {
        impression = mkuptr<watercolor::Watercolor>(*psyche);
    } else if (impression_choice == Impressions::workshop) {
        impression = mkuptr<workshop::Workshop>(*psyche);
    } else if (impression_choice == Impressions::here_there_be_dragons) {
        impression = mkuptr<here_there_be_dragons::HereThereBeDragons>(*psyche);
    } else if (impression_choice == Impressions::obsidian) {
        impression = mkuptr<obsidian::Obsidian>(*psyche);
    } else if (impression_choice == Impressions::curvature) {
        impression = mkuptr<curvature::Curvature>(*psyche);
    } else if (impression_choice == Impressions::linework) {
        impression = mkuptr<linework::Linework>(*psyche);
    } else if (impression_choice == Impressions::gnarl) {
        impression = mkuptr<gnarl::Gnarl>(*psyche);
    } else if (impression_choice == Impressions::knit) {
        impression = mkuptr<knit::Knit>(*psyche);
    } else if (impression_choice == Impressions::meshwork) {
        impression = mkuptr<meshwork::Meshwork>(*psyche);
    } else if (impression_choice == Impressions::spherics) {
        impression = mkuptr<spherics::Spherics>(*psyche);
    } else if (impression_choice == Impressions::ambiance) {
        impression = mkuptr<ambiance::Ambiance>(*psyche);
    } else if (impression_choice == Impressions::toroidaloids) {
        impression = mkuptr<allegory::Allegory>(*psyche, 0);
    } else if (impression_choice == Impressions::fireflies) {
        impression = mkuptr<allegory::Allegory>(*psyche, 1);
    } else if (impression_choice == Impressions::variegation) {
        impression = mkuptr<allegory::Allegory>(*psyche, 2);
    } else if (impression_choice == Impressions::skummer) {
        impression = mkuptr<skummer::Skummer>(*psyche);
    } else if (impression_choice == Impressions::helix) {
        impression = mkuptr<::helix::Helix>(*psyche);
    } else if (impression_choice == Impressions::stasis) {
        impression = mkuptr<::stasis::Stasis>(*psyche);
    } else if (impression_choice == Impressions::seaside) {
        impression = mkuptr<::seaside::Seaside>(*psyche);
    }

#ifdef threads_found
    else if (impression_choice == Impressions::tyr) {
        impression = mkuptr<tyr::Tyr>(*psyche);
    } else if (impression_choice == Impressions::hymn) {
        impression = mkuptr<hymn::Hymn>(*psyche);
    }
#endif
}

void Cosmology::experience(sptr<Signal<float>> &signal) {
    psyche->perceive(signal);
}

uptr<Lattice> Cosmology::observe() {
    return impression->experience();
}
}
