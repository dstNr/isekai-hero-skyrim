#pragma once

// SotN - Allure (a Daedra Seducer mod with its own Custom Skills tree) and the skill tree
// node that masters it. Optional: without that mod, or as any other race, the node is not
// in the tree. Nothing links against it, the call goes through the Papyrus VM.

namespace Isekai::AllureBridge {

    // Is the mod loaded and the player one of its people? Main thread only.
    [[nodiscard]] bool Present();

    // Its skill to 100 and every perk of its tree. The mod does this itself (which perks,
    // which levels), so what it adds later comes with the next load. Safe to repeat. False
    // if the mod is absent or older than the call; the work itself runs later, in the VM.
    bool MasterAll();
}
