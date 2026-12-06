// Unit tests for src/EnchantLogic.h: the engine-free rules of the System enchantments
// (chain target pick, reflect cap, phoenix rescue gate, strongest magnitude, co-save bound, reaction throttle),
// without Skyrim. Run with tools/run-unit-tests.ps1.

#include "../src/EnchantLogic.h"

#include <cstdio>
#include <iterator>
#include <limits>
#include <vector>

namespace {
    int g_failed = 0;
    int g_checks = 0;

    void Expect(bool a_ok, const char* a_what, int a_line) {
        ++g_checks;
        if (!a_ok) {
            ++g_failed;
            std::printf("  FAIL line %d: %s\n", a_line, a_what);
        }
    }
#define EXPECT(cond) Expect((cond), #cond, __LINE__)

    using namespace Isekai::Enchant::Logic;

    void Chain() {
        std::vector<Candidate> c = {
            {300.f, true,  true,  false, true },   // the first target: never again
            {500.f, true,  true,  false, false},   // ok, 2nd nearest
            {200.f, true,  true,  false, false},   // ok, nearest
            {100.f, false, true,  false, false},   // follower: not hostile to the attacker
            {150.f, true,  false, false, false},   // dead
            {50.f,  true,  true,  true,  false},   // the attacker himself
            {900.f, true,  true,  false, false},   // out of range
            {600.f, true,  true,  false, false},   // ok, 3rd
            {650.f, true,  true,  false, false},   // ok but over the jump limit
        };
        const auto picked = PickChainTargets(c, 3, 800.f);
        EXPECT((picked == std::vector<std::size_t>{2, 1, 7}));
        EXPECT(PickChainTargets(c, 0, 800.f).empty());
        EXPECT(PickChainTargets({}, 3, 800.f).empty());
    }
    // One arc per jump target (the picked ones). The arc mesh has one fixed reach (ruling 2026-12-06: the art
    // cannot follow the jump distance), so it must reach every target the chain can pick, and it is trigger art:
    // gone within 2 s.
    void StormArc() {
        std::vector<Candidate> c = {
            {kStormchainRange, true, true, false, false},          // at the very edge of the range
            {kStormchainRange + 1.f, true, true, false, false},    // just out: no jump, no arc
            {10.f, true, true, false, false},
        };
        const auto picked = PickChainTargets(c, kStormchainMaxJumps, kStormchainRange);
        EXPECT((picked == std::vector<std::size_t>{2, 0}));
        for (const auto i : picked) {
            EXPECT(c[i].distance <= kStormArcReach);
        }
        EXPECT(kStormArcSeconds > 0.f && kStormArcSeconds <= 2.f);
    }
    void Reflect() {
        EXPECT(ReflectFraction(30.f) == 0.30f);
        EXPECT(ReflectFraction(250.f) == 0.90f);   // helper clamp only (plugin fallback, not wired); the shipped cap is the ESP base 13
        EXPECT(ReflectFraction(-5.f) == 0.0f);
    }
    void Phoenix() {
        EXPECT(PhoenixShouldFire(0.20f, 100.0, 50.0));
        EXPECT(!PhoenixShouldFire(0.30f, 100.0, 50.0));   // not low enough
        EXPECT(!PhoenixShouldFire(0.20f, 40.0, 50.0));    // still cooling down
        EXPECT(!PhoenixShouldFire(0.0f, 100.0, 50.0));    // already dead
    }
    void Strongest() {
        const float two[] = {40.f, 55.f};
        EXPECT(StrongestMagnitude(two) == 55.f);          // two items: one effect, the stronger
        EXPECT(!StrongestMagnitude({}).has_value());
    }
    void CooldownLiveTest() {
        EXPECT(CooldownLive(100.0, 99.0));
        EXPECT(!CooldownLive(100.0, 100.0));
        EXPECT(!CooldownLive(0.0, 5.0));
    }
    void ReadyAtClamp() {
        EXPECT(ClampReadyAt(130.0, 100.0) == 130.0);                                       // a running cooldown stays
        EXPECT(ClampReadyAt(std::numeric_limits<double>::infinity(), 100.0) == 160.0);     // corrupt: one cooldown at most
        EXPECT(!CooldownLive(ClampReadyAt(std::numeric_limits<double>::quiet_NaN(), 100.0), 100.0));
    }
    void CooldownBound() {
        EXPECT(CooldownCountAcceptable(0));
        EXPECT(CooldownCountAcceptable(4096));
        EXPECT(!CooldownCountAcceptable(4097));
    }
    // Flurries (Review Focus 2): one reaction per actor and kind per 0.4 s.
    void ReactionReadyTest() {
        EXPECT(!ReactionReady(10.0, 10.39));
        EXPECT(ReactionReady(0.0, 0.4));
        EXPECT(ReactionReady(10.0, 10.5));
        EXPECT(ReactionReady(-std::numeric_limits<double>::infinity(), 0.0));   // the first reaction ever
        EXPECT(kReactionGapSeconds == 0.4);
    }
    // A wearer of Bulwark and Thorncrown gets both reactions from one hit, each throttled on its own; another
    // wearer is not held up by the first.
    void ReactionSet() {
        ReactionThrottle t;
        EXPECT(t.Take(7, Reaction::kBulwark, 100.0));
        EXPECT(t.Take(7, Reaction::kThorn, 100.0));      // same hit, other kind
        EXPECT(!t.Take(7, Reaction::kBulwark, 100.2));   // a second attacker inside 0.4 s
        EXPECT(!t.Take(7, Reaction::kThorn, 100.3));
        EXPECT(t.Take(8, Reaction::kBulwark, 100.2));    // another wearer
        EXPECT(t.Take(7, Reaction::kBulwark, 100.4));
        EXPECT(!t.Take(7, Reaction::kThorn, 100.39));    // its own clock: still the hit at 100.0
        EXPECT(t.Take(7, Reaction::kThorn, 100.45));
        EXPECT(t.Take(7, Reaction::kLanding, 100.45));
        // attackers every 0.13 s for 2.6 s: one reaction per 0.4 s (at 0, 0.52, 1.04, 1.56, 2.08)
        ReactionThrottle f;
        int fired = 0;
        for (int i = 0; i < 20; ++i) {
            fired += f.Take(1, Reaction::kThorn, 200.0 + i * 0.13) ? 1 : 0;
        }
        EXPECT(fired == 5);
        // the store stays bounded: old entries go once it is full
        ReactionThrottle big;
        for (std::uint32_t a = 0; a < 3 * kMaxReactionEntries; ++a) {
            big.Take(a, Reaction::kBulwark, static_cast<double>(a));
        }
        EXPECT(big.Size() <= kMaxReactionEntries);
    }
    // Only a hostile hit from another actor makes Bulwark or Thorncrown react: a follower's healing spell, a
    // hit without a cause (a trap) or the wearer's own hit shows nothing.
    void HostileHit() {
        EXPECT(ReactsToHit(7, 9, HitSource::kWeapon));
        EXPECT(ReactsToHit(7, 9, HitSource::kHostileMagic));
        EXPECT(!ReactsToHit(7, 9, HitSource::kBeneficialMagic));
        EXPECT(!ReactsToHit(7, 0, HitSource::kWeapon));          // no cause
        EXPECT(!ReactsToHit(7, 7, HitSource::kWeapon));          // self
        EXPECT(!ReactsToHit(7, 7, HitSource::kHostileMagic));
    }
    // Every trigger art lasts a finite time, gone within 2 s (trigger budget).
    void MomentDurations() {
        for (const float s : { kBulwarkReactSeconds, kThornReactSeconds, kPhoenixRescueSeconds, kVoidLandSeconds }) {
            EXPECT(s > 0.f && s <= 2.f);
        }
        EXPECT(kBulwarkReactSeconds == 1.2f && kThornReactSeconds == 1.0f);
        EXPECT(kPhoenixRescueSeconds == 2.0f && kVoidLandSeconds == 1.0f);
    }
}

int main() {
    struct Test { const char* name; void (*fn)(); };
    const Test tests[] = {
        { "Chain", Chain },
        { "StormArc", StormArc },
        { "Reflect", Reflect },
        { "Phoenix", Phoenix },
        { "Strongest", Strongest },
        { "CooldownBound", CooldownBound },
        { "CooldownLive", CooldownLiveTest },
        { "ReadyAtClamp", ReadyAtClamp },
        { "ReactionReady", ReactionReadyTest },
        { "ReactionSet", ReactionSet },
        { "MomentDurations", MomentDurations },
        { "HostileHit", HostileHit },
    };

    int failedTests = 0;
    for (const auto& t : tests) {
        const int before = g_failed;
        t.fn();
        const bool ok = g_failed == before;
        failedTests += ok ? 0 : 1;
        std::printf("[%s] %s\n", ok ? "PASS" : "FAIL", t.name);
    }
    std::printf("%d of %d tests passed (%d checks, %d failed)\n",
                static_cast<int>(std::size(tests)) - failedTests, static_cast<int>(std::size(tests)),
                g_checks, g_failed);
    return failedTests == 0 ? 0 : 1;
}
