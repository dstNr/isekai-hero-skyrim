#include "System.h"

#include "Config.h"
#include "Loc.h"
#include "CraftHooks.h"
#include "EnchantVfx.h"
#include "Enchantments.h"
#include "FrameTick.h"
#include "ModAPI.h"
#include "GuildBridge.h"
#include "Passives.h"
#include "Plugin.h"
#include "Progression.h"
#include "Professions.h"
#include "Quests.h"
#include "Readiness.h"
#include "SelfTest.h"
#include "SkillTree.h"
#include "Shop.h"
#include "SkyrimNet.h"
#include "Sounds.h"
#include "Storage.h"
#include "Voice.h"
#include "UI/Hud.h"
#include "UI/Input.h"
#include "UI/Magelight.h"
#include "UI/Screens.h"
#include "UI/ThreatLabels.h"

#include <algorithm>
#include <chrono>
#include <functional>
#include <string>
#include <thread>
#include <vector>

namespace Isekai {

    namespace {
        State g_state;

        // --- Co-save serialization IDs ---
        constexpr std::uint32_t kSerID = 'ISKA';    // unique plugin id
        constexpr std::uint32_t kRecState = 'STAT';  // record tag
        // 7: shattered flag; 8: repeatable node ranks; 9: dormant flag;
        // 10: grantTier / treeTier / custom (the decoupled CUSTOM axes);
        // 11: the standing System objective (questKey / questProgress);
        // 12: its snapshotted target/reward, and when the next one is due
        // 13: how many objectives this character has been given
        // 14: the pre-blessing baseline, so REBOOT can hand the body back
        constexpr std::uint32_t kVersion = 17;

        // What the last load read. A save with no record at all looks exactly like a new
        // character, so these two are how a lost co-save is told apart from one (Nexus
        // report: progress, System and storage gone, the System "recognised" the player
        // again). Reset by the revert callback before every load.
        std::uint32_t g_recordVersion = 0;  // 0 = no state record read
        bool          g_stateLost = false;

        void SystemMsg(const char* a_text) {
            RE::SendHUDMessage::ShowHUDMessage(a_text);
        }

        // Icon paths for the reincarnation choices. Files may not exist yet: a missing
        // icon renders as no icon, exactly as these buttons looked before, so wiring the
        // names ahead of the art costs nothing. See docs/UI_ART_PROMPTS.md.
        [[nodiscard]] std::string BlessingIcon(const char* a_name) {
            return std::string("Data\\Magelight\\IsekaiHero\\icons\\") + a_name;
        }

        // ---- Reincarnation flow (choice captured into g_state) ----

        // kMaxPerkPoints now lives in System.h — and is 255, not 127: the field is
        // unsigned in the engine's eyes, whatever CommonLibSSE's declaration says.

        // What each blessing grants. 0 = leave that stat untouched.
        struct Blessing {
            std::uint16_t skillLevel;    // set all 18 skills to at least this
            std::uint16_t attrTarget;    // raise Health/Magicka/Stamina to at least this
            std::int32_t  perkPoints;    // add to available perk points
            std::int32_t  gold;          // add to inventory
            std::int32_t  dragonSouls;   // add to the unspent soul pool
            std::int32_t  systemPoints;  // seed for the skill tree
        };

        // No character level in here any more, and that is the whole of #29. Skyrim's
        // levelled lists key off the player's level, so setting it to 150 pulled every
        // scaling enemy to its ceiling at once — "insanely hard before quickly catching
        // up, then trivialized" is one fact seen from both ends, not two complaints.
        //
        // Attributes used to be derived from that level ((150-1)*10/3 = 497 per stat).
        // They are now their own target, and both halves are settings: the curve is the
        // thing players asked to be able to tune.
        Blessing BlessingFor(PowerLevel a_power) {
            switch (a_power) {
            case PowerLevel::Hero:
                return { static_cast<std::uint16_t>(Config::HeroSkillLevel()),
                         static_cast<std::uint16_t>(Config::HeroAttributeTarget()),
                         10, 2000, 3, Config::HeroSystemPoints() };
            case PowerLevel::Ascended:
                return { static_cast<std::uint16_t>(Config::AscendedSkillLevel()),
                         static_cast<std::uint16_t>(Config::AscendedAttributeTarget()),
                         kMaxPerkPoints, 25000, 20, Config::AscendedSystemPoints() };
            default:  // Normal — pure challenge, no boosts
                return { 0, 0, 0, 0, 0, 0 };
            }
        }

        // A DORMANT awakening pays out the very same grant, just years of play later, so it
        // needs the same pre-blessing baseline captured here that an immediate grant does.
        //
        // Blessings only ever RAISE — on an existing save the character may already be
        // past parts of the blessing, and neither a rebirth nor an awakening may demote.
        // Remember the mortal before the System overwrites it. Once per character: a
        // second blessing must restore the ORIGINAL person, not the one the first one
        // made. Only called where a grant is actually about to be applied, so a NORMAL or
        // SHATTERED start captures nothing and REBOOT correctly reports it has nothing to
        // give back.
        void CaptureBaseline() {
            if (!g_state.preSkills.empty()) {
                return;  // already have it
            }
            auto* player = RE::PlayerCharacter::GetSingleton();
            auto* av = player ? player->AsActorValueOwner() : nullptr;
            if (!av) {
                return;
            }
            for (int i = static_cast<int>(RE::ActorValue::kOneHanded);
                 i <= static_cast<int>(RE::ActorValue::kEnchanting); ++i) {
                g_state.preSkills.push_back(av->GetBaseActorValue(static_cast<RE::ActorValue>(i)));
            }
            g_state.preLevel = player->GetLevel();
            g_state.preHealth = av->GetBaseActorValue(RE::ActorValue::kHealth);
            g_state.preMagicka = av->GetBaseActorValue(RE::ActorValue::kMagicka);
            g_state.preStamina = av->GetBaseActorValue(RE::ActorValue::kStamina);
            logger::info("Baseline captured: level {}, {} skills, H/M/S {}/{}/{}",
                         g_state.preLevel, g_state.preSkills.size(), g_state.preHealth,
                         g_state.preMagicka, g_state.preStamina);
        }

        // Put the character back on the level they had before their blessing — once.
        //
        // Until this build the blessing wrote actorData.level and re-asserted it after
        // every load. The grant is gone, and rather than wager on what the engine leaves
        // behind when nothing re-asserts it, the answer is stated here: the v14 baseline
        // is what this character was, so that is what they go back to.
        //
        // A save with no baseline (from before v14, or a SHATTERED start, which captures
        // none) has nothing to go back to. It is marked done and left alone; REBOOT
        // already tells such a character it cannot hand the body back.
        void RetireLevelGrant() {
            if (!g_state.reincarnated || g_state.levelGrantRetired) {
                return;
            }
            if (g_state.preLevel == 0) {
                g_state.levelGrantRetired = true;
                logger::info("Level grant retired: no baseline in this save — level left as it is");
                return;
            }
            auto* player = RE::PlayerCharacter::GetSingleton();
            auto* base = player ? player->GetActorBase() : nullptr;
            if (!base) {
                // Not marked done: try again on the next load rather than losing the
                // migration to a moment the player form was not ready.
                return;
            }
            const auto before = base->actorData.level;
            base->actorData.level = g_state.preLevel;
            g_state.levelGrantRetired = true;
            // GetLevel() is read back AFTER the write on purpose: it is the only evidence
            // a tester can produce that actorData.level is the field the player's own
            // level actually comes from. If the two numbers disagree in the log, the
            // migration wrote somewhere the game does not read.
            logger::info("Level grant retired: level {} -> {} (one-shot migration); "
                         "GetLevel() now {}",
                         before, g_state.preLevel, player->GetLevel());
        }

        float ApplyBlessing(const Blessing& b) {
            auto* player = RE::PlayerCharacter::GetSingleton();
            if (!player) {
                return 0.0f;
            }
            // Before a single value is written.
            if (b.skillLevel > 0 || b.attrTarget > 0) {
                CaptureBaseline();
            }
            auto* avOwner = player->AsActorValueOwner();

            // Skills: the 18 skill actor values are contiguous (kOneHanded..kEnchanting).
            if (b.skillLevel > 0 && avOwner) {
                for (int av = static_cast<int>(RE::ActorValue::kOneHanded);
                     av <= static_cast<int>(RE::ActorValue::kEnchanting); ++av) {
                    const auto avEnum = static_cast<RE::ActorValue>(av);
                    if (avOwner->GetBaseActorValue(avEnum) < static_cast<float>(b.skillLevel)) {
                        avOwner->SetBaseActorValue(avEnum, static_cast<float>(b.skillLevel));
                    }
                }
            }

            // Health/Magicka/Stamina are raised TO the target, never past it and never
            // lowered — the same "only if below" rule the skills above use.
            //
            // A target rather than a flat bonus, because the formula this replaces paid
            // out only the DIFFERENCE between the character's level and the granted one.
            // A DORMANT character awakening to ASCENDED at character level 80 received
            // 233 per stat, not 497, and must keep receiving only what they are missing.
            // A flat field would hand them the whole amount a second time.
            float granted = 0.0f;
            if (b.attrTarget > 0 && avOwner) {
                const float target = static_cast<float>(b.attrTarget);
                for (auto av : { RE::ActorValue::kHealth, RE::ActorValue::kMagicka,
                                 RE::ActorValue::kStamina }) {
                    const float have = avOwner->GetBaseActorValue(av);
                    if (have < target) {
                        avOwner->SetBaseActorValue(av, target);
                        granted = std::max(granted, target - have);
                    }
                }
            }

            GrantPerkPoints(b.perkPoints);
            GrantDragonSouls(b.dragonSouls);
            GrantSystemPoints(b.systemPoints);

            // Gold (Gold001 = 0x0000000F).
            if (b.gold > 0) {
                if (auto* gold = RE::TESForm::LookupByID<RE::TESObjectMISC>(0x0000000F)) {
                    player->AddObjectToContainer(gold, nullptr, b.gold, nullptr);
                }
            }

            return granted;
        }

        void ApplyReincarnation() {
            if (!RE::PlayerCharacter::GetSingleton()) {
                return;
            }

            // The flat starting grant follows grantTier, the dedicated field for it —
            // NORMAL (a SHATTERED or DORMANT start, or a CUSTOM "no floor") gives an empty
            // blessing, HERO/ASCENDED the corresponding table. reward pace (power) and tree
            // depth (treeTier) are separate; on a preset all three agree, on CUSTOM they may
            // not. A DORMANT start is NORMAL here and its grant arrives later via AwakenTo.
            // Fix the tree's prices for this character before a single point can be spent.
            // See State::nodeCostScale.
            g_state.nodeCostScale = Config::NodeCostScale();
            // And mark the one-shot level migration done. A character blessed by THIS
            // build was never handed a level, so there is nothing to retire — while the
            // v14 baseline it is about to capture is the character's own earned level.
            // Without this the migration would read that baseline on a later load and
            // drag the character back down to it. Saves from before the update never
            // reach this line, so they still migrate exactly once.
            g_state.levelGrantRetired = true;
            const Blessing b = BlessingFor(g_state.grantTier);
            const float attrBonus = ApplyBlessing(b);
            // No crafting stock here any more: the Dimensional Storage starts empty for
            // every blessing and is filled through the System Shop's material packs, so
            // what it holds is something the player chose to spend points on. HERO and
            // ASCENDED still fill it sooner — their reward scale multiplies point income.
            Storage::GrantCodexIfMissing();  // physical fallback access — every blessing
            Quests::EnsureObjective();       // the System's first standing objective

            logger::info(
                "Reincarnation applied: power={} skills={} attrTarget={} perks=+{} attr=+{} "
                "gold={} souls=+{}",
                PowerName(g_state.power), b.skillLevel, b.attrTarget, b.perkPoints, attrBonus,
                b.gold, b.dragonSouls);

            // Signal other plugins (e.g. a background picker) that the rebirth windows are
            // done. Once per rebirth: the three ApplyReincarnation callers are mutually
            // exclusive branches of the one selection chain, and a save load never reaches
            // here. strArg = blessing (power tier) name, numArg = tier (0 NORMAL, 1 HERO,
            // 2 ASCENDED; a DORMANT start reports NORMAL). Queued to the main thread so the
            // event source is only ever touched there.
            {
                const std::string blessing = PowerName(g_state.power);
                const float tier = static_cast<float>(static_cast<int>(g_state.power));
                if (auto* task = SKSE::GetTaskInterface()) {
                    task->AddTask([blessing, tier]() {
                        if (auto* src = SKSE::GetModCallbackEventSource()) {
                            SKSE::ModCallbackEvent ev{ "IsekaiHero_RebirthComplete", blessing.c_str(),
                                                     tier, nullptr };
                            src->SendEvent(&ev);
                            logger::info("RebirthComplete sent: strArg={} numArg={}", blessing,
                                         tier);
                        }
                    });
                }
            }

            // Tell SkyrimNet (if present) who the player now is, so AI NPCs can react to
            // the reincarnation. Persistent world-knowledge, third person. No-op without
            // SkyrimNet.
            SkyrimNet::PushEvent(
                "isekai_awakening",
                "This person has been reincarnated into this world as a hero bound to a "
                "mysterious progression System" +
                    std::string(g_state.dormant ? ", though its power still lies dormant and "
                                                  "will awaken as they grow stronger. "
                                                : ". ") +
                    "An otherworldly power (System tier: " + PowerName(g_state.power) +
                    ") clings to them, sensed faintly by those around them.");

            // PowerName() stays English throughout: NORMAL / HERO / ASCENDED are the
            // mod's own tier names, they appear in the log lines above as well, and a log
            // whose tier names change with the player's language is one nobody can compare
            // against anyone else's.
            std::string body =
                LF("awaken.complete", "REINCARNATION COMPLETE\n\n  Power level   {}{}\n",
                   PowerName(g_state.power),
                   g_state.custom      ? L("status.mode.custom", "  (CUSTOM)")
                   : g_state.dormant   ? L("status.mode.dormant", "  (DORMANT)")
                   : g_state.shattered ? L("status.mode.shattered", "  (SHATTERED)")
                                       : "");
            if (g_state.dormant) {
                body += LF("awaken.awakensAt", "  Awakens at    level {}\n",
                           Config::DormantHeroLevel());
            }
            // A CUSTOM build's three dials rarely agree, so spell them out.
            if (g_state.custom) {
                body += LF("awaken.customAxes",
                           "  Rewards       {}\n  Skill tree    {}\n  Starting gift {}\n",
                           PowerName(g_state.power), PowerName(g_state.treeTier),
                           PowerName(g_state.grantTier));
            }
            body += L("awaken.bound",
                      "\nThe System is now bound to your soul.\nYour new life begins.");

            // The biggest moment the mod has: let the flourish land before the panel.
            // (The sting comes with the flourish — PlayLevelUpEffect owns it.)
            UI::PlayLevelUpEffect(L("flourish.awakened", "AWAKENED"), PowerName(g_state.power));
            Voice::Say(g_state.custom                          ? Voice::Line::BlessingCustom
                       : g_state.dormant                       ? Voice::Line::BlessingDormant
                       : g_state.power == PowerLevel::Ascended ? Voice::Line::BlessingAscended
                       : g_state.power == PowerLevel::Hero     ? Voice::Line::BlessingHero
                                                               : Voice::Line::BlessingNormal);

            // Gold: the blessing has landed (spec 7.2).
            DelayedMainThread(1600, [body]() {
                UI::ShowSystemWindow(L("window.system", "[ SYSTEM ]"), body,
                                     { L("button.continue", "CONTINUE") }, [](int) {
                    // Now that the System is bound, sweep up whatever was completed
                    // before it existed — alternate starts finish the early main
                    // quests to skip the intro, and those deeds still count.
                    Progression::CatchUpOnLoad();
                }, 45.0f, 720.0f, UI::Logic::Tone::Gold);
            });
        }

        // Second step: take the power now, or earn it. FULL is the blessing as designed
        // (flat skills/body/fortune); SHATTERED keeps the tier's reward pace and deep
        // tree but starts you at the mortal floor. The question is orthogonal to DORMANT
        // — there it decides not *whether* the tiers arrive but whether each one still
        // arrives carrying its grant.
        void ShowPathSelection() {
            const std::string intro =
                g_state.dormant
                    ? L("path.dormant",
                        "The dormant blessing stirs.\n"
                        "How will each awakening reach you?\n"
                        "\n"
                        "  FULL       Every awakening arrives whole —\n"
                        "             skills, body and fortune granted\n"
                        "             the moment it comes.\n"
                        "  SHATTERED  Only the System's reach grows: faster\n"
                        "             rewards and deeper gifts unlock, but\n"
                        "             nothing is ever handed to you.\n"
                        "\n"
                        "Choose how you rise:")
                    : LF("path.choose",
                         "The {} blessing resonates.\n"
                         "How will you receive it?\n"
                         "\n"
                         "  FULL       Awaken at once — skills, body and\n"
                         "             fortune granted now.\n"
                         "  SHATTERED  The System is fractured. Begin as any\n"
                         "             mortal, but its rewards still flow faster\n"
                         "             and its deepest gifts stay open to you.\n"
                         "             Higher ceiling, same floor — earn it.\n"
                         "\n"
                         "Choose how you rise:",
                         PowerName(g_state.power));

            UI::ShowSystemWindow(
                L("window.system", "[ SYSTEM ]"), intro,
                std::vector<UI::Choice>{
                    { L("button.fullAwakening", "FULL AWAKENING"),
                      BlessingIcon("blessing_full.png"), false },
                    { L("button.shattered", "SHATTERED"),
                      BlessingIcon("blessing_shattered.png"), false, UI::Logic::Tone::Red },
                },
                [](int a_idx) {
                    g_state.shattered = (a_idx == 1);
                    // Full hands over the tier's flat grant; Shattered takes none. (For a
                    // dormant blessing grantTier stays NORMAL now and each awakening sets
                    // it in AwakenTo.) treeTier was already set to the tier in
                    // ShowPowerSelection, so it is unaffected either way.
                    g_state.grantTier = (g_state.shattered || g_state.dormant)
                                            ? PowerLevel::Normal
                                            : g_state.power;
                    logger::info("Awakening path: {}{}", g_state.shattered ? "SHATTERED" : "FULL",
                                 g_state.dormant ? " (DORMANT)" : "");
                    ApplyReincarnation();
                },
                45.0f, 720.0f, {},
                // A dormant blessing violet (spec 7.2), otherwise the default cyan; only
                // the SHATTERED button is red.
                g_state.dormant ? UI::Logic::ToneFor(UI::Logic::Blessing::Dormant)
                                : UI::Logic::Tone::Cyan);
        }

        // ---- CUSTOM build: the three axes, chosen one by one ----

        // A single reusable tier question (NORMAL/HERO/ASCENDED) that stores the pick via
        // a_set and then runs a_next.
        void AskTier(std::string a_prompt, std::function<void(PowerLevel)> a_set,
                     std::function<void()> a_next) {
            UI::ShowSystemWindow(
                L("window.system", "[ SYSTEM ]"), std::move(a_prompt),
                std::vector<UI::Choice>{
                    { "NORMAL", BlessingIcon("blessing_normal.png"), false },
                    { "HERO", BlessingIcon("blessing_hero.png"), false },
                    { "ASCENDED", BlessingIcon("blessing_ascended.png"), false },
                },
                [a_set = std::move(a_set), a_next = std::move(a_next)](int a_idx) {
                    a_set(static_cast<PowerLevel>(std::clamp(a_idx, 0, 2)));
                    a_next();
                },
                45.0f, 720.0f, {}, UI::Logic::ToneFor(UI::Logic::Blessing::Custom));  // the CUSTOM builder
        }

        void ShowCustomBuilder() {
            // Three independent dials, asked in turn: starting grant, reward pace, tree
            // ceiling. Each is a plain tier pick; the last applies the build.
            AskTier(
                L("custom.gift",
                  "CUSTOM — 1 of 3: STARTING GIFT\n"
                  "\n"
                  "The flat head start handed over at birth — skills, body,\n"
                  "gold and seed points.\n"
                  "\n"
                  "  NORMAL    Nothing. Begin as any mortal.\n"
                  "  HERO      A hero's start.\n"
                  "  ASCENDED  A transcendent's fortune."),
                [](PowerLevel t) { g_state.grantTier = t; },
                []() {
                    AskTier(
                        L("custom.pace",
                          "CUSTOM — 2 of 3: REWARD PACE\n"
                          "\n"
                          "How fast the System keeps paying out — milestone\n"
                          "passives, System Points, dragon souls, perk points.\n"
                          "\n"
                          "  NORMAL    x1. The honest grind.\n"
                          "  HERO      x2.\n"
                          "  ASCENDED  x4."),
                        [](PowerLevel t) { g_state.power = t; },
                        []() {
                            AskTier(
                                L("custom.tree",
                                  "CUSTOM — 3 of 3: SKILL TREE\n"
                                  "\n"
                                  "How deep the tree opens. You still buy each node\n"
                                  "with System Points, so a deep tree on a NORMAL\n"
                                  "pace is access, not a free ride.\n"
                                  "\n"
                                  "  NORMAL    The self-made half.\n"
                                  "  HERO      + the Omniscience gifts.\n"
                                  "  ASCENDED  + the World Tree capstone."),
                                [](PowerLevel t) { g_state.treeTier = t; },
                                []() {
                                    g_state.custom = true;
                                    g_state.dormant = false;
                                    g_state.shattered = false;
                                    logger::info("Custom build: reward={} tree={} grant={}",
                                                 PowerName(g_state.power),
                                                 PowerName(g_state.treeTier),
                                                 PowerName(g_state.grantTier));
                                    ApplyReincarnation();
                                });
                        });
                });
        }

        // The pick, numbered 0 NORMAL, 1 HERO, 2 ASCENDED, 3 DORMANT, 4 CUSTOM, whichever
        // of the two screens below it was made on.
        void TakeBlessing(int a_idx) {
            // CUSTOM sets the three axes apart in its own builder.
            if (a_idx == 4) {
                ShowCustomBuilder();
                return;
            }
            g_state.shattered = false;
            g_state.custom = false;
            // DORMANT is not a fourth tier: it starts at NORMAL and climbs the
            // same ladder on its own, so g_state.power stays the tier held now.
            g_state.dormant = (a_idx == 3);
            g_state.power = g_state.dormant ? PowerLevel::Normal
                                            : static_cast<PowerLevel>(std::clamp(a_idx, 0, 2));
            // For a preset the reward tier, the tree ceiling and (via Full) the
            // grant all agree: tree opens to the tier now; for DORMANT the tree
            // grows with each awakening (AwakenTo raises treeTier too).
            g_state.treeTier = g_state.power;
            g_state.grantTier = PowerLevel::Normal;  // set for real in ShowPathSelection
            logger::info("Power level selected: {} ({}{})", a_idx, PowerName(g_state.power),
                         g_state.dormant ? ", DORMANT" : "");
            // NORMAL has no floor to skip, so it never asks; HERO/ASCENDED and
            // DORMANT choose full-vs-shattered next.
            if (g_state.power == PowerLevel::Normal && !g_state.dormant) {
                ApplyReincarnation();
            } else {
                ShowPathSelection();
            }
        }

        void ShowPowerSelection();

        // The gifts behind TRANSMIGRATOR. BACK (also Escape and pad B) returns to the
        // first question, so looking here commits to nothing.
        void ShowTransmigratorSelection() {
            UI::ShowSystemWindow(
                L("window.system", "[ SYSTEM ]"),
                LF("blessing.transmigrator",
                   "A transmigrator arrives with a gift.\n"
                   "\n"
                   "  HERO      Awakened power.\n"
                   "  ASCENDED  Transcend mortal limits.\n"
                   "  DORMANT   The blessing sleeps. Begin as a mortal;\n"
                   "            it wakes to HERO at level {}, then to\n"
                   "            ASCENDED at level {}.\n"
                   "  CUSTOM    Set the pieces yourself — starting gift,\n"
                   "            reward pace and skill-tree depth, each on\n"
                   "            its own.\n"
                   "\n"
                   "Choose your gift:",
                   Config::DormantHeroLevel(), Config::DormantAscendedLevel()),
                std::vector<UI::Choice>{
                    { "HERO", BlessingIcon("blessing_hero.png"), false },
                    { "ASCENDED", BlessingIcon("blessing_ascended.png"), false },
                    { "DORMANT", BlessingIcon("blessing_dormant.png"), false },
                    { "CUSTOM", BlessingIcon("blessing_custom.png"), false },
                    { .label = L("button.back", "BACK"), .cancel = true },
                },
                [](int a_idx) {
                    if (a_idx == 4) {
                        ShowPowerSelection();
                    } else {
                        TakeBlessing(a_idx + 1);
                    }
                },
                45.0f, 720.0f, {}, UI::Logic::Tone::Gold);  // the blessing (spec 7.2)
        }

        // First question, two answers (Nexus feedback: five blessings at once were too
        // much for a first life). NORMAL is the plain start; the rest sit one step in.
        void ShowPowerSelection() {
            UI::ShowSystemWindow(
                L("window.system", "[ SYSTEM ]"),
                L("blessing.chooseStart",
                  "You have been reincarnated.\n"
                  "The System offers you a blessing.\n"
                  "\n"
                  "  NORMAL         No blessing. Pure challenge —\n"
                  "                 the start for a first life.\n"
                  "  TRANSMIGRATOR  Arrive with a gift: HERO, ASCENDED,\n"
                  "                 a DORMANT blessing or a CUSTOM build.\n"
                  "\n"
                  "Choose your path:"),
                std::vector<UI::Choice>{
                    { "NORMAL", BlessingIcon("blessing_normal.png"), false },
                    { L("button.transmigrator", "TRANSMIGRATOR"),
                      BlessingIcon("blessing_hero.png"), false },
                },
                [](int a_idx) {
                    if (a_idx == 1) {
                        ShowTransmigratorSelection();
                    } else {
                        TakeBlessing(0);
                    }
                },
                45.0f, 720.0f, {}, UI::Logic::Tone::Gold);  // the blessing (spec 7.2)
        }

        // ---- Dormant awakening ----

        // The tier a dormant character's level has earned. Read straight from the level
        // rather than stepped one rung at a time, so an existing save that takes the
        // dormant path at level 90 lands on ASCENDED at once instead of walking a ladder
        // it is long past.
        [[nodiscard]] PowerLevel EarnedTier(std::uint16_t a_level) {
            if (a_level >= Config::DormantAscendedLevel()) {
                return PowerLevel::Ascended;
            }
            if (a_level >= Config::DormantHeroLevel()) {
                return PowerLevel::Hero;
            }
            return PowerLevel::Normal;
        }

        void AwakenTo(PowerLevel a_tier) {
            const PowerLevel from = g_state.power;
            g_state.power = a_tier;      // reward tier catches up to the awakening
            g_state.treeTier = a_tier;   // and the tree opens to it

            // SHATTERED means the tier arrives bare — the faster reward pace and the
            // deeper tree open up, nothing is handed over.
            if (!g_state.shattered) {
                g_state.grantTier = a_tier;  // this awakening did hand over its grant
                ApplyBlessing(BlessingFor(a_tier));
                // No crafting stock is handed over here either — see ApplyReincarnation.
                // The awakening raises the reward scale, which is what pays for the
                // storage now.
            }

            const auto* player = RE::PlayerCharacter::GetSingleton();
            logger::info("Dormant awakening: {} -> {} at level {}{}", PowerName(from),
                         PowerName(a_tier), player ? player->GetLevel() : 0,
                         g_state.shattered ? " (SHATTERED)" : "");

            SkyrimNet::PushEvent(
                "isekai_awakening",
                "The dormant System within this hero has awakened further, rising to tier " +
                    PowerName(a_tier) + ". Their otherworldly power grows more palpable.");

            const bool ascended = (a_tier == PowerLevel::Ascended);
            // Two spelled-out calls rather than one with a ternary key: the extractor
            // matches on a literal key, and a computed one would be skipped without a
            // word — the template would simply be missing a string nobody notices.
            const char* mode =
                g_state.shattered ? L("status.mode.shattered", "  (SHATTERED)") : "";
            std::string body =
                ascended
                    ? LF("awaken.transcendence", "TRANSCENDENCE\n\n  Power level   {}{}\n",
                         PowerName(a_tier), mode)
                    : LF("awaken.awakening", "AWAKENING\n\n  Power level   {}{}\n",
                         PowerName(a_tier), mode);
            if (!ascended) {
                body += LF("awaken.transcendsAt", "  Transcends at level {}\n",
                           Config::DormantAscendedLevel());
            }
            body += ascended ? L("awaken.lastSeal",
                                 "\nThe last seal breaks. The System withholds\n"
                                 "nothing from you now.")
                             : L("awaken.opensEyes",
                                 "\nThe blessing that slept in your soul opens\n"
                                 "its eyes. The System reaches further.");

            UI::PlayLevelUpEffect(ascended ? L("flourish.transcended", "TRANSCENDED")
                                           : L("flourish.awakened", "AWAKENED"),
                                  PowerName(a_tier));
            Voice::Say(Voice::Line::Dormant, 900);  // after the flourish's sting
            DelayedMainThread(1600, [body]() {
                WhenGameFree([body]() {
                    UI::ShowSystemWindow(L("window.system", "[ SYSTEM ]"), body,
                                         { L("button.continue", "CONTINUE") }, [](int) {}, 45.0f, 720.0f,
                                         UI::Logic::Tone::Gold);  // AWAKENED / TRANSCENDED (spec 7.2)
                });
            });
        }

        void BeginReincarnation() {
            if (g_state.reincarnated) {
                return;
            }

            // Every screen is a Magelight page, on every runtime (spec 6.5). Without it,
            // do not consume the one-shot flag below — otherwise the character would be
            // marked reincarnated with no way ever to pick a blessing (a soft-brick of the
            // core feature). Bail instead; the menu-close watcher calls back in, and once
            // Magelight UI is there the flow starts normally. A single note (a native
            // notification, which renders everywhere) says what is needed.
            if (!UI::Available()) {
                static bool warned = false;
                if (!warned) {
                    warned = true;
                    logger::warn("Reincarnation held: Magelight UI is not available, so the "
                                 "blessing choice could not be shown.");
                    UI::ShowNeedsMagelight();
                }
                return;
            }

            g_state.reincarnated = true;  // fire exactly once per character
            Voice::Say(Voice::Line::Reincarnation);

            logger::info("Reincarnation triggered — System boot sequence");

            // Solo-Leveling style boot: paced [SYSTEM] messages, then the rank menu.
            SystemMsg(L("boot.1", "[ SYSTEM ] Soul signature detected..."));
            DelayedMainThread(1500, []() {
                SystemMsg(L("boot.2", "[ SYSTEM ] Analyzing dimensional residue..."));
            });
            DelayedMainThread(3000, []() {
                SystemMsg(L("boot.3", "[ SYSTEM ] Awakening protocol ready."));
            });
            DelayedMainThread(4500, []() { ShowPowerSelection(); });
        }

        void TryTrigger() {
            // A save whose System state did not come back must not be greeted by a fresh
            // System: saving afterwards would bury the old state for good. The System key
            // still starts over (TriggerReincarnation), for a player who means it.
            if (g_stateLost) {
                return;
            }
            // The order of the gates is Readiness::DecideTrigger's and pinned by
            // tests/readiness_tests.cpp. A reincarnated character is not asked about
            // readiness at all, so a loaded save past its reincarnation never logs
            // "Readiness: ready" (#36). "Ready" alone is not "in the game world" either —
            // see Readiness::InGameWorld.
            const auto step = Readiness::DecideTrigger(
                g_state.reincarnated, [] { return Readiness::IsPlayerReady(); },
                Config::AutoStart(), [] { return Readiness::InGameWorld(); });

            switch (step) {
            case Readiness::TriggerStep::kHeldNoAutoStart: {
                // AutoStart = 0: the player boots the System with the menu hotkey instead.
                // Alternate starts that open with a prologue elsewhere (a modern-world
                // intro above all) put the boot sequence somewhere it does not belong, and
                // no cell heuristic can tell that apart from a normal start — the player can.
                static bool logged = false;
                if (!logged) {
                    logged = true;
                    logger::info("Reincarnation held: AutoStart = 0 — waiting for the System "
                                 "hotkey (key={})",
                                 Config::KeyName(Config::SystemMenuKey()));
                }
                return;
            }
            case Readiness::TriggerStep::kBegin:
                BeginReincarnation();
                return;
            default:
                return;  // reincarnated, not ready, or still in a chargen start room
            }
        }

        // ------------------------------------------------------------------
        // Trigger: watch menu open/close (fires on the main thread). Whenever a
        // menu closes we re-check readiness; the persisted flag guarantees the
        // reincarnation runs exactly once per character.
        // ------------------------------------------------------------------

        bool BindAllHotkeys(bool a_log);

        // Re-read both inis and re-push the handful of values that are cached rather than
        // read live. Hotkeys are among them: they rebind here too, so nothing in [Hotkey]
        // needs a restart any more.
        void ReloadSettings() {
            Config::Load();
            // A rebind is silent unless the table changed; then the self-test says whether
            // the new keys are the ones armed (#37).
            const bool changed = BindAllHotkeys(/*a_log=*/false);
            SelfTest::OnHotkeysRebound(changed);
            UI::Screens::OnSettingsReloaded();  // the pages re-render at a changed UiScale
        }

        class MenuWatcher : public RE::BSTEventSink<RE::MenuOpenCloseEvent>,
                            public RE::BSTEventSink<RE::LevelIncrease::Event> {
        public:
            static MenuWatcher* GetSingleton() {
                static MenuWatcher singleton;
                return std::addressof(singleton);
            }

            RE::BSEventNotifyControl ProcessEvent(
                const RE::MenuOpenCloseEvent* a_event,
                RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override {
                if (a_event && !a_event->opening) {
                    // SkyUI's MCM lives inside the journal, and MCM Helper writes its ini
                    // as the menu closes. Re-reading here is what makes a changed setting
                    // take hold without a restart.
                    if (a_event->menuName == RE::JournalMenu::MENU_NAME) {
                        ReloadSettings();
                    }
                    TryTrigger();
                    // The level-up event below is the real trigger; this is the retry
                    // for the case where it landed while a menu still held the screen.
                    CheckDormantAwakening();
                }
                return RE::BSEventNotifyControl::kContinue;
            }

            RE::BSEventNotifyControl ProcessEvent(
                const RE::LevelIncrease::Event*,
                RE::BSTEventSource<RE::LevelIncrease::Event>*) override {
                // No voice line on a character level up: the System speaks on its own rank rise.
                CheckDormantAwakening();
                return RE::BSEventNotifyControl::kContinue;
            }

        private:
            MenuWatcher() = default;
        };

        // ------------------------------------------------------------------
        // Serialization callbacks
        // ------------------------------------------------------------------

        // Written field by field, not as one memcpy of the struct: State now holds a
        // vector, whose bytes are a heap pointer, not the data. Blitting the struct
        // would write a pointer into the save and read it back as garbage.
        void SaveCallback(SKSE::SerializationInterface* a_intf) {
            if (!a_intf->OpenRecord(kRecState, kVersion)) {
                logger::error("Could not open the save record — state not written");
                return;
            }

            a_intf->WriteRecordData(g_state.reincarnated);
            a_intf->WriteRecordData(g_state.power);
            a_intf->WriteRecordData(g_state.skills);
            a_intf->WriteRecordData(g_state.storageChest);

            const auto count = static_cast<std::uint32_t>(g_state.grantedMilestones.size());
            a_intf->WriteRecordData(count);
            for (const auto key : g_state.grantedMilestones) {
                a_intf->WriteRecordData(key);
            }

            const auto nodes = static_cast<std::uint32_t>(g_state.unlockedNodes.size());
            a_intf->WriteRecordData(nodes);
            for (const auto key : g_state.unlockedNodes) {
                a_intf->WriteRecordData(key);
            }

            a_intf->WriteRecordData(g_state.systemPoints);

            a_intf->WriteRecordData(g_state.shattered);  // v7

            const auto ranks = static_cast<std::uint32_t>(g_state.nodeRanks.size());  // v8
            a_intf->WriteRecordData(ranks);
            for (const auto& [key, rank] : g_state.nodeRanks) {
                a_intf->WriteRecordData(key);
                a_intf->WriteRecordData(rank);
            }

            a_intf->WriteRecordData(g_state.dormant);  // v9

            a_intf->WriteRecordData(g_state.grantTier);  // v10
            a_intf->WriteRecordData(g_state.treeTier);
            a_intf->WriteRecordData(g_state.custom);

            a_intf->WriteRecordData(g_state.questKey);  // v11
            a_intf->WriteRecordData(g_state.questProgress);

            a_intf->WriteRecordData(g_state.questTarget);  // v12
            a_intf->WriteRecordData(g_state.questReward);
            a_intf->WriteRecordData(g_state.questNextDue);

            a_intf->WriteRecordData(g_state.questsGiven);  // v13

            // v14: the pre-blessing baseline. The skill count is written first so the
            // reader never has to know how many skills the game had when this was saved.
            a_intf->WriteRecordData(g_state.preLevel);
            const auto preCount = static_cast<std::uint32_t>(g_state.preSkills.size());
            a_intf->WriteRecordData(preCount);
            for (float v : g_state.preSkills) {
                a_intf->WriteRecordData(v);
            }
            a_intf->WriteRecordData(g_state.preHealth);
            a_intf->WriteRecordData(g_state.preMagicka);
            a_intf->WriteRecordData(g_state.preStamina);

            // v15: what the character has hunted and made. Count first, as with the
            // baseline above, so the reader never needs to know the quarry table.
            const auto killTypes = static_cast<std::uint32_t>(g_state.killCounts.size());
            a_intf->WriteRecordData(killTypes);
            for (const auto& [key, count] : g_state.killCounts) {
                a_intf->WriteRecordData(key);
                a_intf->WriteRecordData(count);
            }
            a_intf->WriteRecordData(g_state.professionActions);

            // v16: the price scale this character bought at, and whether the old level
            // grant has already been undone for them.
            a_intf->WriteRecordData(g_state.nodeCostScale);
            a_intf->WriteRecordData(g_state.levelGrantRetired);

            Enchantments::SaveCooldowns(a_intf);  // v17

            logger::info(
                "State saved (reincarnated={}, milestones={}, nodes={}, sp={}, shattered={}, "
                "dormant={}, custom={}, grant={}, tree={})",
                g_state.reincarnated, count, nodes, g_state.systemPoints, g_state.shattered,
                g_state.dormant, g_state.custom, PowerName(g_state.grantTier),
                PowerName(g_state.treeTier));
        }

        void LoadCallback(SKSE::SerializationInterface* a_intf) {
            std::uint32_t type = 0;
            std::uint32_t version = 0;
            std::uint32_t length = 0;

            while (a_intf->GetNextRecordInfo(type, version, length)) {
                if (type != kRecState) {
                    continue;
                }
                // Older layouts stay readable (each version only appended fields);
                // anything unknown is skipped rather than misread. The player then
                // loses the System's memory, not their character.
                if (version < 3 || version > kVersion) {
                    logger::warn("Save holds state version {} but we speak {} — ignoring it",
                                 version, kVersion);
                    continue;
                }

                a_intf->ReadRecordData(g_state.reincarnated);
                a_intf->ReadRecordData(g_state.power);
                a_intf->ReadRecordData(g_state.skills);

                if (version >= 4) {
                    a_intf->ReadRecordData(g_state.storageChest);
                    // A created reference keeps its FormID inside one save, but SKSE
                    // may still remap across load-order changes — resolve, don't assume.
                    RE::FormID resolved = 0;
                    if (g_state.storageChest != 0 &&
                        a_intf->ResolveFormID(g_state.storageChest, resolved)) {
                        g_state.storageChest = resolved;
                    }
                }

                std::uint32_t count = 0;
                a_intf->ReadRecordData(count);
                g_state.grantedMilestones.clear();
                g_state.grantedMilestones.reserve(count);
                for (std::uint32_t i = 0; i < count; ++i) {
                    std::uint32_t key = 0;
                    a_intf->ReadRecordData(key);
                    g_state.grantedMilestones.push_back(key);
                }

                g_state.unlockedNodes.clear();
                if (version >= 5) {
                    std::uint32_t nodes = 0;
                    a_intf->ReadRecordData(nodes);
                    g_state.unlockedNodes.reserve(nodes);
                    for (std::uint32_t i = 0; i < nodes; ++i) {
                        std::uint32_t key = 0;
                        a_intf->ReadRecordData(key);
                        g_state.unlockedNodes.push_back(key);
                    }
                }

                g_state.systemPoints = 0;
                if (version >= 6) {
                    a_intf->ReadRecordData(g_state.systemPoints);
                }

                g_state.shattered = false;
                if (version >= 7) {
                    a_intf->ReadRecordData(g_state.shattered);
                }

                g_state.nodeRanks.clear();
                if (version >= 8) {
                    std::uint32_t ranks = 0;
                    a_intf->ReadRecordData(ranks);
                    g_state.nodeRanks.reserve(ranks);
                    for (std::uint32_t i = 0; i < ranks; ++i) {
                        std::uint32_t key = 0;
                        std::int32_t  rank = 0;
                        a_intf->ReadRecordData(key);
                        a_intf->ReadRecordData(rank);
                        g_state.nodeRanks.emplace_back(key, rank);
                    }
                }

                g_state.dormant = false;
                if (version >= 9) {
                    a_intf->ReadRecordData(g_state.dormant);
                }

                g_state.custom = false;
                if (version >= 10) {
                    a_intf->ReadRecordData(g_state.grantTier);
                    a_intf->ReadRecordData(g_state.treeTier);
                    a_intf->ReadRecordData(g_state.custom);
                } else {
                    // Before the axes were split, the tier drove all three: the tree
                    // opened to `power`, and the flat grant was `power` unless shattered.
                    // Reproduce that so an existing save behaves exactly as before.
                    g_state.treeTier = g_state.power;
                    g_state.grantTier = g_state.shattered ? PowerLevel::Normal : g_state.power;
                }

                // v11: the standing System objective. An older save has none, and
                // Quests::EnsureObjective (run on load) rolls the first one — so an
                // existing character picks up the feature without a reboot.
                g_state.questKey = 0;
                g_state.questProgress = 0;
                if (version >= 11) {
                    a_intf->ReadRecordData(g_state.questKey);
                    a_intf->ReadRecordData(g_state.questProgress);
                }

                // v12: the objective's own target and payout, and the clock for the next
                // one. A v11 save carries an objective whose numbers were read live from
                // the quarry table; leaving them at 0 makes Quests treat it as unsized and
                // re-size it once, which is exactly what should happen when the table's
                // numbers have just become level-dependent.
                g_state.questTarget = 0;
                g_state.questReward = 0;
                g_state.questNextDue = 0.0f;
                if (version >= 12) {
                    a_intf->ReadRecordData(g_state.questTarget);
                    a_intf->ReadRecordData(g_state.questReward);
                    a_intf->ReadRecordData(g_state.questNextDue);
                }

                // v13: how many objectives this character has been given. An older save
                // that already carries one counts as having had it — otherwise the next
                // load would treat a veteran as a beginner and hand out the starter hunt.
                g_state.questsGiven = 0;
                if (version >= 13) {
                    a_intf->ReadRecordData(g_state.questsGiven);
                } else if (g_state.questKey != 0) {
                    g_state.questsGiven = 1;
                }

                // v14: the pre-blessing baseline. An older save has none and never will —
                // the moment it was taken is long past for that character, so REBOOT tells
                // them it cannot hand the body back rather than guessing at one.
                g_state.preLevel = 0;
                g_state.preSkills.clear();
                g_state.preHealth = 0.0f;
                g_state.preMagicka = 0.0f;
                g_state.preStamina = 0.0f;
                if (version >= 14) {
                    a_intf->ReadRecordData(g_state.preLevel);
                    std::uint32_t preCount = 0;
                    a_intf->ReadRecordData(preCount);
                    // Bounded before it is used as a length: this is a number read out of
                    // a file, and a corrupt one must not turn into an allocation.
                    if (preCount > 64) {
                        logger::error("Co-save: baseline claims {} skills — ignoring it",
                                      preCount);
                        preCount = 0;
                    }
                    for (std::uint32_t i = 0; i < preCount; ++i) {
                        float v = 0.0f;
                        a_intf->ReadRecordData(v);
                        g_state.preSkills.push_back(v);
                    }
                    a_intf->ReadRecordData(g_state.preHealth);
                    a_intf->ReadRecordData(g_state.preMagicka);
                    a_intf->ReadRecordData(g_state.preStamina);
                }

                // A save from before v15 simply has not been counting: an empty tally is
                // the truthful answer, not a loss.
                g_state.killCounts.clear();
                g_state.professionActions = 0;
                if (version >= 15) {
                    std::uint32_t killTypes = 0;
                    a_intf->ReadRecordData(killTypes);
                    // Bounded before it is used as a length, like the baseline above: this
                    // is a number out of a file, and a corrupt one must not allocate.
                    if (killTypes > 256) {
                        logger::error("Co-save: kill tally claims {} types — ignoring it",
                                      killTypes);
                        killTypes = 0;
                    }
                    for (std::uint32_t i = 0; i < killTypes; ++i) {
                        std::uint32_t key = 0;
                        std::int32_t  count = 0;
                        a_intf->ReadRecordData(key);
                        a_intf->ReadRecordData(count);
                        if (count > 0) {
                            g_state.killCounts[key] = count;
                        }
                    }
                    a_intf->ReadRecordData(g_state.professionActions);
                }

                // v16: an older save bought its nodes at 1.0 — that is what it paid, and
                // that is what a respec has to give back. A character from before this
                // build still holds a granted level, so the migration has not run.
                g_state.nodeCostScale = 1.0f;
                g_state.levelGrantRetired = false;
                if (version >= 16) {
                    a_intf->ReadRecordData(g_state.nodeCostScale);
                    a_intf->ReadRecordData(g_state.levelGrantRetired);
                    if (!(g_state.nodeCostScale > 0.0f)) {
                        // A corrupt or zeroed scale would make the tree free. Read out of
                        // a file, so bounded before it is used.
                        logger::error("Co-save: node price scale read as {} — using 1.0",
                                      g_state.nodeCostScale);
                        g_state.nodeCostScale = 1.0f;
                    }
                }
                Enchantments::ClearCooldowns();   // a v16 save has none
                if (version >= 17) {
                    Enchantments::LoadCooldowns(a_intf);
                }
                g_recordVersion = version;
            }

            logger::info(
                "State loaded (reincarnated={}, milestones={}, nodes={}, sp={}, shattered={}, "
                "dormant={}, custom={}, grant={}, tree={}, chest={:#x}, record=v{})",
                g_state.reincarnated, g_state.grantedMilestones.size(),
                g_state.unlockedNodes.size(), g_state.systemPoints, g_state.shattered,
                g_state.dormant, g_state.custom, PowerName(g_state.grantTier),
                PowerName(g_state.treeTier), g_state.storageChest, g_recordVersion);
        }

        void RevertCallback(SKSE::SerializationInterface*) {
            g_state = State{};
            g_recordVersion = 0;
            g_stateLost = false;
            Enchantments::ClearCooldowns();
            Readiness::Reset();
            logger::info("State reverted to defaults (new game / pre-load)");
        }

        // --- Debug: getting System Points without earning them -------------------
        // Points come from milestones and nowhere else, so anything that costs them — a
        // skill tree node, a shop card, a bug report about either — could otherwise only
        // be reached by playing up to it. Two ways in, because they fail in different
        // places: the console cannot be opened while one of our panels is capturing
        // input, and the hotkey needs an ini edit before it exists.

        // Main thread only. Negative amounts are allowed on purpose — testing "not enough
        // points" is as much a case as testing a purchase — but the balance never goes
        // below zero, which no legitimate path can produce either.
        void GrantDebugPoints(std::int32_t a_amount) {
            g_state.systemPoints = std::max(0, g_state.systemPoints + a_amount);
            RE::SendHUDMessage::ShowHUDMessage(
                LF("debug.pointsGranted", "[ SYSTEM ] System Points: {}", g_state.systemPoints)
                    .c_str());
            if (auto* console = RE::ConsoleLog::GetSingleton()) {
                console->Print("[ SYSTEM ] %+d System Points -> %d", a_amount,
                               g_state.systemPoints);
            }
            logger::info("Debug: granted {} System Point(s) -> {}", a_amount,
                         g_state.systemPoints);
        }

        // `IsekaiPoints [n]` in the console, n defaulting to 100.
        bool ExecuteDebugPoints(const RE::SCRIPT_PARAMETER* a_paramInfo,
                                RE::SCRIPT_FUNCTION::ScriptData* a_scriptData,
                                RE::TESObjectREFR* a_thisObj, RE::TESObjectREFR* a_containingObj,
                                RE::Script* a_scriptObj, RE::ScriptLocals* a_locals, double&,
                                std::uint32_t& a_opcodeOffsetPtr) {
            std::int32_t amount = 100;  // left alone when the argument is omitted
            RE::Script::ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffsetPtr, a_thisObj,
                                        a_containingObj, a_scriptObj, a_locals, &amount);
            GrantDebugPoints(amount);
            return true;
        }

        // Skyrim's console command table is fixed at build time — there is no slot to add
        // to, so a new command means taking over an existing one. The candidates below are
        // developer leftovers with no gameplay use; the first that resolves is taken, and
        // the log says which, so a collision with another plugin doing the same thing is
        // visible rather than mysterious.
        void InstallConsoleCommand() {
            for (const char* victim : { "TestSeenData", "DumpNiUpdates", "ShowSceneGraph" }) {
                auto* cmd = RE::SCRIPT_FUNCTION::LocateConsoleCommand(victim);
                if (!cmd) {
                    continue;
                }
                // Static: the table keeps the pointer, so this must outlive the call.
                static RE::SCRIPT_PARAMETER params[] = {
                    { "Amount", RE::SCRIPT_PARAM_TYPE::kInt, /*optional=*/true }
                };
                cmd->functionName = "IsekaiPoints";
                cmd->shortName = "isp";
                cmd->helpString = "IsekaiPoints [n] - grant n System Points (default 100)";
                cmd->referenceFunction = false;
                cmd->SetParameters(params);
                cmd->executeFunction = ExecuteDebugPoints;
                cmd->conditionFunction = nullptr;
                logger::info("Console: 'IsekaiPoints [n]' installed (over '{}')", victim);
                return;
            }
            logger::warn("Console: no command left to take over — 'IsekaiPoints' is unavailable");
        }

        // The same grant on a key, for when a panel of ours owns the screen: the console
        // cannot be opened then, but hotkeys still arrive (the input sink dispatches them
        // before it checks whether a panel is capturing). Off unless the ini names a key.
        void BindDebugPointsKey(bool a_log) {
            const auto key = Config::DebugPointsKey();
            if (key == 0) {
                return;
            }
            constexpr std::int32_t kGrant = 100;
            UI::RegisterHotkey(key, []() { GrantDebugPoints(kGrant); });
            if (a_log) {
                logger::info("Debug: hotkey {} grants {} System Points", Config::KeyName(key),
                             kGrant);
            }
        }

        // Every hotkey the mod owns, bound from the current Config. The table is emptied
        // first so a key the player switched off (set to 0) or moved does not stay armed
        // under its old code. Runs at load and again from ReloadSettings.
        // True when the armed table differs from the one logged last.
        bool BindAllHotkeys(bool a_log) {
            UI::ClearHotkeys();
            Progression::BindHotkeys(a_log);
            SelfTest::BindHotkeys(a_log);       // diagnostic hotkey, off unless the ini sets one
            UI::BindThreatLabelHotkeys(a_log);  // the on/off key for the floating verdicts
            BindDebugPointsKey(a_log);          // the grant on a key, off unless the ini sets one
            return UI::LogHotkeys();       // the table the input handler actually consults
        }

        // A loaded save with no state record is either a character the System never met
        // or one whose co-save did not come back (missing .skse next to the .ess, a copy
        // or cloud sync that dropped it, a record from a newer build). The System's
        // abilities and the storage chest ride in the .ess itself, so a character with
        // either was bound.
        void CheckCoSave() {
            if (g_recordVersion != 0) {
                return;
            }
            if (!Passives::PlayerCarriesAbility() && !Storage::AnyChestInWorld()) {
                logger::info("Co-save: no Isekai Hero record in this save — a character the "
                             "System has not met yet");
                return;
            }
            g_stateLost = true;
            Voice::Say(Voice::Line::CoSaveLost, 2000);
            logger::error("Co-save: no Isekai Hero record, but the character carries System "
                          "abilities — the .skse co-save is missing or was not read. Automatic "
                          "reincarnation and storage clean-up are held; the System key still "
                          "starts over");
            SystemMsg(L("cosave.lost",
                        "Isekai Hero: this save's System data is missing (its .skse file). "
                        "Restore it and load again."));
        }

        // ------------------------------------------------------------------
        // SKSE lifecycle
        // ------------------------------------------------------------------

        void OnSKSEMessage(SKSE::MessagingInterface::Message* a_msg) {
            switch (a_msg->type) {
            // No kPostPostLoad: the in-headset layer is Magelight UI now (spec 8).
            case SKSE::MessagingInterface::kDataLoaded:
                Config::Load();
                Loc::Load();  // after Config: it reads Config::Language()
                Plugin::DumpForms();
                Passives::Install();
                Sounds::Install();
                Voice::Install();       // the System's spoken lines
                Enchantments::Resolve();
                Storage::Install();
                Shop::Install();         // reads the shop's optional goods from other mods
                CraftHooks::Install();  // zero-transfer crafting (validation build for now)
                ModAPI::Install();      // the export other plugins resolve by name
                FrameTick::Install();   // main-thread clock: quests and the mod API publish
                Enchantments::InstallClock();   // play-seconds clock for phoenix cooldowns
                UI::InstallInput();     // hotkeys, menu guard
                UI::Magelight::Install();  // system and hud views; no-op without Magelight UI
                UI::Screens::Install();    // what every fresh page gets first: loc table, UiScale
                UI::Hud::Install();        // toasts, flourish, threat labels on the frame tick
                SkyrimNet::Install();   // optional AI-NPC context; no-op without SkyrimNet
                Progression::Install();
                Quests::Install();      // watches kills for the standing objective
                Enchantments::Install();  // stormchain, system breach, phoenix rescue, armor reactions
                EnchantVfx::Install();    // voidstep landing: a sink on the player's graph, kept on the frame tick
                Professions::Install();  // harvesting and crafting feed the System
                GuildBridge::Install();  // Adventurers Guild work, when that mod is there
                InstallConsoleCommand();  // IsekaiPoints [n]
                BindAllHotkeys(/*a_log=*/true);  // every hotkey, from the ini just read

                if (auto* ui = RE::UI::GetSingleton()) {
                    ui->AddEventSink<RE::MenuOpenCloseEvent>(MenuWatcher::GetSingleton());
                    logger::info("Menu watcher installed — reincarnation trigger armed");
                }
                if (auto* levels = RE::LevelIncrease::GetEventSource()) {
                    levels->AddEventSink(
                        static_cast<RE::BSTEventSink<RE::LevelIncrease::Event>*>(
                            MenuWatcher::GetSingleton()));
                    logger::info("Level watcher installed — dormant awakening armed");
                }
                break;

            // Both fire after the co-save has been read back, so grantedMilestones is
            // populated and the catch-up knows what it already owes.
            case SKSE::MessagingInterface::kPostLoadGame:
            case SKSE::MessagingInterface::kNewGame:
                // First: the old session's voice state must not gate or drop this one's
                // lines (the lost co-save line just below, a dormant awakening on load).
                Voice::ResetSession();
                UI::ResetLethalWarnings();
                if (a_msg->type == SKSE::MessagingInterface::kPostLoadGame) {
                    CheckCoSave();
                }
                // The loaded save has its own state: a decision or screen from before the
                // load must not answer into it.
                UI::Screens::OnGameLoaded();
                Progression::CatchUpOnLoad();
                // A dormant blessing that came due while the mod was off (or whose
                // threshold the ini has just lowered) is settled on load.
                CheckDormantAwakening();
                // Before anything reads the unlocked list: drop nodes this build no longer
                // has and hand their cost back, so a save that bought one is not left
                // holding points spent on nothing.
                SkillTree::RetireRemovedNodes();
                // Knowledge unlocks and the shout-cooldown value are re-derived from
                // the unlocked node list, same reasoning as the ability magnitudes.
                SkillTree::ApplyOnLoad();
                // Ability magnitudes live in the plugin, not the save, so they come back
                // as whatever the ESP says (zero) on every load. Rebuild them from the
                // milestones the save *does* remember. Not on a lost co-save: with no
                // milestones it would strip the abilities, the one sign left that this
                // character was bound — and a save made after that would look brand new.
                if (!g_stateLost) {
                    Passives::Refresh();
                }
                // One-shot: undo the character level earlier builds granted and kept
                // re-asserting. After this the mod never touches the level again.
                RetireLevelGrant();
                // Chests stocked by earlier builds still hold the Creation Club
                // ingredients that made the crafting shuttle stutter — clean them out.
                Storage::PruneForeignStock();
                // NOTE: no top-up here any more. It used to add every material type the
                // chest was missing on each load — which, now that the chest starts
                // empty, would quietly refill it for free and defeat buying materials
                // with System Points. Older saves keep what they already hold.
                // Sweep out orphaned chest husks earlier rebuilds left behind (save bloat).
                Storage::PruneOrphanChests();
                // Backfill the codex token for saves reincarnated before it existed.
                Storage::GrantCodexIfMissing();
                // Hand out a standing objective — including to characters from before
                // System Quests existed, whose save simply carries none.
                Quests::EnsureObjective();
                // Last, once everything above has settled: write the diagnostic report.
                // It runs on a task, so it does not sit inside the engine's post-load pass.
                SelfTest::RunOnLoad();
                break;

            default:
                break;
            }
        }
    }

    void TriggerReincarnation() {
        if (g_state.reincarnated) {
            return;
        }
        // No cell heuristic here, unlike TryTrigger: a player who presses the key has
        // told us they are where they want the System to find them, which is the whole
        // point of AutoStart = 0. Readiness is still checked — a boot sequence during
        // character creation would be no more welcome for having been asked for.
        if (!Readiness::IsPlayerReady()) {
            logger::info("Reincarnation requested by hotkey, but the player is not ready yet: {}",
                         Readiness::Name(Readiness::Check()));
            return;
        }
        BeginReincarnation();
    }

    std::string CoSaveStatus() {
        if (g_recordVersion != 0) {
            return "read (v" + std::to_string(g_recordVersion) + ")";
        }
        return g_stateLost ? "LOST: no record, but System abilities or a storage chest in the save"
                           : "none (a character the System has not met yet)";
    }

    bool CoSaveLost() {
        return g_stateLost;
    }

    std::string PowerName(PowerLevel a_power) {
        switch (a_power) {
        case PowerLevel::Hero:
            return "HERO";
        case PowerLevel::Ascended:
            return "ASCENDED";
        default:
            return "NORMAL";
        }
    }

    void CheckDormantAwakening() {
        if (!g_state.dormant || !g_state.reincarnated) {
            return;
        }
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            return;
        }
        const auto earned = EarnedTier(player->GetLevel());
        if (static_cast<int>(earned) <= static_cast<int>(g_state.power)) {
            return;
        }
        // Never awaken over a live panel — the reincarnation dialog owns a callback
        // that a replacement would throw away, leaving the rebirth half-finished. The
        // menu-close watcher brings us straight back here.
        if (UI::IsSystemScreenOpen()) {
            return;
        }
        AwakenTo(earned);
    }

    // Put the character's SKILLS and BODY back to the baseline captured at the first grant,
    // if there is one. Reports what it did so REBOOT can say it plainly rather than
    // promising a clean slate it cannot deliver.
    //
    // The character level is deliberately NOT restored. The baseline holds the level the
    // character had when the System first bound itself, and since the blessing stopped
    // granting one that number is simply what they had earned by then — writing it back
    // would confiscate every level lived since. The one-shot migration is the only thing
    // left that touches the character level.
    bool RestoreBaseline() {
        if (g_state.preSkills.empty()) {
            return false;
        }
        auto* player = RE::PlayerCharacter::GetSingleton();
        auto* av = player ? player->AsActorValueOwner() : nullptr;
        if (!av) {
            return false;
        }
        std::size_t i = 0;
        for (int a = static_cast<int>(RE::ActorValue::kOneHanded);
             a <= static_cast<int>(RE::ActorValue::kEnchanting) && i < g_state.preSkills.size();
             ++a, ++i) {
            av->SetBaseActorValue(static_cast<RE::ActorValue>(a), g_state.preSkills[i]);
        }
        av->SetBaseActorValue(RE::ActorValue::kHealth, g_state.preHealth);
        av->SetBaseActorValue(RE::ActorValue::kMagicka, g_state.preMagicka);
        av->SetBaseActorValue(RE::ActorValue::kStamina, g_state.preStamina);
        logger::info("Baseline restored: {} skills and H/M/S {}/{}/{} (character level left "
                     "as it is)",
                     g_state.preSkills.size(), g_state.preHealth, g_state.preMagicka,
                     g_state.preStamina);
        return true;
    }

    void RebootSystem() {
        // Just re-run the blessing selection. ShowPowerSelection overwrites the blessing
        // fields (power / shattered / dormant) from the new choice and re-applies, while
        // leaving reincarnated, milestones and System Points untouched — so nothing earned
        // is lost and the milestone catch-up cannot double-grant. No need to reset the
        // one-shot flag: we deliberately bypass the boot trigger and open the menu
        // directly.
        //
        // Since v14 it also hands the body back. A FULL blessing used to be permanent in
        // practice — the skills and attributes it granted stayed whatever the blessing
        // made them, so "reboot to a Shattered run" left an ASCENDED physique behind and
        // the choice meant very little. The baseline captured at the first grant is
        // restored first, so the new blessing applies to the mortal the character actually
        // was.
        //
        // The skill tree is refunded rather than kept. Re-applying the blessing re-reads
        // NodeCostScale into the snapshot that State::nodeCostScale exists to freeze, so a
        // tree still standing from the old prices would be respec-able at the new ones —
        // free points if the scale went up, stolen points if it went down. Refunding
        // BEFORE anything re-snapshots gives every node back at exactly what it cost, and
        // the new scale then applies to an empty tree. The points are kept; only their
        // allocation is undone.
        const bool restored = RestoreBaseline();
        const bool refunded = SkillTree::Respec();
        logger::info("System reboot — re-opening blessing choice (earned progress kept, "
                     "baseline {}, skill tree {})",
                     restored ? "restored" : "not available",
                     refunded ? "refunded" : "nothing to refund");
        Voice::Say(Voice::Line::Reboot);
        ShowPowerSelection();
    }

    std::uint16_t AwakeningLevelFor(PowerLevel a_tier) {
        if (!g_state.dormant) {
            return 0;
        }
        switch (a_tier) {
        case PowerLevel::Hero:
            return Config::DormantHeroLevel();
        case PowerLevel::Ascended:
            return Config::DormantAscendedLevel();
        default:  // NORMAL is where everyone starts — nothing to wait for
            return 0;
        }
    }

    std::uint16_t NextAwakeningLevel() {
        switch (g_state.power) {
        case PowerLevel::Normal:
            return AwakeningLevelFor(PowerLevel::Hero);
        case PowerLevel::Hero:
            return AwakeningLevelFor(PowerLevel::Ascended);
        default:  // Ascended — the ladder is done
            return 0;
        }
    }

    void DelayedMainThread(std::uint32_t a_ms, std::function<void()> a_fn) {
        std::thread([a_ms, fn = std::move(a_fn)]() mutable {
            std::this_thread::sleep_for(std::chrono::milliseconds(a_ms));
            if (auto* task = SKSE::GetTaskInterface()) {
                task->AddTask([fn = std::move(fn)]() { fn(); });
            }
        }).detach();
    }

    void WhenGameFree(std::function<void()> a_fn) {
        // A reward window opened over a game menu or a scripted scene (the Greybeards'
        // call after the first dragon soul) took the input without being drawn, and the
        // game looked frozen. Readiness covers pause, loading, chargen and locked controls.
        auto* ui = RE::UI::GetSingleton();
        if (UI::IsSystemScreenOpen() || !Readiness::IsPlayerReady() ||
            (ui && ui->IsMenuOpen(RE::DialogueMenu::MENU_NAME))) {
            DelayedMainThread(1000, [fn = std::move(a_fn)]() mutable { WhenGameFree(std::move(fn)); });
            return;
        }
        a_fn();
    }

    State& GetState() {
        return g_state;
    }

    float RewardScale() {
        switch (g_state.power) {
        case PowerLevel::Hero:
            return 2.0f;
        case PowerLevel::Ascended:
            return 4.0f;
        default:  // Normal is the baseline the table is written against
            return 1.0f;
        }
    }

    std::int32_t MilestonePerkPoints() {
        // The same amount the blessing itself paid: the choice made at the start keeps
        // paying out at every endpoint. NORMAL took no blessing, so it earns no perk
        // points here either — it grows through passives alone.
        return BlessingFor(g_state.power).perkPoints;
    }

    void GrantPerkPoints(std::int32_t a_points) {
        if (a_points <= 0) {
            return;
        }
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            return;
        }
        auto& stats = player->GetGameStatsData();
        // Unsigned read: the declared int8 turns 200+ points into negative numbers.
        const auto held = static_cast<std::int32_t>(static_cast<std::uint8_t>(stats.perkCount));
        const auto total = std::min(held + a_points, kMaxPerkPoints);
        stats.perkCount = static_cast<std::int8_t>(static_cast<std::uint8_t>(total));
    }

    void GrantSystemPoints(std::int32_t a_points) {
        if (a_points > 0) {
            g_state.systemPoints += a_points;
        }
    }

    std::int32_t MilestoneSystemPoints(bool a_endpoint) {
        const auto base = a_endpoint ? 5.0f : 1.0f;
        return static_cast<std::int32_t>(std::lround(base * RewardScale()));
    }

    void GrantDragonSouls(std::int32_t a_souls) {
        if (a_souls <= 0) {
            return;
        }
        // The unspent soul pool is just an actor value — no special API, and no cap
        // to fight, unlike perk points.
        auto* player = RE::PlayerCharacter::GetSingleton();
        auto* avOwner = player ? player->AsActorValueOwner() : nullptr;
        if (!avOwner) {
            return;
        }
        const float have = avOwner->GetBaseActorValue(RE::ActorValue::kDragonSouls);
        avOwner->SetBaseActorValue(RE::ActorValue::kDragonSouls,
                                   have + static_cast<float>(a_souls));
    }

    void Install() {
        auto* serial = SKSE::GetSerializationInterface();
        serial->SetUniqueID(kSerID);
        serial->SetSaveCallback(SaveCallback);
        serial->SetLoadCallback(LoadCallback);
        serial->SetRevertCallback(RevertCallback);

        if (auto* messaging = SKSE::GetMessagingInterface()) {
            messaging->RegisterListener(OnSKSEMessage);
        }

        logger::info("Isekai System installed (serialization + trigger)");
    }
}
