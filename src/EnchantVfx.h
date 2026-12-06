#pragma once

namespace Isekai::EnchantVfx {

    // Trigger art the records cannot carry, played by the plugin (plan 2026-12-06-enchantment-vfx-six).
    // Every art has a finite duration (Enchant::Logic::k...Seconds) and never goes on a null, deleted,
    // disabled, dead or unloaded (no 3D) actor. Main thread only.

    // The player's landing watch (Voidstep): a frame-tick listener that keeps an animation-graph sink on the
    // player, re-attached after a load, a new game or a new graph (race change). kDataLoaded, after
    // FrameTick::Install.
    void Install();

    // A hit on a_wearer by a_source (from the TESHitEvent sink): only a hostile hit (Logic::ReactsToHit) from a
    // live actor a_attacker other than the wearer. Then Bulwark's reaction if it carries Bulwark, Thorncrown's
    // turned toward a_attacker if it carries Thorncrown. Each kind at most once per actor per 0.4 s. Both
    // actors are rechecked here.
    void OnWearerHit(RE::FormID a_wearer, RE::FormID a_attacker, RE::FormID a_source);

    // Phoenix Heart's rescue, after the health came back: the rescue art in place of the old shader flash.
    void OnRescue(RE::Actor* a_actor);

    // The player landed: Voidstep's ring, if the player carries Voidstep. At most once per 0.4 s.
    void OnLanding(RE::Actor* a_actor);

    // Stormchain's jump: RFCT IsekaiFXStormArc's art on a_from (the struck target), turned toward a_to
    // (a jump target), for Logic::kStormArcSeconds. Nothing when either end is null or dead.
    void StormArc(RE::Actor* a_from, RE::Actor* a_to);
}
