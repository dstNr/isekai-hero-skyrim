#include "EnchantVfx.h"

#include "EnchantLogic.h"
#include "Enchantments.h"
#include "FrameTick.h"
#include "Plugin.h"
#include "TickThrottle.h"

#include <chrono>
#include <string_view>

namespace Isekai::EnchantVfx {

    namespace {
        namespace Logic = Enchant::Logic;

        constexpr RE::FormID kStormArcFX = 0xDEE;   // RFCT IsekaiFXStormArc (art 0xDEC, Face Target)
        // ARTO (MagicHitEffect), meshes/isekai/effects/<name>.nif
        constexpr RE::FormID kBulwarkReactArt = 0xDEF;    // bulwark_react
        constexpr RE::FormID kThornReactArt = 0xDF0;      // thorn_react, +Z toward the attacker
        constexpr RE::FormID kPhoenixRescueArt = 0xDF1;   // phoenix_rescue
        constexpr RE::FormID kVoidLandArt = 0xDF2;        // void_land
        // The armor enchantments' MGEFs on the wearer (the ones carrying the idle art)
        constexpr RE::FormID kBulwarkEffect = 0xDA6;
        constexpr RE::FormID kThornEffect = 0xDA7;
        constexpr RE::FormID kVoidstepEffect = 0xDAA;

        // The player's landing, as the animation graph reports it. Read offline (no game for this step): in vanilla
        // meshes\animationdatasinglefile.txt the landing clip MT_JumpLand raises JumpLandEnd at 0.07 s, while
        // JumpLand / JumpLandDirectional appear only as the fall loops' fail-safe triggers at 5.2 s (the engine
        // sends them into the graph on a real landing). Unconfirmed in game: if no ring shows, try "JumpDown".
        constexpr std::string_view kLandingTag = "JumpLandEnd";

        // Looked up on first use: that is in game, after kDataLoaded. Logs a miss once.
        RE::BGSReferenceEffect* Effect(RE::FormID a_localID) {
            auto* fx = Plugin::LookupOurForm<RE::BGSReferenceEffect>(a_localID);
            if (!fx || !fx->data.artObject) {
                logger::error("EnchantVfx: RFCT {:#05x} or its art not found in {}", a_localID, Plugin::kFileName);
                return nullptr;
            }
            return fx;
        }

        template <class T>
        T* Ours(RE::FormID a_localID, const char* a_what) {
            auto* form = Plugin::LookupOurForm<T>(a_localID);
            if (!form) {
                logger::error("EnchantVfx: {} {:#05x} not found in {}", a_what, a_localID, Plugin::kFileName);
            }
            return form;
        }

        // Art may go on it: there, enabled, alive and drawn.
        bool CanShow(RE::Actor* a_actor) {
            return a_actor && !a_actor->IsDeleted() && !a_actor->IsDisabled() && !a_actor->IsDead() &&
                   a_actor->Is3DLoaded();
        }

        // A finite duration, so the art never outlives its moment; a facing actor turns the art's +Z toward it.
        void Play(RE::Actor* a_on, RE::BGSArtObject* a_art, float a_seconds, RE::Actor* a_facing = nullptr) {
            if (a_art && CanShow(a_on)) {
                a_on->ApplyArtObject(a_art, a_seconds, a_facing, a_facing != nullptr);
            }
        }

        // A spell, scroll, enchantment or potion is magic, hostile when it carries a hostile effect; anything
        // else (a weapon, a bash, no source) counts as a weapon hit.
        Logic::HitSource SourceOf(RE::FormID a_source) {
            const auto* form = a_source ? RE::TESForm::LookupByID(a_source) : nullptr;
            const auto* magic = form ? form->As<RE::MagicItem>() : nullptr;
            if (!magic) {
                return Logic::HitSource::kWeapon;
            }
            return magic->IsHostile() ? Logic::HitSource::kHostileMagic : Logic::HitSource::kBeneficialMagic;
        }

        Logic::ReactionThrottle g_throttle;   // main thread only

        double Now() {
            return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        }

        class LandingWatcher : public RE::BSTEventSink<RE::BSAnimationGraphEvent> {
        public:
            static LandingWatcher* GetSingleton() {
                static LandingWatcher singleton;
                return std::addressof(singleton);
            }

            // May run on an animation thread: only compare and queue.
            RE::BSEventNotifyControl ProcessEvent(const RE::BSAnimationGraphEvent* a_event,
                                                  RE::BSTEventSource<RE::BSAnimationGraphEvent>*) override {
                if (a_event && a_event->holder && a_event->holder->IsPlayerRef() && a_event->tag == kLandingTag) {
                    Enchantments::OnMainThread("Voidstep landing",
                                               []() { OnLanding(RE::PlayerCharacter::GetSingleton()); });
                }
                return RE::BSEventNotifyControl::kContinue;
            }
        };

        // Once a second: a load, a new game or a race change gives the player a new graph without our sink.
        // AddAnimationGraphEventSink adds nothing (and returns false) while the sink is already there.
        void WatchPlayer() {
            static TickThrottle throttle{ std::chrono::seconds(1) };
            if (!throttle.Due(std::chrono::steady_clock::now())) {
                return;
            }
            auto* player = RE::PlayerCharacter::GetSingleton();
            if (player && player->Is3DLoaded() && player->AddAnimationGraphEventSink(LandingWatcher::GetSingleton())) {
                logger::info("EnchantVfx: watching the player's landings ({})", kLandingTag);
            }
        }
    }

    void Install() { FrameTick::Add(&WatchPlayer); }

    void OnWearerHit(RE::FormID a_wearer, RE::FormID a_attacker, RE::FormID a_source) {
        static auto* const bulwark = Ours<RE::EffectSetting>(kBulwarkEffect, "MGEF");
        static auto* const thorn = Ours<RE::EffectSetting>(kThornEffect, "MGEF");
        static auto* const bulwarkArt = Ours<RE::BGSArtObject>(kBulwarkReactArt, "ARTO");
        static auto* const thornArt = Ours<RE::BGSArtObject>(kThornReactArt, "ARTO");
        if (!Logic::ReactsToHit(a_wearer, a_attacker, SourceOf(a_source))) {   // a heal, a trap, a self-hit
            return;
        }
        auto* wearer = Enchantments::LiveActor(a_wearer);
        auto* attacker = Enchantments::LiveActor(a_attacker);
        if (!CanShow(wearer) || !CanShow(attacker)) {   // nothing on a corpse: a killing blow shows no reaction
            return;
        }
        const auto id = wearer->GetFormID();
        const double now = Now();
        // The effect first, so a hit on a wearer without it uses up no throttle.
        if (Enchantments::HasEffect(wearer, bulwark) && g_throttle.Take(id, Logic::Reaction::kBulwark, now)) {
            Play(wearer, bulwarkArt, Logic::kBulwarkReactSeconds);
        }
        if (Enchantments::HasEffect(wearer, thorn) && g_throttle.Take(id, Logic::Reaction::kThorn, now)) {
            Play(wearer, thornArt, Logic::kThornReactSeconds, attacker);   // the thorns fly toward the attacker
        }
    }

    void OnRescue(RE::Actor* a_actor) {
        static auto* const art = Ours<RE::BGSArtObject>(kPhoenixRescueArt, "ARTO");
        Play(a_actor, art, Logic::kPhoenixRescueSeconds);
    }

    void OnLanding(RE::Actor* a_actor) {
        static auto* const voidstep = Ours<RE::EffectSetting>(kVoidstepEffect, "MGEF");
        static auto* const art = Ours<RE::BGSArtObject>(kVoidLandArt, "ARTO");
        if (CanShow(a_actor) && Enchantments::HasEffect(a_actor, voidstep) &&
            g_throttle.Take(a_actor->GetFormID(), Logic::Reaction::kLanding, Now())) {
            Play(a_actor, art, Logic::kVoidLandSeconds);
        }
    }

    void StormArc(RE::Actor* a_from, RE::Actor* a_to) {
        static auto* const fx = Effect(kStormArcFX);
        // Nothing on a corpse (as Breach): a killing blow, or a jump that killed its target, shows no bolt.
        if (!fx || !a_from || !a_to || a_from->IsDead() || a_to->IsDead()) {
            return;
        }
        // As VisualEffect.Play does with an RFCT: its art, turned toward the facing reference. A finite
        // duration, so the art never outlives the jump.
        a_from->ApplyArtObject(fx->data.artObject, Enchant::Logic::kStormArcSeconds, a_to,
                               fx->data.flags.any(RE::BGSReferenceEffect::Flag::kFaceTarget));
    }
}
