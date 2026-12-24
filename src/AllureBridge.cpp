#include "AllureBridge.h"

#include "Plugin.h"

namespace Isekai::AllureBridge {

    namespace {
        constexpr const char* kPlugin = "SotN-SeducerAllure.esp";
        constexpr RE::FormID  kQuest = 0x807;
        // Daedra Seducers Redux, the race mod Allure builds on: the list of its races.
        constexpr const char* kRacePlugin = "DaedraSeducerRace.esp";
        constexpr RE::FormID  kRaces = 0xF13;

        constexpr const char* kScript = "SotN_AllureCore";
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
        const auto* player = RE::PlayerCharacter::GetSingleton();
        const auto  races = Plugin::ResolveLocalID(kRaces, kRacePlugin);
        if (!player || !player->GetRace() || !races || !Plugin::ResolveLocalID(kQuest, kPlugin)) {
            return false;
        }
        const auto* list = RE::TESForm::LookupByID<RE::BGSListForm>(races);
        return list && list->HasForm(player->GetRace());
    }

    bool MasterAll() {
        auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
        if (!vm || !Present()) {
            return false;
        }
        if (!HasFunction(vm)) {
            logger::warn("AllureBridge: {} has no {}, SotN - Allure is too old", kScript, kFunction);
            return false;
        }
        RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> callback;  // fire-and-forget
        const bool sent = vm->DispatchStaticCall(kScript, kFunction, RE::MakeFunctionArguments(), callback);
        logger::info("AllureBridge: {}.{} {}", kScript, kFunction, sent ? "called" : "was refused by the VM");
        return sent;
    }
}
