#include "SelfTest.h"

#include "../include/IsekaiHeroAPI.h"
#include "Config.h"
#include "Enchantments.h"
#include "CraftHooks.h"
#include "Loc.h"
#include "Passives.h"
#include "Plugin.h"
#include "Progression.h"
#include "Quests.h"
#include "Readiness.h"
#include "SelfTestFormat.h"
#include "Sounds.h"
#include "Voice.h"
#include "Shop.h"
#include "SkillTree.h"
#include "Storage.h"
#include "System.h"
#include "UI/Input.h"
#include "UI/Magelight.h"
#include "UI/Screens.h"
#include "UI/UiLogic.h"
#include "IsekaiBuildId.h"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

namespace Isekai::SelfTest {

    namespace {
        // One line of the report. `fatal` marks a check whose failure means a feature is
        // silently dead rather than merely unavailable — those are the ones worth chasing.
        struct Result {
            bool        pass;
            bool        fatal;
            std::string name;
            std::string detail;
        };

        void Add(std::vector<Result>& a_out, bool a_pass, bool a_fatal, std::string a_name,
                 std::string a_detail) {
            a_out.push_back({ a_pass, a_fatal, std::move(a_name), std::move(a_detail) });
        }

        // Does a keyword with this editor ID exist anywhere in the load order?
        // BGSKeyword keeps its editor ID as a real member (unlike most form types), so
        // this is a genuine lookup rather than a guess.
        [[nodiscard]] bool KeywordExists(const char* a_editorID) {
            auto* data = RE::TESDataHandler::GetSingleton();
            if (!data || !a_editorID) {
                return false;
            }
            for (auto* kw : data->GetFormArray<RE::BGSKeyword>()) {
                if (kw) {
                    const char* id = kw->GetFormEditorID();
                    if (id && std::string_view{ id } == a_editorID) {
                        return true;
                    }
                }
            }
            return false;
        }

        // --- the checks -------------------------------------------------------

        // Is IsekaiHero.esp the file this build expects? Every feature is anchored to a
        // form in it, and a mismatched or partially-edited ESP breaks them one at a time
        // rather than loudly.
        void CheckPlugin(std::vector<Result>& out) {
            const bool loaded = Plugin::IsLoaded();
            Add(out, loaded, true, "ESP loaded",
                loaded ? std::string(Plugin::kFileName)
                       : std::string(Plugin::kFileName) + " is NOT in the load order");
            if (!loaded) {
                return;  // everything below would just repeat the same failure
            }

            // The 8 ability spells. These carry every milestone passive AND every
            // Effect::kAttributes skill-tree node; a missing one silently drops whichever
            // actor value it backed.
            const auto covered = Passives::CoveredActorValues();
            constexpr std::size_t kExpectedAbilities = 10;
            Add(out, covered.size() == kExpectedAbilities, true, "ESP ability spells",
                std::to_string(covered.size()) + "/" + std::to_string(kExpectedAbilities) +
                    " resolved" +
                    (covered.size() == kExpectedAbilities
                         ? ""
                         : " — the missing ones grant nothing; see the Passives: lines above"));

            const auto [sounds, soundsTotal] = Sounds::Resolved();
            Add(out, sounds == soundsTotal, false, "ESP sound descriptors",
                std::to_string(sounds) + "/" + std::to_string(soundsTotal) + " resolved" +
                    (sounds == soundsTotal ? "" : " — those effects will be silent"));

            const auto [voices, voicesTotal] = Voice::Resolved();
            Add(out, voices == voicesTotal, false, "System voice descriptors",
                std::to_string(voices) + "/" + std::to_string(voicesTotal) + " resolved" +
                    (voices == voicesTotal ? "" : " — those lines will be silent"));

            auto* chest = Plugin::LookupOurForm<RE::TESObjectCONT>(0x000D7A);
            Add(out, chest != nullptr, true, "ESP storage container",
                chest ? "resolved" : "0x000D7A missing — Dimensional Storage cannot work");
            auto* codex = Plugin::LookupOurForm<RE::TESBoundObject>(0x000D7F);
            Add(out, codex != nullptr, false, "ESP storage codex",
                codex ? "resolved" : "0x000D7F missing — the physical shortcut is gone");

            // A reference with no owner of its own inherits the owner of the cell it sits
            // in, and the storage is moved into whatever cell the player stands in. Left
            // unowned it becomes the innkeeper's property, and every transfer is a theft.
            if (auto* chestRef = Storage::ChestRef()) {
                auto* player = RE::PlayerCharacter::GetSingleton();
                auto* base = player ? player->GetActorBase() : nullptr;
                const bool mine = base && chestRef->extraList.GetOwner() == base;
                Add(out, mine, true, "storage chest ownership",
                    mine ? "the player's own"
                         : "unowned — inside an NPC-owned building every transfer counts "
                           "as theft");
            }

            // The two things about this change a player cannot see from inside the game: did
            // the one-shot level migration run, and what price is this character's tree at.
            if (const auto& st = GetState(); st.reincarnated) {
                Add(out, st.levelGrantRetired, true, "level grant retired",
                    st.levelGrantRetired
                        ? "the System no longer sets the character level"
                        : "pending — it runs on the next load, or this save has no baseline");
                Add(out, st.nodeCostScale > 0.0f, true, "node price scale",
                    std::format("x{:.2f}, fixed at reincarnation", st.nodeCostScale));
            }
        }

        // The 79 milestones are the mod's biggest hand-typed surface: each names a quest
        // by editor ID, and one that does not match never pays out, silently.
        void CheckMilestones(std::vector<Result>& out) {
            const auto [missing, total] = Progression::UnresolvedMilestones();
            std::string detail = std::to_string(total - missing.size()) + "/" +
                                 std::to_string(total) + " milestone quests resolve";
            if (!missing.empty()) {
                detail += " — these can never fire: ";
                for (std::size_t i = 0; i < missing.size() && i < 6; ++i) {
                    detail += (i ? ", " : "") + missing[i];
                }
                if (missing.size() > 6) {
                    detail += ", +" + std::to_string(missing.size() - 6) + " more (see the log)";
                }
            }
            Add(out, missing.empty(), true, "milestone quests", std::move(detail));

            // Same contract the skill tree's attribute nodes live under: a passive whose
            // actor value has no ability spell behind it grants nothing and says nothing.
            // Reported by title AND actor value, because which value is uncovered depends
            // entirely on what the ESP's magic effects carry — that is not knowable from
            // the source, only from a running game.
            const auto covered = Passives::CoveredActorValues();
            std::vector<std::string> dead;
            for (const auto& [title, av] : Progression::PassiveActorValues()) {
                if (av == RE::ActorValue::kNone) {
                    continue;
                }
                if (std::find(covered.begin(), covered.end(), av) == covered.end()) {
                    const std::string entry =
                        std::string(title) + " (AV " + std::to_string(static_cast<int>(av)) + ")";
                    if (std::find(dead.begin(), dead.end(), entry) == dead.end()) {
                        dead.push_back(entry);
                    }
                }
            }
            std::string passDetail =
                std::to_string(covered.size()) + " actor values have an ability";
            if (!dead.empty()) {
                passDetail += " — these titles grant NOTHING: ";
                for (std::size_t i = 0; i < dead.size(); ++i) {
                    passDetail += (i ? ", " : "") + dead[i];
                }
                passDetail += " (the ESP needs an ability spell for that actor value)";
            }
            Add(out, dead.empty(), true, "milestone passives are backed",
                std::move(passDetail));
        }

        // Dimensional Storage. Its contents are no longer granted but bought, so the
        // thing that can silently break is the sweep behind each material pack: if a
        // filter stops matching, the pack still sells and still charges, and delivers
        // nothing.
        void CheckStorage(std::vector<Result>& out) {
            Add(out, true, false, "storage available",
                Storage::Available() ? "yes" : "no (character not reincarnated)");

            auto* ref = Storage::ChestRef();
            Add(out, true, false, "storage chest",
                ref ? "exists, " + std::to_string(ref->GetInventoryCounts().size()) +
                          " distinct item(s)"
                    : "not created yet (created on first use — normal)");

            struct Cat {
                Storage::MaterialCategory cat;
                const char*               name;
            };
            const Cat cats[] = {
                { Storage::MaterialCategory::kSmithing, "smithing" },
                { Storage::MaterialCategory::kAlchemy, "alchemy" },
                { Storage::MaterialCategory::kEnchanting, "soul gems" },
            };
            std::string detail;
            bool        allFound = true;
            for (const auto& c : cats) {
                const auto n = Storage::CountCategory(c.cat);
                if (n == 0) {
                    allFound = false;
                }
                detail += (detail.empty() ? "" : ", ") + std::string(c.name) + " " +
                          std::to_string(n);
            }
            Add(out, allFound, true, "shop material sweeps",
                detail + (allFound ? " materials found"
                                   : " — a category finds NOTHING; its pack would charge "
                                     "for an empty delivery"));

            // What our OWN goods (the ESP potions) resolve to and how many the chest
            // holds. "I bought a potion and it is not in the storage" cannot be answered
            // from the outside: a form that fails to resolve, a delivery that no-ops and
            // a chest the player is not looking at all look the same. This names each
            // potion, its runtime form and its count, so the log settles it.
            std::string held;
            std::size_t missing = 0;
            for (const auto& item : Shop::OurGoods()) {
                auto* obj = item.second;
                if (!obj) {
                    ++missing;
                    held += (held.empty() ? "" : ", ") + item.first + " UNRESOLVED";
                    continue;
                }
                held += (held.empty() ? "" : ", ") + item.first + " " +
                        std::to_string(Storage::ChestCount(obj));
            }
            if (held.empty()) {
                held = "no ESP goods in the catalog yet";
            }
            Add(out, missing == 0, false, "storage: our own goods", std::move(held));
        }

        void CheckQuests(std::vector<Result>& out) {
            const auto quarries = Quests::QuarryKeywords();
            std::vector<std::string> bad;
            for (const auto& [name, keyword] : quarries) {
                if (!KeywordExists(keyword)) {
                    bad.emplace_back(std::string(keyword) + " (" + name + ")");
                }
            }
            std::string detail =
                std::to_string(quarries.size() - bad.size()) + "/" +
                std::to_string(quarries.size()) + " keywords exist";
            if (!bad.empty()) {
                detail += " — MISSING: ";
                for (std::size_t i = 0; i < bad.size(); ++i) {
                    detail += (i ? ", " : "") + bad[i];
                }
                detail += " (those objectives can never be completed)";
            }
            Add(out, bad.empty(), true, "quest target keywords", std::move(detail));

            if (Quests::Active()) {
                Add(out, true, false, "active objective",
                    Quests::Text() + "  " + std::to_string(Quests::Progress()) + "/" +
                        std::to_string(Quests::Target()) + "  (+" +
                        std::to_string(Quests::Reward()) + " SP)");
            } else {
                // Not a failure: an un-reincarnated character is given no work.
                Add(out, true, false, "active objective",
                    GetState().reincarnated ? "none — EnsureObjective did not run?"
                                            : "none (character not reincarnated yet)");
            }
        }

        void CheckShop(std::vector<Result>& out) {
            const auto catalog = Shop::Catalog();
            Add(out, !catalog.empty(), true, "shop catalog",
                std::to_string(catalog.size()) +
                    " entries offered (potions appear here once their ESP records exist)");

            // Every advertised icon must be on disk, or the card renders blank. The static
            // check covers this too, but only for the entries it can see — this one covers
            // whatever the running catalog actually decided to offer.
            std::vector<std::string> missing;
            for (const auto& item : catalog) {
                const std::string path =
                    "Data\\Magelight\\IsekaiHero\\icons\\" + item.icon;
                if (!std::filesystem::exists(path)) {
                    missing.push_back(item.icon);
                }
            }
            std::string detail = std::to_string(catalog.size() - missing.size()) + "/" +
                                 std::to_string(catalog.size()) + " icons on disk";
            if (!missing.empty()) {
                detail += " — MISSING: ";
                for (std::size_t i = 0; i < missing.size(); ++i) {
                    detail += (i ? ", " : "") + missing[i];
                }
            }
            Add(out, missing.empty(), false, "shop card icons", std::move(detail));

            // How the rail will look. A shelf can be empty for a legitimate reason — the
            // potions only resolve once their ESP records exist — so this is a report,
            // not a failure. It is what tells a bug reporter whether a whole category
            // came up blank in game.
            std::string shelves;
            for (const auto& shelf : Shop::Shelves()) {
                const auto held = std::count_if(catalog.begin(), catalog.end(),
                                                [&](const auto& it) { return it.shelf == shelf; });
                shelves += (shelves.empty() ? "" : ", ") + shelf + " " + std::to_string(held);
            }
            Add(out, true, false, "shop shelves", std::move(shelves));
        }

        // The skill tree's runtime contracts. Its DATA (coordinates, keys, geometry) is
        // checked statically by tools/check.mjs; what only a running game can answer is
        // whether the things the table names actually exist and actually work.
        void CheckSkillTree(std::vector<Result>& out) {
            std::size_t count = 0;
            const auto* nodes = SkillTree::Nodes(count);
            Add(out, count > 0, true, "skill tree loaded",
                std::to_string(count) + " nodes");
            if (count == 0) {
                return;
            }

            // THE important one. Effect::kAttributes routes its bonus through the ESP's
            // ability spells (Passives), and only the actor values those spells cover can
            // be granted. A node naming any other actor value is a no-op that reports
            // nothing — you buy it, you pay for it, and nothing happens. This has bitten
            // once already, during the Tier-1 resistance batch.
            const auto covered = Passives::CoveredActorValues();
            std::vector<std::string> dead;
            for (std::size_t i = 0; i < count; ++i) {
                const auto& n = nodes[i];
                if (n.effect != SkillTree::Effect::kAttributes) {
                    continue;  // kDirectStat writes the actor value itself, no ability needed
                }
                for (const auto& b : n.bonus) {
                    if (b.av == RE::ActorValue::kNone) {
                        continue;
                    }
                    if (std::find(covered.begin(), covered.end(), b.av) == covered.end()) {
                        dead.emplace_back(std::string(n.name) + " (AV " +
                                          std::to_string(static_cast<int>(b.av)) + ")");
                    }
                }
            }
            std::string detail = std::to_string(covered.size()) + " actor values have an ability";
            if (!dead.empty()) {
                detail += " — these nodes grant NOTHING: ";
                for (std::size_t i = 0; i < dead.size(); ++i) {
                    detail += (i ? ", " : "") + dead[i];
                }
            }
            Add(out, dead.empty(), true, "attribute nodes are backed", std::move(detail));

            // Icons. A missing file is a blank tile, which reads as a broken tree rather
            // than a missing asset. Only meaningful where the built-in UI actually draws.
            if (!REL::Module::IsVR()) {
                std::vector<std::string> missingIcons;
                for (std::size_t i = 0; i < count; ++i) {
                    const std::string path =
                        "Data\\Magelight\\IsekaiHero\\icons\\" + std::string(nodes[i].icon);
                    if (!std::filesystem::exists(path)) {
                        missingIcons.emplace_back(nodes[i].icon);
                    }
                }
                std::string iconDetail = std::to_string(count - missingIcons.size()) + "/" +
                                         std::to_string(count) + " node icons on disk";
                if (!missingIcons.empty()) {
                    iconDetail += " — MISSING: ";
                    for (std::size_t i = 0; i < missingIcons.size(); ++i) {
                        iconDetail += (i ? ", " : "") + missingIcons[i];
                    }
                }
                Add(out, missingIcons.empty(), false, "skill tree icons", std::move(iconDetail));
            }

            // Anything the save remembers must still be a real node. A key that no longer
            // exists means points were spent on something this build cannot honour.
            const auto& st = GetState();
            const auto known = [&](std::uint32_t key) {
                for (std::size_t i = 0; i < count; ++i) {
                    if (nodes[i].key == key) {
                        return true;
                    }
                }
                return false;
            };
            std::vector<std::string> orphans;
            for (const auto key : st.unlockedNodes) {
                if (!known(key)) {
                    orphans.emplace_back("unlocked #" + std::to_string(key));
                }
            }
            for (const auto& [key, rank] : st.nodeRanks) {
                if (!known(key)) {
                    orphans.emplace_back("rank #" + std::to_string(key));
                }
            }
            std::string saveDetail = std::to_string(st.unlockedNodes.size()) + " unlocked, " +
                                     std::to_string(st.nodeRanks.size()) + " ranked";
            if (!orphans.empty()) {
                saveDetail += " — save refers to nodes this build does not have: ";
                for (std::size_t i = 0; i < orphans.size(); ++i) {
                    saveDetail += (i ? ", " : "") + orphans[i];
                }
            }
            Add(out, orphans.empty(), true, "saved nodes still exist", std::move(saveDetail));

            // A retired key must NOT be back in the table. Reusing one would hand whoever
            // still has it in their save a node they never bought — the saved list stores
            // bare numbers, so a recycled key is indistinguishable from a purchase.
            std::string retired;
            bool        clash = false;
            for (const auto& r : SkillTree::kRetiredNodes) {
                if (known(r.key)) {
                    clash = true;
                    retired += (retired.empty() ? "" : ", ") + std::string(r.name) + " (#" +
                               std::to_string(r.key) + ")";
                }
            }
            Add(out, !clash, true, "retired node keys stay retired",
                clash ? "REUSED: " + retired
                      : std::to_string(std::size(SkillTree::kRetiredNodes)) +
                            " retired key(s), none back in the tree");
        }

        void CheckCrafting(std::vector<Result>& out) {
            const bool item = CraftHooks::ItemCraftingHooksActive();
            const bool iter = CraftHooks::IterationHooksActive();
            Add(out, item, false, "crafting count/consume hooks",
                item ? "installed" : "NOT installed — storage materials will not be usable "
                                     "at a workbench in place");
            Add(out, iter, false, "crafting iteration hooks",
                iter ? "installed" : "NOT installed — alchemy/enchanting menus will not list "
                                     "stored materials");
        }

        // The eight System enchantments (nodes 24-31): every ENCH resolved, and the known flag
        // (set on the form, not saved) matches whether its node is unlocked.
        void CheckEnchantments(std::vector<Result>& out) {
            const auto resolved = Enchantments::Resolved();
            std::string bad;
            for (std::uint32_t key = 24; key <= 31; ++key) {
                const bool known = Enchantments::IsKnown(key);
                const bool unlocked = SkillTree::IsUnlocked(key);
                if (known != unlocked) {
                    bad += (bad.empty() ? "" : "; ") + std::string("node ") + std::to_string(key) +
                           (known ? " known but not unlocked" : " unlocked but not known");
                }
            }
            Add(out, resolved == 8 && bad.empty(), false, "isekai.enchantments",
                std::to_string(resolved) + " of 8 resolved" + (bad.empty() ? "" : "; " + bad));
        }

        // Every art record of the enchantment effects (plan 2026-12-06-enchantment-vfx-six, Tasks 1-4) plus
        // Divine Judgment's seven Enchantment Art Extender arts: 33 ARTO and 2 RFCT = 35. A miss is an effect
        // the game never shows; the keywords 0xDD4/0xDE3/0xDE4 are not art.
        void CheckEnchantVfx(std::vector<Result>& out) {
            static constexpr RE::FormID kArts[] = {
                0xDCD, 0xDCE, 0xDCF, 0xDD0, 0xDD1, 0xDD2, 0xDD3,   // Divine Judgment, EAE, per weapon type
                0xDD5, 0xDD6, 0xDD7, 0xDD8, 0xDD9, 0xDDA, 0xDDB,   // Stormchain, EAE, per weapon type
                0xDDC, 0xDDD, 0xDDE, 0xDDF, 0xDE0, 0xDE1, 0xDE2,   // Soul Rend, EAE, per weapon type
                0xDE5, 0xDE6,                                      // Stormchain and Soul Rend hit art
                0xDE7, 0xDE8, 0xDE9, 0xDEA,                        // Bulwark, Thorncrown, Phoenix, Voidstep idles
                0xDEB, 0xDEC,                                      // Soul Rend stream and Stormchain arc art
                0xDEF, 0xDF0, 0xDF1, 0xDF2,                        // reactions, rescue, landing (DLL)
            };
            static constexpr RE::FormID kEffects[] = { 0xDED, 0xDEE };   // RFCT stream and arc
            std::size_t resolved = 0;
            std::string missing;
            const auto count = [&](RE::FormID a_id, bool a_ok) {
                resolved += a_ok ? 1 : 0;
                if (!a_ok) {
                    missing += std::format("{}{:#05x}", missing.empty() ? "" : " ", a_id);
                }
            };
            for (const auto id : kArts) {
                count(id, Plugin::LookupOurForm<RE::BGSArtObject>(id) != nullptr);
            }
            for (const auto id : kEffects) {
                const auto* fx = Plugin::LookupOurForm<RE::BGSReferenceEffect>(id);
                count(id, fx && fx->data.artObject);
            }
            const auto total = std::size(kArts) + std::size(kEffects);
            Add(out, resolved == total, false, "isekai.enchantvfx",
                std::format("{} of {} resolved{}", resolved, total, missing.empty() ? "" : "; missing " + missing));
        }

        // The interface chrome — status buttons, blessing choice, rank insignia. Unlike
        // the tree and shop icons these are named inline rather than in a table, and the
        // rank ones are derived from a letter, so nothing at runtime would otherwise
        // notice they never deployed. A missing one draws nothing at all, which looks
        // like a button that was never built rather than a file that never arrived.
        void CheckUiIcons(std::vector<Result>& out) {
            static constexpr const char* kChrome[] = {
                "ui_skilltree.png",  "ui_storage.png",        "ui_shop.png",
                "blessing_normal.png", "blessing_hero.png",   "blessing_ascended.png",
                "blessing_full.png", "blessing_shattered.png", "blessing_dormant.png",
                "blessing_custom.png",
                "rank_e.png",        "rank_d.png",            "rank_c.png",
                "rank_b.png",        "rank_a.png",            "rank_s.png",
            };

            std::vector<std::string> missing;
            for (const char* icon : kChrome) {
                const std::string path = "Data\\Magelight\\IsekaiHero\\icons\\" + std::string(icon);
                if (!std::filesystem::exists(path)) {
                    missing.emplace_back(icon);
                }
            }
            std::string detail = std::to_string(std::size(kChrome) - missing.size()) + "/" +
                                 std::to_string(std::size(kChrome)) + " interface icons on disk";
            if (!missing.empty()) {
                detail += " — MISSING: ";
                for (std::size_t i = 0; i < missing.size(); ++i) {
                    detail += (i ? ", " : "") + missing[i];
                }
            }
            Add(out, missing.empty(), false, "interface icons", std::move(detail));
        }

        // Magelight UI is the only renderer (spec 6.5): without the host there is no
        // interface at all, so a missing host is a FAIL. The hud riding the fallback layer
        // still works (toasts are mirrored by the system page), so it passes with a note.
        // A page built from another DLL build is a WARN (spec 6.4): the UI still runs, it
        // just may not match what this DLL sends.
        void CheckMagelight(std::vector<Result>& out) {
            namespace ML = UI::Magelight;
            const bool host = ML::Available();
            Add(out, host, true, "magelight host",
                host ? "Magelight UI " + std::string(ML::HostVersion())
                     : "unavailable - no Isekai Hero screens (needs Magelight UI 1.7.0 or newer; "
                       "the Magelight lines in this log say why)");

            const bool sys = ML::ViewCreated(ML::View::System);
            Add(out, sys, true, "system view",
                sys ? "created" : "not created - the interactive screens cannot open");

            const bool hud = ML::ViewCreated(ML::View::Hud);
            Add(out, hud, true, "hud view",
                hud ? (ML::HudBelowPanels() ? "created (below panels)" : "created")
                    : "not created - no toasts, flourish or threat labels");

            // Both pages must have reported ready, and with this DLL's build id.
            struct PageRow { ML::View view; const char* name; };
            std::string detail;
            bool ready = true;
            bool stale = false;
            for (const PageRow& row : { PageRow{ ML::View::System, "system" },
                                        PageRow{ ML::View::Hud, "hud" } }) {
                if (!ML::ViewCreated(row.view)) {
                    continue;  // already reported above
                }
                if (!ML::PageReady(row.view)) {
                    ready = false;
                    detail += std::string(detail.empty() ? "" : "; ") + row.name + " page not ready";
                    continue;
                }
                const std::string version = ML::PageVersion(row.view);
                if (!UI::Logic::PageMatchesBuild(version, kUiBuildId)) {
                    stale = true;
                    // Page text: clipped to 64 characters, as the log line does.
                    detail += std::string(detail.empty() ? "" : "; ") + row.name + " page " +
                              version.substr(0, 64) + " != dll " + kUiBuildId;
                }
            }
            const bool created = sys && hud;
            if (detail.empty()) {
                detail = created ? std::string("both pages ready, build ") + kUiBuildId
                                 : "no page to check";
            }
            // Both outcomes only warn: the self-test can run before a slow page reports
            // ready, and a stale page still works (spec 6.4).
            Add(out, ready && !stale, /*fatal=*/false, "page ready", std::move(detail));
        }

        void CheckEnvironment(std::vector<Result>& out) {
            const bool vr = REL::Module::IsVR();
            Add(out, true, false, "runtime", vr ? "Skyrim VR" : "Skyrim SE/AE");
            CheckMagelight(out);

            const auto& st = GetState();
            Add(out, true, false, "character",
                st.reincarnated
                    ? "reincarnated, " + PowerName(st.power) + ", " +
                          std::to_string(st.systemPoints) + " SP"
                    : "not reincarnated yet");
            // A lost co-save fails here so a bug report shows it on the first screen.
            Add(out, !CoSaveLost(), false, "co-save", CoSaveStatus());
            Add(out, true, false, "dimensional storage",
                Storage::Available() ? "available" : "unavailable (not reincarnated)");
        }

        // #36: the readiness gate only runs while the character still waits for its
        // reincarnation, so a reincarnated save never logs "Readiness: ready" — by design.
        // Informational: says which of the two cases this log is.
        void CheckReadiness(std::vector<Result>& out) {
            if (GetState().reincarnated) {
                Add(out, true, false, "readiness",
                    "not polled: character is reincarnated (by design)");
                return;
            }
            Add(out, true, false, "readiness",
                std::string("waiting for reincarnation, current: ") +
                    std::string(Readiness::Name(Readiness::Check())));
        }

        // #37: every key the settings name is in the table the input handler consults,
        // with its modifier. Keyboard keys only; pad and VR buttons have no ini scan code
        // to compare against here.
        [[nodiscard]] bool HotkeysMatchConfig(std::string& a_detail) {
            struct Want {
                const char*   what;
                std::uint32_t key;
                std::uint32_t mod;
            };
            const Want wants[] = {
                { "System menu", Config::SystemMenuKey(), Config::SystemMenuModifier() },
                { "self-test", Config::SelfTestKey(), 0 },
            };

            std::string missing;
            for (const auto& w : wants) {
                if (w.key == 0) {
                    continue;  // switched off in the ini
                }
                if (!UI::IsKeyboardHotkeyArmed(w.key, w.mod)) {
                    missing += (missing.empty() ? "" : ", ") + std::string(w.what) + " " +
                               Config::KeyName(w.key) +
                               (w.mod ? " + " + Config::KeyName(w.mod) : std::string{});
                }
            }
            const auto armed = UI::ArmedHotkeysText();
            a_detail = armed.empty() ? "no hotkeys armed" : armed;
            if (!missing.empty()) {
                a_detail = "NOT armed: " + missing + " — table: " + a_detail;
            }
            return missing.empty();
        }

        void CheckHotkeys(std::vector<Result>& out) {
            std::string detail;
            const bool  ok = HotkeysMatchConfig(detail);
            Add(out, ok, true, "hotkeys armed", std::move(detail));
        }

        void WriteSelfTestLines(const std::vector<Result>& out) {
            for (const auto& r : out) {
                // A warning is a check that did not pass; a runner that only knows PASS
                // and FAIL must see it as one.
                const std::string detail =
                    r.pass ? r.detail : std::string(r.fatal ? "" : "(warn) ") + r.detail;
                logger::info("{}", Format::Line(r.name, r.pass, detail));
            }
            logger::info("{}", Format::kEnd);
        }

        // The public API, asked the way a foreign plugin asks it. Deliberately goes
        // through the real export and a real GetProcAddress rather than our internal
        // pointer: if the export ever loses its undecorated name, nothing else in this
        // project would notice, and every integration would break silently.
        void CheckModApi(std::vector<Result>& out) {
            auto* api = IsekaiHeroAPI::RequestInterface();

            Add(out, api != nullptr, /*fatal=*/false, "mod API export",
                api ? "RequestPluginAPI resolved, interface V1"
                    : "RequestPluginAPI did NOT resolve — no other mod can talk to us");

            if (!api) {
                return;
            }

            Add(out, true, false, "mod API state",
                std::string("active=") + (api->IsActive() ? "yes" : "no") +
                    ", tier=" + api->GetTierName() +
                    ", rank=" + std::to_string(static_cast<int>(api->GetRank())) +
                    ", points=" + std::to_string(api->GetSystemPoints()));

            // One key from each half of the tree, so the log shows both paths answering:
            // System Core is one-shot, Beast of Burden is repeatable.
            Add(out, true, false, "mod API node reads",
                "SystemCore rank=" +
                    std::to_string(api->GetNodeRank(IsekaiHeroAPI::Keys::kSystemCore)) +
                    ", BeastOfBurden rank=" +
                    std::to_string(api->GetNodeRank(IsekaiHeroAPI::Keys::kBeastOfBurden)));
        }
    }

    void Run(bool a_notify) {
        std::vector<Result> out;
        CheckPlugin(out);
        CheckEnvironment(out);
        CheckMilestones(out);
        CheckSkillTree(out);
        CheckQuests(out);
        CheckStorage(out);
        CheckShop(out);
        CheckUiIcons(out);
        CheckCrafting(out);
        CheckEnchantments(out);
        CheckEnchantVfx(out);
        CheckModApi(out);
        CheckReadiness(out);
        CheckHotkeys(out);

        std::size_t failed = 0;
        std::size_t fatal = 0;
        for (const auto& r : out) {
            if (!r.pass) {
                ++failed;
                if (r.fatal) {
                    ++fatal;
                }
            }
        }

        logger::info("================ ISEKAI HERO SELF-TEST ================");
        for (const auto& r : out) {
            logger::info("  [{}] {:<28} {}", r.pass ? "PASS" : (r.fatal ? "FAIL" : "warn"),
                         r.name, r.detail);
        }
        logger::info("  {} of {} checks passed{}", out.size() - failed, out.size(),
                     fatal > 0 ? " — SOMETHING IS BROKEN, see FAIL above" : "");
        logger::info("=======================================================");
        WriteSelfTestLines(out);

        // The in-game half of the report, on OUR panel rather than the engine's message
        // box. DebugMessageBox goes through Skyrim's menu queue, and in gameplay that
        // queue is not drained until some menu opens — so the report appeared minutes
        // later, when ESC was pressed. Our panel draws straight onto the overlay in the
        // next frame, which is the only way a diagnostic key can answer immediately.
        //
        // The automatic run on load draws NOTHING, not even on a failure: it fires while
        // the loading screen is still up, and anything it posts surfaces at whatever
        // unrelated moment the screen next frees up. That was the same ESC symptom.
        if (!a_notify) {
            return;
        }

        std::string body = std::to_string(out.size() - failed) + " of " +
                           std::to_string(out.size()) + " checks passed.\n";
        if (failed > 0) {
            body += "\n";
            for (const auto& r : out) {
                if (!r.pass) {
                    body += std::string(r.fatal ? "FAIL  " : "warn  ") + r.name + "\n        " +
                            r.detail + "\n";
                }
            }
        }
        body += "\nFull report: IsekaiHeroSKSE.log";

        // Instant reveal and a wide panel, same as the status ledger: this is a table, and
        // nobody wants to watch a typewriter spell out a diagnostic.
        // Never over an open screen or a decision still waiting for its answer (the
        // blessing): the report would replace it and drop its callback. The log has it all.
        if (UI::IsSystemScreenOpen()) {
            RE::SendHUDMessage::ShowHUDMessage(
                LF("selftest.busy", "[ SYSTEM ] Self-test: {} of {} checks passed. Full report: IsekaiHeroSKSE.log",
                   out.size() - failed, out.size())
                    .c_str());
            return;
        }

        // Red when a line FAILs (spec 7.2); warnings alone keep the window cyan.
        UI::ShowSystemWindow("[ SYSTEM ] SELF-TEST", std::move(body),
                             std::vector<std::string>{ "CLOSE" }, [](int) {}, 100000.0f, 900.0f,
                             fatal > 0 ? UI::Logic::Tone::Red : UI::Logic::Tone::Cyan);
    }

    // The Magelight pages report ready a few seconds after a load (the host reloads them,
    // about 3 s in Lauf 26), later than the report used to run. Wait for them, 250 ms at a
    // time and at most 10 s, so page-ready reports the state and not the race.
    static void RunWhenPagesReady(int a_triesLeft) {
        namespace ML = UI::Magelight;
        const auto waiting = [](ML::View a_view) { return ML::ViewCreated(a_view) && !ML::PageReady(a_view); };
        if (a_triesLeft > 0 && ML::Available() && (waiting(ML::View::System) || waiting(ML::View::Hud))) {
            DelayedMainThread(250, [a_triesLeft]() { RunWhenPagesReady(a_triesLeft - 1); });
            return;
        }
        Run(/*a_notify=*/false);
    }

    void RunOnLoad() {
        // Off the load handler and onto the next frame: the sweeps walk every recipe and
        // every ingredient in the load order, which has no business sitting inside the
        // engine's post-load pass.
        if (auto* task = SKSE::GetTaskInterface()) {
            task->AddTask([]() { RunWhenPagesReady(40); });
        }
    }

    void BindHotkeys(bool a_log) {
        // Scan code 0 means "off" — registering it armed a hotkey no key can ever produce
        // and then logged "hotkey 0x00 runs the self-test", which reads as if it were
        // ready. That line is the first thing anyone checks when the key does nothing.
        const auto key = Config::SelfTestKey();
        if (key == 0) {
            if (a_log) {
                logger::info("SelfTest: no hotkey (SelfTestKey = 0). The report is written "
                             "automatically after every game load anyway.");
            }
            return;
        }
        UI::RegisterHotkey(key, []() { Run(/*a_notify=*/true); });
        if (a_log) {
            logger::info("SelfTest: hotkey {} runs the self-test", Config::KeyName(key));
        }
    }

    void Event(std::string_view a_id, bool a_pass, std::string_view a_detail) {
        logger::info("{}", Format::Line(a_id, a_pass, a_detail));
        logger::info("{}", Format::kEnd);
    }

    void OnHotkeysRebound(bool a_tableChanged) {
        if (!a_tableChanged) {
            return;
        }
        std::string detail;
        const bool  ok = HotkeysMatchConfig(detail);
        Event("hotkeys-rebind", ok, detail);
    }

    namespace {
        // IsekaiHeroCraft.RunSelfTest(): a VM thread may not run the checks (they walk
        // forms and UI state), so this only queues the run and answers whether it could.
        bool RunSelfTestNative(RE::StaticFunctionTag*) {
            auto* task = SKSE::GetTaskInterface();
            if (!task) {
                return false;
            }
            task->AddTask([]() {
                logger::info("SelfTest: run requested by script (IsekaiHeroCraft.RunSelfTest)");
                Run(/*a_notify=*/false);
            });
            return true;
        }

        // IsekaiHeroCraft.DebugGrantNext(): test runs reach the milestone panel without a
        // quest (console completequest raises no event Isekai sees). Queued like RunSelfTest.
        bool DebugGrantNextNative(RE::StaticFunctionTag*) {
            auto* task = SKSE::GetTaskInterface();
            if (!task) {
                return false;
            }
            task->AddTask([]() {
                logger::info("Debug grant: requested by script (IsekaiHeroCraft.DebugGrantNext)");
                Progression::DebugGrantNext();
            });
            return true;
        }
    }

    bool RegisterPapyrus(RE::BSScript::IVirtualMachine* a_vm) {
        if (!a_vm) {
            return false;
        }
        a_vm->RegisterFunction("RunSelfTest", "IsekaiHeroCraft", RunSelfTestNative);
        a_vm->RegisterFunction("DebugGrantNext", "IsekaiHeroCraft", DebugGrantNextNative);
        logger::info("SelfTest: Papyrus natives IsekaiHeroCraft.RunSelfTest and DebugGrantNext registered");
        return true;
    }
}
