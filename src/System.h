#pragma once

#include <map>

// Core of the Isekai "System". Ported from the data model of the original
// Papyrus version (git tag papyrus-v1.0). Native C++ / CommonLibSSE-NG.

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace Isekai {

    // The engine's true cap on unspent perk points. CommonLibSSE declares the field
    // as int8, but the game treats it as UNSIGNED: a tester holding 202 points in the
    // vanilla menu read back as -54 through the signed lens. The cap is 255, and every
    // read must go through an unsigned cast.
    inline constexpr std::int32_t kMaxPerkPoints = 255;

    // Run fn on the main thread after a_ms. Game and UI calls must happen on the main
    // thread, so a detached timer marshals back through SKSE's task interface.
    void DelayedMainThread(std::uint32_t a_ms, std::function<void()> a_fn);

    // Run fn on the main thread once the game is free for a System window: none of ours
    // open, no game menu or dialogue, player controls not locked by a scripted scene.
    // Checks once a second until then.
    void WhenGameFree(std::function<void()> a_fn);

    // How much power the System grants on reincarnation.
    enum class PowerLevel {
        Normal,    // no boost, pure challenge
        Hero,      // maxed skills, some perks
        Ascended,  // maxed skills, the largest body, many perks
    };

    // Which skills the past life mastered.
    enum class SkillFocus {
        Balanced,
        Warrior,
        Mage,
        Thief,
        Custom,
    };

    // Player choices + runtime flags. One instance per game.
    struct State {
        // v14: what this character was before any blessing touched it, so a REBOOT can
        // put it back. Captured once, at the moment the first grant is applied, and never
        // overwritten — a second reboot must restore the ORIGINAL mortal, not the person
        // the last blessing made.
        //
        // Empty / 0 means never captured: a save from before v14, or a character no grant
        // was ever handed to (NORMAL, SHATTERED, a gift-less CUSTOM). REBOOT then says so
        // instead of pretending it can undo something it never saw.
        std::uint16_t      preLevel = 0;
        std::vector<float> preSkills;  // the 18 skill AVs, kOneHanded..kEnchanting
        float              preHealth = 0.0f;
        float              preMagicka = 0.0f;
        float              preStamina = 0.0f;

        bool       reincarnated = false;
        PowerLevel power = PowerLevel::Normal;
        SkillFocus skills = SkillFocus::Balanced;

        // "Shattered" awakening: keep the blessing's TIER (reward scale + the deeper
        // skill tree it unlocks) but skip the flat starting grant — skills, body,
        // gear, gold, the seeded points. A HERO/ASCENDED who wants the higher ceiling
        // without the handed-out floor earns every step at the blessing's pace.
        bool shattered = false;

        // "Dormant" awakening: the tier itself is not chosen up front but grows with
        // the character. `power` above stays the tier held RIGHT NOW — everything that
        // reads it (RewardScale, MilestonePerkPoints, how deep the skill tree opens)
        // therefore needs no special case — and CheckDormantAwakening() raises it as
        // the character levels: NORMAL, then HERO, then ASCENDED at the thresholds in
        // the ini. Orthogonal to `shattered`, which still decides whether each
        // awakening also hands over its flat grant.
        bool dormant = false;

        // The three blessing axes, normally locked together by the tier but separable on
        // the CUSTOM path. `power` above stays the REWARD tier (reward scale + milestone
        // perk points); these two split off the other two things a tier used to bundle:
        //   grantTier — which flat starting grant is handed over (NORMAL = none, i.e. the
        //               same "no floor" a SHATTERED start gives).
        //   treeTier  — how deep the skill tree opens (which node tiers are unlockable).
        // For every preset (and each dormant awakening) these are set to match power (or
        // NORMAL for a shattered start), so nothing about the presets changes. Only CUSTOM
        // sets them apart — e.g. the whole tree open (treeTier ASCENDED) on a NORMAL reward
        // pace, which self-balances because System Points are still earned at ×1. `custom`
        // just tags such a build so the panels can label it.
        PowerLevel grantTier = PowerLevel::Normal;
        PowerLevel treeTier = PowerLevel::Normal;
        bool       custom = false;

        // Milestones already paid out, by their stable key. Guards against paying
        // twice — quest stage events fire more than once, and the retroactive
        // catch-up runs on every load.
        std::vector<std::uint32_t> grantedMilestones;

        // The dimensional storage chest reference, created at runtime on first use
        // (see Storage.cpp). 0 = not created yet.
        std::uint32_t storageChest = 0;

        // Skill tree nodes bought with System Points, by their stable key. One-shot
        // nodes only — each appears at most once.
        std::vector<std::uint32_t> unlockedNodes;

        // Purchase counts for REPEATABLE nodes (incremental stat boosts), by node key.
        // These never enter unlockedNodes (so they stay buyable), so their rank — how
        // many times bought — is tracked here and drives the accumulated bonus.
        std::vector<std::pair<std::uint32_t, std::int32_t>> nodeRanks;

        // The System's own currency (docs/IDEAS.md): uncapped, unlike perk points,
        // and deliberately separate from dragon souls. Paid by milestones; souls can
        // be converted into it as their post-main-quest sink.
        std::int32_t systemPoints = 0;

        // The standing System objective (src/Quests.cpp), by its stable quarry key.
        // 0 = none yet; EnsureObjective rolls one on the next load. Kept as a key rather
        // than a table index so re-ordering the quarry table cannot silently turn a live
        // objective into a different one.
        std::uint32_t questKey = 0;
        std::int32_t  questProgress = 0;

        // How many the CURRENT objective needs, and what it pays. Snapshotted when the
        // objective is handed out rather than recomputed from the quarry table, because
        // both scale with character level: without this, levelling mid-hunt would move
        // the finish line you were already walking towards.
        std::int32_t questTarget = 0;
        std::int32_t questReward = 0;

        // Game time (in days, as Skyrim counts them) at which the System offers the next
        // objective. Objectives are no longer permanent: one is completed, a while
        // passes, and the next arrives on its own. 0 = no deadline set yet, which is
        // when the first-task clock in Quests::Tick is armed.
        float questNextDue = 0.0f;

        // How many objectives this character has been handed, ever. Two jobs, both of
        // which need to survive a reload: the very first one waits a shorter time and is
        // always the starter quarry (see kStarterKey), and neither may happen twice
        // because the save was reloaded.
        std::int32_t questsGiven = 0;

        // v16: the skill-tree price scale this character was created under.
        //
        // Config::NodeCostScale() may be changed in the ini at any time, but
        // SkillTree::RespecRefund gives back what RankCost charged, and MasteryCostToRank
        // sums every individual tier purchase so that a respec returns exactly what was
        // paid. A live scale would break that promise — buy at 1.0, refund at 2.0. So it
        // is read once, here, the way questReward is snapshotted when an objective is
        // handed out. REBOOT is how an existing character gets a new one.
        float nodeCostScale = 1.0f;

        // v16: the one-shot level migration has run.
        //
        // Before this build the blessing wrote actorData.level and re-asserted it after
        // every load, because that field does not persist for the player. The grant is
        // gone, so the number has to come down exactly once. A save with no v14 baseline
        // has nothing to come down to and is marked done without being touched.
        bool levelGrantRetired = false;

        // Lifetime kills per quarry type, by the same stable key the objectives use, and
        // counted whether or not an objective is standing. Every kKillsPerBounty of a type
        // pays a bounty: the System noticing what you actually hunt (#30).
        //
        // A map rather than a vector because the keys are stable identifiers with retired
        // values in the middle, not indices — see the quarry table in Quests.cpp.
        std::map<std::uint32_t, std::int32_t> killCounts;

        // Harvesting, smelting, tanning and crafting, counted as one track. Every
        // kProfessionActionsPerPoint of them pays a System Point, so the non-combat half
        // of the game feeds the System too (#30).
        std::int32_t professionActions = 0;
    };

    [[nodiscard]] State& GetState();

    // "NORMAL" / "HERO" / "ASCENDED" — for panels and logs.
    [[nodiscard]] std::string PowerName(PowerLevel a_power);

    // What the last load found in the co-save, for the self-test: "read (vN)", "none (…)"
    // or, when the character carries System abilities but no state came back, "LOST".
    [[nodiscard]] std::string CoSaveStatus();
    [[nodiscard]] bool        CoSaveLost();

    // Run the boot sequence now, on a character it has not run for yet. A no-op once
    // the System is bound. This is what the menu hotkey does for a player who set
    // AutoStart = 0, and the escape hatch if the automatic trigger never fires.
    void TriggerReincarnation();

    // Re-open the blessing choice on an existing, already-reincarnated character —
    // the "reboot the System" the panel offers. Only the blessing is re-chosen; every
    // earned thing (milestones, skill-tree nodes/ranks, System Points, the storage
    // chest) is kept. A previous FULL blessing's flat stats are NOT clawed back — we
    // track no deltas, so a true clean slate remains a new game. Main thread only.
    void RebootSystem();

    // Raise a DORMANT blessing to whatever tier the character's level has earned.
    // Cheap and idempotent: a no-op unless the player is dormant AND has crossed a
    // threshold they have not been paid for. Called wherever the level may have
    // changed — every menu close, and on load.
    void CheckDormantAwakening();

    // The character level at which a DORMANT blessing next rises, or 0 when the
    // player is not dormant / already ASCENDED. For the status panel.
    [[nodiscard]] std::uint16_t NextAwakeningLevel();

    // The level at which a DORMANT blessing reaches a_tier, or 0 for a player who is
    // not dormant. Lets the skill tree say "awakens at level 25" instead of "requires
    // a HERO rebirth" — for these players the seal is a timer, not a closed door.
    [[nodiscard]] std::uint16_t AwakeningLevelFor(PowerLevel a_tier);

    // Multiplier on every milestone reward — passives, dragon souls, the lot.
    // The blessing taken at the start is not a one-off head start: it decides how
    // fast the System keeps feeding you for the rest of the run.
    [[nodiscard]] float RewardScale();

    // Perk points a milestone endpoint pays out. Scaled to the blessing taken at the
    // start, so that choice keeps mattering for the whole playthrough.
    [[nodiscard]] std::int32_t MilestonePerkPoints();

    // Add perk points, clamped to what the engine can actually hold (kMaxPerkPoints).
    void GrantPerkPoints(std::int32_t a_points);

    // Add unspent dragon souls. Unlike perk points these have no engine cap.
    void GrantDragonSouls(std::int32_t a_souls);

    // Add System Points (never negative-clamps; spending happens in SkillTree).
    void GrantSystemPoints(std::int32_t a_points);

    // System Points a milestone pays: 1 base, 5 at endpoints, times RewardScale.
    [[nodiscard]] std::int32_t MilestoneSystemPoints(bool a_endpoint);

    // Install everything: co-save serialization (persist choices + the
    // "already reincarnated" flag) and a start-method-independent trigger that
    // fires the first time the player is actually in control in the world
    // (works with vanilla, coc, Alternate Start, Skyrim Unbound, ...).
    void Install();
}
