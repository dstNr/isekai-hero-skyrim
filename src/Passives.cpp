#include "Passives.h"

#include "Plugin.h"
#include "Progression.h"
#include "SkillTree.h"

#include <algorithm>
#include <map>
#include <vector>

namespace Isekai::Passives {

    namespace {
        // Local FormIDs of the ability spells, read out of the real IsekaiHero.esp
        // (see the form dump in Plugin.cpp). Spells do not keep their editor IDs at
        // runtime, so a FormID is the only handle we have.
        //
        // Note we do NOT record which actor value each spell is for: that is read back
        // off the spell's own magic effect below. Writing it down here would be a second
        // source of truth, free to drift out of step with what the ESP actually says.
        constexpr RE::FormID kAbilityFormIDs[] = {
            0x000D69,  // System: Vitality
            0x000D6A,  // System: Arcane
            0x000D6C,  // System: Endurance
            0x000D6E,  // System: Burden
            0x000D70,  // System: Warding
            0x000D72,  // System: Emberskin
            0x000D74,  // System: Frostskin
            0x000D76,  // System: Purity
            // Added later than the rest, hence the gap. Without it the two milestones
            // that grant Shock Resist ("Hitting the Books", "Trinity Restored") had no
            // ability to carry their bonus and silently granted nothing — the milestone
            // table names nine actor values and this list had only eight.
            0x000D8C,  // System: Shock Resist
            0x000DF5,  // System: Iron Skin (DamageResist, skill tree node "Iron Skin")
        };

        struct Ability {
            RE::SpellItem* spell = nullptr;
            RE::Effect*    effect = nullptr;  // the one whose magnitude we drive
        };

        // Actor value -> the ability that fortifies it.
        std::map<RE::ActorValue, Ability> g_abilities;

        // Flip to true to print our effects next to the vanilla ones that demonstrably
        // work on the same actor value. That is how we found out our abilities showed up
        // in the menu but fortified nothing: every working vanilla fortify carries the
        // Recover flag and archetype 34 (Peak Value Modifier); ours had neither.
        constexpr bool kCompareWithVanilla = false;

        using Flag = RE::EffectSetting::EffectSettingData::Flag;

        // Raw bit test rather than stl::enumeration::all(). The first attempt filtered
        // on all(kRecover) and matched nothing, even for effects FlagNames had just
        // printed "Recover" for — so the wrapper's semantics are not what they look
        // like here. Bit math has no such ambiguity.
        [[nodiscard]] bool HasFlag(const RE::EffectSetting* a_effect, Flag a_flag) {
            return (a_effect->data.flags.underlying() &
                    static_cast<std::uint32_t>(a_flag)) != 0;
        }

        std::string FlagNames(const RE::EffectSetting* a_effect) {
            std::string out;
            const auto  add = [&](Flag a_flag, const char* a_name) {
                if (HasFlag(a_effect, a_flag)) {
                    out += out.empty() ? "" : "|";
                    out += a_name;
                }
            };
            add(Flag::kHostile, "Hostile");
            add(Flag::kRecover, "Recover");
            add(Flag::kDetrimental, "Detrimental");
            add(Flag::kNoHitEvent, "NoHitEvent");
            add(Flag::kNoDuration, "NoDuration");
            return out.empty() ? "(none)" : out;
        }

        // Find vanilla effects that fortify the same actor value and print their setup.
        // Whatever they do that we do not is the answer.
        void CompareWithVanilla(RE::ActorValue a_av) {
            auto* data = RE::TESDataHandler::GetSingleton();
            if (!data) {
                return;
            }

            // No filtering, and the raw flag word alongside the decoded names. Two
            // attempts at filtering produced answers that contradicted each other, which
            // means an assumption in the decoding is wrong — so stop deciding what is
            // interesting and just print the ground truth.
            int shown = 0;
            for (auto* effect : data->GetFormArray<RE::EffectSetting>()) {
                if (!effect || effect->data.primaryAV != a_av || shown >= 6) {
                    continue;
                }
                if (effect->data.castingType != RE::MagicSystem::CastingType::kConstantEffect) {
                    continue;
                }
                logger::info("    candidate \"{}\": archetype={} rawFlags={:#010x} ({})",
                             effect->GetName(), static_cast<int>(effect->data.archetype),
                             effect->data.flags.underlying(), FlagNames(effect));
                ++shown;
            }
        }

        // The magnitude baked into an ESP spell is fixed; ours has to change as the
        // player earns more. Rewriting it is easy — but an ability already running on
        // the player snapshotted the old value, so it has to be re-applied to take.
        void Reapply(RE::Actor* a_player, RE::SpellItem* a_spell) {
            if (a_player->HasSpell(a_spell)) {
                a_player->RemoveSpell(a_spell);
            }
            a_player->AddSpell(a_spell);
        }
    }

    void Install() {
        g_abilities.clear();

        if (!Plugin::IsLoaded()) {
            logger::warn("Passives: {} not loaded — no ability spells", Plugin::kFileName);
            return;
        }

        for (const auto id : kAbilityFormIDs) {
            auto* spell = Plugin::LookupOurForm<RE::SpellItem>(id);
            if (!spell) {
                logger::error("Passives: no spell {:#08x} in {}", id, Plugin::kFileName);
                continue;
            }
            if (spell->effects.empty() || !spell->effects[0] || !spell->effects[0]->baseEffect) {
                logger::error("Passives: spell {:#08x} (\"{}\") has no magic effect attached", id,
                              spell->GetName());
                continue;
            }

            auto*      effect = spell->effects[0];
            const auto av = effect->baseEffect->data.primaryAV;

            if (const auto [it, fresh] = g_abilities.try_emplace(av, Ability{ spell, effect });
                !fresh) {
                logger::error(
                    "Passives: spell {:#08x} (\"{}\") drives the same actor value as an earlier "
                    "one — one of them is wired to the wrong magic effect",
                    id, spell->GetName());
                continue;
            }

            logger::info("Passives: \"{}\" -> AV {} | archetype={} rawFlags={:#010x} ({})",
                         spell->GetName(), static_cast<int>(av),
                         static_cast<int>(effect->baseEffect->data.archetype),
                         effect->baseEffect->data.flags.underlying(),
                         FlagNames(effect->baseEffect));

            if constexpr (kCompareWithVanilla) {
                CompareWithVanilla(av);
            }
        }

        logger::info("Passives: {} of {} abilities resolved", g_abilities.size(),
                     std::size(kAbilityFormIDs));
    }

    std::vector<RE::ActorValue> CoveredActorValues() {
        std::vector<RE::ActorValue> out;
        out.reserve(g_abilities.size());
        for (const auto& [av, ability] : g_abilities) {
            out.push_back(av);
        }
        return out;
    }

    bool PlayerCarriesAbility() {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            return false;
        }
        return std::ranges::any_of(g_abilities, [player](const auto& a_entry) {
            return player->HasSpell(a_entry.second.spell);
        });
    }

    void Refresh() {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player || g_abilities.empty()) {
            return;
        }

        // Total up what the earned milestones are worth, per actor value —
        // plus the flat bonuses from skill tree nodes bought with dragon souls.
        std::map<RE::ActorValue, float> totals;
        for (const auto* passive : Progression::EarnedPassives()) {
            totals[passive->actorValue] += Progression::PassiveAmount(*passive);
        }
        SkillTree::AccumulateBonuses(totals);

        for (auto& [av, ability] : g_abilities) {
            const auto it = totals.find(av);
            const float total = it != totals.end() ? it->second : 0.0f;

            // Nothing earned for this stat yet: make sure the ability is not sitting on
            // the player advertising a bonus of zero.
            if (total <= 0.0f) {
                if (player->HasSpell(ability.spell)) {
                    player->RemoveSpell(ability.spell);
                }
                continue;
            }

            ability.effect->effectItem.magnitude = total;
            Reapply(player, ability.spell);

            logger::info("Passive \"{}\": {:.0f}", ability.spell->GetName(), total);
        }
    }
}
