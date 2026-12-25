#pragma once

// Allure - Pact of the Mazken (SotN - Allure, a mod with its own Custom Skills tree) and the
// skill tree node that masters it. Optional: without that mod, or before the pact, the node is
// not in the tree. Nothing links against it, the call goes through the Papyrus VM.

namespace Isekai::AllureBridge {

    // Is the mod loaded, the pact made and the player not in beast shape? Main thread only.
    [[nodiscard]] bool Present();

    // Its skill to 100 and every perk of its tree. The mod does this itself (which perks,
    // which levels), so what it adds later comes with the next load. Safe to repeat. False
    // if the mod is absent or older than the call; the work itself runs later, in the VM.
    bool MasterAll();
}
