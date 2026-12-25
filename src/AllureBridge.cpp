#include "AllureBridge.h"

#include "Plugin.h"

namespace Isekai::AllureBridge {

    namespace {
        constexpr const char* kPlugin = "AllurePact.esp";
        constexpr RE::FormID  kPact = 0x8CC;  // the ability she has from the pact on, in both forms

        constexpr const char* kScript = "AllurePact_Core";
        constexpr const char* kFunction = "MasterAll";

        // Asked before the call: a dispatch to a function that is not there fails inside
        // the VM, after the points are gone.
        [[nodiscard]] bool HasFunction(RE::BSScript::IVirtualMachine* a_vm) {
            RE::BSTSmartPointer<RE::BSScript::ObjectTypeInfo> type;
            if (!a_vm->GetScriptObjectType(kScript, type) || !type) {
                return false;
            }
            const auto* functions = type->GetGlobalFuncIter();
            for (std::uint32_t i = 0; i < type->GetNumGlobalFuncs(); ++i) {
                if (functions[i].func && functions[i].func->GetName() == kFunction) {
                    return true;
                }
            }
            return false;
        }
    }

    bool Present() {
        auto*      player = RE::PlayerCharacter::GetSingleton();
        const auto id = Plugin::ResolveLocalID(kPact, kPlugin);
        const auto pact = id ? RE::TESForm::LookupByID<RE::SpellItem>(id) : nullptr;
        // Not as a werewolf or vampire lord: MasterAll does nothing there, and the points would be gone.
        return player && pact && player->HasSpell(pact) && player->GetRace() &&
               player->GetRace()->HasKeywordString("ActorTypeNPC");
    }

    bool MasterAll() {
        auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if (!vm || !Present()) {
            return false;
        }
        if (!HasFunction(vm)) {
            logger::warn("AllureBridge: {} has no {}, Allure - Pact of the Mazken is too old", kScript, kFunction);
            return false;
        }
        RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;  // fire-and-forget
        const bool sent = vm->DispatchStaticCall(kScript, kFunction, RE::MakeFunctionArguments(), callback);
        logger::info("AllureBridge: {}.{} {}", kScript, kFunction, sent ? "called" : "was refused by the VM");
        return sent;
    }
}
