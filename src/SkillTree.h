#pragma once

#include "System.h"  // PowerLevel

#include <cstdint>
#include <map>

namespace Isekai::SkillTree {

    // What a node does when unlocked.
    enum class Effect {
        kAttributes,       // flat actor value bonuses, fed into Passives::Refresh
        kShoutCooldown,    // -20% shout recovery (kShoutRecoveryMult 1.0 -> 0.8)
        kAllShouts,        // every vanilla/DLC shout + all words of power
        kAllEnchantments,  // every enchantment known, no disenchanting needed
        kAllIngredients,   // all four effects of every ingredient known
        kAllSpells,        // every spell that has a tome
        kPerkPoint,        // +5 perk points — REPEATABLE, never enters unlockedNodes
        kDirectStat,       // one or more actor values set directly to
                           // baseline + amount*rank — REPEATABLE. For actor values with
                           // no ESP ability spell to fortify (move speed, resistances,
                           // regen rates): idempotent, so re-applying on load or after
                           // another purchase never stacks or drifts.
        kTeachEnchantment, // one System enchantment known (Enchantments::Teach)
        kMasterAllure,     // Allure - Pact of the Mazken: its whole skill tree (AllureBridge) — OPTIONAL, see Available
    };

    struct Bonus {
        RE::ActorValue av = RE::ActorValue::kNone;  // kNone = unused slot
        float          amount = 0.0f;
    };

    // Which labelled group a node is drawn in. Purely presentational — the real gates
    // are minPower/prereq — but both renderers frame the tree as named zones, and
    // deriving the grouping from x/y or from a node's position in the table would be a
    // second, silent source of truth that drifts the moment a node moves.
    enum class Zone {
        kCore,     // the hub and what hangs directly off it
        kMight,    // the left branch (Health / Thu'um / fire)
        kArcana,   // the right branch (Magicka / enchanting / frost)
        kShadow,   // the centre-down branch (Stamina / alchemy / disease) + capstone
        kMastery,  // the repeatable utility stats — their own rail, not the graph
        kEnchant,  // the eight System enchantments, right of Arcana, all off key 7
    };

    // Zone name for a header, e.g. "MIGHT". Centralised so both renderers label the
    // zones identically, the same reason TierName() exists.
    [[nodiscard]] const char* ZoneName(Zone a_zone);

    struct Node;

    // A node's title and description, translated. Both return a pointer with static
    // lifetime — into the loaded language table, or at the literal in the node itself —
    // because the tree window measures and draws them every frame and cannot afford a
    // string built per node per frame. Keyed by the node's numeric key, the same scheme
    // the milestone passives use and for the same reason: the key is already stable
    // across releases, so there is no naming rule to keep in step with the extractor.
    [[nodiscard]] const char* Name(const Node& a_node);
    [[nodiscard]] const char* Desc(const Node& a_node);

    struct Node {
        std::uint32_t key;   // stable across releases; never reuse a value
        Zone          zone;  // display grouping only — see Zone
        const char*   name;
        const char*   desc;
        const char*   icon;  // file name under Data\Magelight\IsekaiHero\icons
        float         x, y;  // layout coords in the tree canvas (1080p design space)
        std::int32_t  cost;  // System Points
        PowerLevel    minPower;   // minimum rebirth tier that may unlock this node.
                                  // The System's gifts deepen with the blessing:
                                  // NORMAL = self-made stats, HERO += omniscience,
                                  // ASCENDED += the capstone. Higher tiers include all
                                  // lower ones (PowerLevel is ordered Normal<Hero<Ascended).
        std::uint32_t prereq[2];  // node keys; 0 = none. All listed must be unlocked.
        Effect        effect;
        Bonus         bonus[3];

        // REPEATABLE nodes can be bought again and again: they never enter
        // unlockedNodes (so they keep pulsing as buyable) — their purchase count lives
        // in State::nodeRanks and drives the accumulated bonus. maxRank caps it (0 =
        // uncapped). One-shot nodes leave both at their defaults.
        bool         repeatable = false;
        std::int32_t maxRank = 0;

        // Only used by kDirectStat: the vanilla value each of its actor values sits at
        // before any rank is bought (100 for a *Mult AV like move speed or a regen rate,
        // 0 for a resistance/absorption/armor-rating AV). Added at struct end so
        // existing initializers are unaffected.
        float baseline = 0.0f;

        // Display size relative to a plain node. The hub, the capstone and the
        // Omniscience gifts are the tree's landmarks and read as such instead of being
        // the same tile as a +100 Health leaf. Presentational only.
        float scale = 1.0f;
    };

    // RETIRED node keys — removed from the tree, never to be reused. A save may still
    // list one as bought, so the loader has to recognise it, refund what it cost and drop
    // it; leaving it in place would fail the "saved nodes still exist" self-test and, more
    // to the point, leave points spent on something that no longer exists.
    //
    // 23 was "System Analysis", which gated a threat readout behind a purchase and a key
    // press. That reading is now simply visible over the actor (src/UI/ThreatLabels.cpp),
    // so there is nothing left to sell.
    struct RetiredNode {
        std::uint32_t key;
        std::int32_t  refund;  // what it cost, handed back on load
        const char*   name;
    };
    inline constexpr RetiredNode kRetiredNodes[] = {
        { 23, 10, "System Analysis" },
    };

    // Drop any retired node a save still carries and refund it. Call on load, before
    // anything reads the unlocked list. Returns how many were refunded.
    std::size_t RetireRemovedNodes();

    // The whole tree, for the window to draw.
    [[nodiscard]] const Node* Nodes(std::size_t& a_count);

    // Is the node part of this player's tree? Only an optional node can say no: its mod is
    // missing, or the player is not someone it works for. Main thread only.
    [[nodiscard]] bool Available(const Node& a_node);

    [[nodiscard]] bool IsUnlocked(std::uint32_t a_key);
    [[nodiscard]] bool PrereqsMet(std::uint32_t a_key);

    // How many times a REPEATABLE node has been bought (0 for one-shot or unbought).
    // Drives the hover readout ("RANK 3 / 10") and the accumulated bonus.
    [[nodiscard]] std::int32_t Rank(std::uint32_t a_key);

    // Cost of a repeatable node's NEXT purchase. MASTERY nodes — capped repeatables
    // like Beast of Burden or Storm Ward (maxRank > 0) — rise per tier, 5x from Novice
    // to Grandmaster; everything else (Perk Synthesis, one-shot nodes) is flat, same as
    // Node::cost. TryUnlock spends exactly this amount; both renderers show it instead
    // of the raw Node::cost so the sticker price matches what a purchase will cost.
    [[nodiscard]] std::int32_t NextCost(std::uint32_t a_key);

    // The tier (1 Novice .. 5 Grandmaster) a MASTERY node's current rank sits in, 2
    // ranks per tier. 0 for an unbought node or a non-mastery repeatable (Perk
    // Synthesis — a flat currency exchange, not a stat to master).
    [[nodiscard]] std::int32_t Tier(std::uint32_t a_key);

    // TierName(Tier(a_key)) as display text ("" for tier 0). Centralised so both
    // renderers show identical wording, the same reason PowerName() exists.
    [[nodiscard]] const char* TierName(std::int32_t a_tier);

    // Is the player's rebirth tier high enough to unlock this node? Gates the strong
    // "gift" nodes (omniscience for HERO+, capstone for ASCENDED) behind the blessing.
    [[nodiscard]] bool TierMet(std::uint32_t a_key);

    // The minimum rebirth tier a node needs — for the "requires HERO rebirth" hint.
    [[nodiscard]] PowerLevel RequiredPower(std::uint32_t a_key);

    // The tree's currency: System Points (docs/IDEAS.md) — paid by milestones,
    // seeded by the blessing, uncapped. Dragon souls stay out of the tree entirely.
    [[nodiscard]] std::int32_t Points();

    // The player's unspent perk points (engine-capped at 255, unsigned) — shown in the tree
    // header because the Perk Synthesis node feeds this pool.
    [[nodiscard]] std::int32_t PerkPool();

    // Spend points and unlock. Main thread only. False if locked/unaffordable/unknown.
    bool TryUnlock(std::uint32_t a_key);

    // How many System Points a respec would hand back: the cost of every node whose
    // effect can actually be undone. 0 when there is nothing to refund.
    //
    // Deliberately NOT refundable, and left untouched by Respec():
    //   * the four Omniscience unlocks — they write knowledge the player keeps (known
    //     flags on shouts/enchantments/ingredients, learned spells). Taking that back
    //     would also erase what they learned legitimately.
    //   * Allure Omniscience — levels and perks of another mod's tree, same reason.
    //   * Perk Synthesis — its points already became perk points, most likely spent.
    [[nodiscard]] std::int32_t RespecRefund();

    // System Points ever spent on the tree — every node, refundable or not (unlike
    // RespecRefund, which only counts what a respec would give back). A rough measure of
    // investment for things like System Rank, not a currency figure.
    [[nodiscard]] std::int32_t TotalInvested();

    // Refund those nodes and clear them, reverting their effects. Main thread only.
    // False if there was nothing to give back.
    bool Respec();

    // Re-assert everything the unlocked nodes promise. Knowledge unlocks and the
    // shout-cooldown value do not live in the save the way items do — like the
    // ability magnitudes, they are re-derived from the node list on every load.
    void ApplyOnLoad();

    // Flat attribute totals from unlocked nodes, added on top of the milestone
    // passives by Passives::Refresh. Deliberately NOT scaled by the blessing:
    // ASCENDED already earns souls four times faster — scaling the payout too
    // would double-dip.
    void AccumulateBonuses(std::map<RE::ActorValue, float>& a_totals);
}
