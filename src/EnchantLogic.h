#pragma once

// The rules behind the System enchantments, with every engine read taken out.
// tests/enchant_logic_tests.cpp feeds them by hand. Nothing here may include CommonLibSSE.

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <unordered_map>
#include <vector>

namespace Isekai::Enchant::Logic {

    struct Candidate {
        float distance;
        bool hostileToAttacker;
        bool alive;
        bool isAttacker;
        bool isFirstTarget;
    };

    // Indices of alive, hostile, in-range candidates that are neither the attacker nor the
    // first target, nearest first, at most a_maxJumps.
    inline std::vector<std::size_t> PickChainTargets(std::span<const Candidate> a_candidates,
                                                     std::size_t a_maxJumps, float a_range) {
        std::vector<std::size_t> out;
        for (std::size_t i = 0; i < a_candidates.size(); ++i) {
            const auto& c = a_candidates[i];
            if (c.alive && c.hostileToAttacker && !c.isAttacker && !c.isFirstTarget && c.distance <= a_range) {
                out.push_back(i);
            }
        }
        std::stable_sort(out.begin(), out.end(), [&](std::size_t a, std::size_t b) {
            return a_candidates[a].distance < a_candidates[b].distance;
        });
        if (out.size() > a_maxJumps) out.resize(a_maxJumps);
        return out;
    }

    inline float ReflectFraction(float a_summedPercent) {
        return std::clamp(a_summedPercent, 0.0f, 90.0f) / 100.0f;
    }

    inline constexpr float kPhoenixThreshold = 0.25f;
    inline constexpr double kPhoenixCooldownSeconds = 60.0;

    inline bool PhoenixShouldFire(float a_healthFraction, double a_now, double a_readyAt) {
        return a_healthFraction > 0.0f && a_healthFraction < kPhoenixThreshold && a_now >= a_readyAt;
    }

    inline std::optional<float> StrongestMagnitude(std::span<const float> a_magnitudes) {
        if (a_magnitudes.empty()) return std::nullopt;
        return *std::max_element(a_magnitudes.begin(), a_magnitudes.end());
    }

    // A cooldown still running at a_now; expired ones are not worth saving.
    inline constexpr bool CooldownLive(double a_readyAt, double a_now) { return a_readyAt > a_now; }

    // A loaded readyAt never lies more than one cooldown ahead: a corrupt (infinite) one would
    // block that actor's rescue forever. NaN passes through and fails CooldownLive.
    inline double ClampReadyAt(double a_readyAt, double a_now) {
        return std::min(a_readyAt, a_now + kPhoenixCooldownSeconds);
    }

    inline constexpr float       kStormchainRange = 800.0f;
    inline constexpr std::size_t kStormchainMaxJumps = 3;
    // The jump arc (meshes/isekai/effects/storm_arc.nif) has one fixed reach along its facing axis: art facing
    // another actor cannot stretch to its distance (ruling 2026-12-06), so short jumps overshoot visually.
    inline constexpr float kStormArcReach = kStormchainRange;
    inline constexpr float kStormArcSeconds = 0.4f;

    // Runtime moments (plan 2026-12-06-enchantment-vfx-six, Task 4): the plugin's ApplyArtObject durations,
    // equal to each mesh's sequence length (meshes/isekai/effects/<name>.nif).
    inline constexpr float kBulwarkReactSeconds = 1.2f;   // bulwark_react.nif
    inline constexpr float kThornReactSeconds = 1.0f;     // thorn_react.nif
    inline constexpr float kPhoenixRescueSeconds = 2.0f;  // phoenix_rescue.nif, in place of the 2 s shader flash
    inline constexpr float kVoidLandSeconds = 1.0f;       // void_land.nif

    // Flurries: at most one reaction per actor and kind per 0.4 s.
    inline constexpr double kReactionGapSeconds = 0.4;
    inline bool ReactionReady(double a_lastAt, double a_now) { return a_now - a_lastAt >= kReactionGapSeconds; }

    enum class Reaction : std::uint8_t { kBulwark, kThorn, kLanding };

    // What struck: a weapon (or anything that is not a spell, enchantment or potion), or magic with or
    // without a hostile effect. TESHitEvent also comes from beneficial spells, e.g. a follower's heal.
    enum class HitSource : std::uint8_t { kWeapon, kHostileMagic, kBeneficialMagic };

    // Bulwark and Thorncrown react only to a hostile hit whose cause is another actor (FormIDs, 0 = none).
    inline bool ReactsToHit(std::uint32_t a_wearer, std::uint32_t a_attacker, HitSource a_source) {
        return a_attacker != 0 && a_attacker != a_wearer && a_source != HitSource::kBeneficialMagic;
    }

    inline constexpr std::size_t kMaxReactionEntries = 256;

    // Last reaction per (actor, kind). Main thread only, no lock.
    class ReactionThrottle {
    public:
        // True, and the time taken, when this actor's reaction of this kind is ready.
        bool Take(std::uint32_t a_actor, Reaction a_kind, double a_now) {
            const auto key = (static_cast<std::uint64_t>(a_actor) << 8) | static_cast<std::uint8_t>(a_kind);
            const auto it = _lastAt.find(key);
            if (it != _lastAt.end() && !ReactionReady(it->second, a_now)) {
                return false;
            }
            if (it == _lastAt.end() && _lastAt.size() >= kMaxReactionEntries) {
                std::erase_if(_lastAt, [a_now](const auto& e) { return ReactionReady(e.second, a_now); });
                if (_lastAt.size() >= kMaxReactionEntries) {   // all of them inside one gap: start over
                    _lastAt.clear();
                }
            }
            _lastAt[key] = a_now;
            return true;
        }
        std::size_t Size() const { return _lastAt.size(); }

    private:
        std::unordered_map<std::uint64_t, double> _lastAt;
    };

    inline constexpr std::uint32_t kMaxSavedCooldowns = 4096;

    // Bounds a co-save read: a corrupt count must not drive an allocation.
    inline constexpr bool CooldownCountAcceptable(std::uint32_t a_count) { return a_count <= kMaxSavedCooldowns; }

}
