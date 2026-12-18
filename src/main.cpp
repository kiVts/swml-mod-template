// My Mod: counts game ticks and shows the count on the mod's line in the SWML window.
// A starting point: replace what's here with your own mod. SDK guide: https://github.com/kiVts/swml/tree/main/sdk
#include "sdk.h"
#include "sdk_v2.hpp"

#include <cstdint>

namespace {

uint64_t ticks = 0;
swml_handle tick_listener = 0;
swml_handle status_timer = 0;

// Runs at the start of every game logic tick, on the game thread. Keep it short.
void on_tick(const swml_event*, void*) {
    ++ticks;
}

// Runs every few seconds on the game thread.
void on_timer(const swml_event*, void*) {
    mod_status("%llu ticks", static_cast<unsigned long long>(ticks));
}

// Runs once when SWML loads the mod. Return false (after mod_status) to stop loading it.
bool setup() {
    if (!swml2::require(SWML_CAP_GAME_LOOP, "My Mod")) return false;
    // settings.default.ini, with the player's changes on top. A missing or out-of-range value gives the fallback (5).
    const int64_t seconds = swml2::integer(L"status", L"interval_seconds", 5, 1, 60);
    if (swml2::on("swml.loop.begin", on_tick, nullptr, tick_listener) != SWML_OK ||
        swml2::task(SWML_LANE_GAME, on_timer, nullptr, status_timer, 1000, uint64_t(seconds) * 1000) != SWML_OK) {
        mod_status("Couldn't start");
        return false;
    }
    swml()->log(swml_self(), "Started.");  // logs/mods/my_mod.log in the SWML folder
    mod_status("Ready");
    return true;
}

ModSetup registration{setup};

}  // namespace
