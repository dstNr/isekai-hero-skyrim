#pragma once

namespace Isekai::EnchantVfx {

    // Trigger art the records cannot carry, played by the plugin (plan 2026-12-06-enchantment-vfx-six).
    // Main thread only.

    // Stormchain's jump: RFCT IsekaiFXStormArc's art on a_from (the struck target), turned toward a_to
    // (a jump target), for Logic::kStormArcSeconds. Nothing when either end is null or dead.
    void StormArc(RE::Actor* a_from, RE::Actor* a_to);
}
