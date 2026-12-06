#include "EnchantVfx.h"

#include "EnchantLogic.h"
#include "Plugin.h"

namespace Isekai::EnchantVfx {

    namespace {
        constexpr RE::FormID kStormArcFX = 0xDEE;   // RFCT IsekaiFXStormArc (art 0xDEC, Face Target)

        // Looked up on first use: that is in game, after kDataLoaded. Logs a miss once.
        RE::BGSReferenceEffect* Effect(RE::FormID a_localID) {
            auto* fx = Plugin::LookupOurForm<RE::BGSReferenceEffect>(a_localID);
            if (!fx || !fx->data.artObject) {
                logger::error("EnchantVfx: RFCT {:#05x} or its art not found in {}", a_localID, Plugin::kFileName);
                return nullptr;
            }
            return fx;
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
