<div align="center">

<img src="docs/nexus_header.png" alt="Isekai Hero — the System has chosen you" width="100%">

<br>

![Skyrim](https://img.shields.io/badge/Skyrim-SE%20%2F%20AE%20%2F%20VR%20up%20to%201.7.104-0b2942?style=flat-square)
![SKSE64](https://img.shields.io/badge/requires-SKSE64-1f4e79?style=flat-square)
![CommonLibSSE-NG](https://img.shields.io/badge/built%20with-CommonLibSSE--NG-2d82c8?style=flat-square)
![Version](https://img.shields.io/badge/version-2.0.0-59ccff?style=flat-square)
![Licence](https://img.shields.io/badge/licence-MIT-3fb950?style=flat-square)

**An Isekai / "reincarnated hero" system for Skyrim Special Edition** — a native
**SKSE C++ plugin** built on [CommonLibSSE-NG](https://github.com/alandtse/CommonLibSSE-NG),
whose interface is a set of HTML/CSS pages drawn by
[Magelight UI](https://www.nexusmods.com/skyrimspecialedition/mods/193303).

[**Nexus page**](https://www.nexusmods.com/skyrimspecialedition/mods/185548) ·
[Changelog](CHANGELOG.md) ·
[VR status](docs/VR.md) ·
[Test plan](docs/MANUAL_TESTS.md)

</div>

> ### ✨ 2.0.0: the System arms you.
>
> Four armour sets and five weapons in the System Shop, made for this mod, and new looks for
> all eight System enchantments. With 1.1.0 came the System's voice (67 lines with their own
> volume slider) and the Enchant band of the skill tree. Saves from 1.0.0 and 1.1.0 carry
> over; once saved with 2.0.0 they do not go back to 1.0.0 (co-save v17).
>
> **Since 1.0.0:** the whole System (skill tree, panels, toasts, level-up flourish, threat labels) is a set
> of HTML/CSS pages drawn by **[Magelight UI](https://www.nexusmods.com/skyrimspecialedition/mods/193303)
> 1.7.0 or newer**, which is now required. The ImGui overlay and the optional PrismaUI
> patch are gone, so the installer no longer asks how the System is drawn. The co-save
> format is unchanged, so 0.9.0 saves carry over.
>
> Still one DLL for **SE, AE and VR**, from 1.6.1170 up to 1.7.104.

---

## What it looks like

<img src="fomod/images/threat-labels.png" alt="Threat labels over two bandits" width="60%">
<sub><b>Threat labels</b> — the System's read on anything you aim at or that fights you.</sub>

| | |
|---|---|
| <img src="docs/images/blessing-choice.jpg" alt="The first blessing choice: NORMAL or TRANSMIGRATOR"><br><sub><b>Reincarnation</b> — the first choice: NORMAL or TRANSMIGRATOR.</sub> | <img src="docs/images/status.jpg" alt="The System status panel"><br><sub><b>Status</b> — rank, blessing, milestones, points, the current objective and your titles.</sub> |
| <img src="docs/images/skill-tree.jpg" alt="The System skill tree"><br><sub><b>Skill tree</b> — core, Might, Shadow and Arcana nodes beside the mastery ranks.</sub> | <img src="docs/images/shop.jpg" alt="The System shop"><br><sub><b>Shop</b> — System Points for materials, wealth, restoratives and elixirs.</sub> |

<img src="docs/images/quest-complete.jpg" alt="QUEST COMPLETE over the game world" width="60%">
<sub><b>Milestones</b> — a finished quest is announced, then pays out.</sub>

---

## Features

### Reincarnation, and the blessing you choose

Fires the first time the player is actually in the world — vanilla starts, `coc`,
Alternate Start, Skyrim Unbound all work. A paced `[ SYSTEM ]` boot sequence leads into
the blessing choice.

**Three blessings**, each of which keeps mattering for the whole playthrough:

| | NORMAL | HERO | ASCENDED |
|---|---|---|---|
| Skills | — | 50 | 100 |
| Health / Magicka / Stamina, raised *to* | — | 180 | 600 |
| Perk points | — | 10 | 255 (engine max) |
| Gold / Dragon souls / System Points | — | 2k / 3 / 5 | 25k / 20 / 10 |
| Reward scale on everything below | ×1 | ×2 | ×4 |

**A blessing grants a body, never a character level.** Skyrim's levelled lists key off the
character level, so the old level-150 grant dragged every scaling enemy to its ceiling the
moment you reincarnated — which is why the world felt impossible and then trivial. Your
skills, attributes and perks make you stronger; the world stays where it is. Every number
in that table is an ini setting, and all eight are in the MCM.

<sub>Raised *to* a target, never past it and never twice — so a DORMANT character awakening
at level 80 receives only what they are missing.</sub>

<details>
<summary><b>Full, Shattered, Dormant, Custom — and Reboot</b></summary>

<br>

HERO and ASCENDED additionally choose **Full** or **Shattered**: Full grants the flat
start above; **Shattered** keeps only the tier's reward scale and the deeper skill tree,
starting you at the NORMAL floor — the higher ceiling, earned.

A fourth choice, **Dormant**, does not pick a tier at all: you start at NORMAL and the
blessing wakes on its own — HERO at level 25, ASCENDED at level 80 (configurable,
`[Dormant]` in the ini). Nothing arrives early, nothing stays sealed for good. It is
orthogonal to the question above, so Dormant + Shattered grows only the System's reach
and never hands over a grant.

And a fifth, **Custom**, unbundles the tier: you set its three pieces independently — the
**starting gift** (flat skills/level/gold), the **reward pace** (×1/×2/×4) and the
**skill-tree depth** — each NORMAL/HERO/ASCENDED. So "the whole tree open, but a normal
start and normal rewards" is a valid build; it self-balances, because you still buy every
node with System Points earned at your chosen pace.

Changed your mind later? The System status panel has a **Reboot** button (with a confirm)
that re-opens this whole blessing choice on an existing character — keeping your
milestones, skill tree and System Points. *(Stats a previous Full blessing already granted
stay; only a new game truly starts from zero.)*

The status panel also shows a derived **System Rank** (E through S) next to your tier — a
single readout of milestones earned, character level and System Points invested in the
tree, the "how far along am I" number every isekai protagonist gets.

</details>

### 79 quest milestones

Main quest, Companions, College, Thieves Guild, Dark Brotherhood, Civil War beats,
Dawnguard, Dragonborn. Completing one plays a level-up flourish (rings, title punch,
custom sound) and pays out a passive stat bonus, System Points, and on the big beats
dragon souls. Already-completed quests are recognised retroactively on load.

**Passives are real abilities.** All milestone bonuses aggregate into eight `System:`
abilities visible under Active Effects — recomputed from scratch on every load, so they
can never double-apply.

### The System Skill Tree

`RShift+S` → crystal icon. A hub and three named, visually framed branches — **MIGHT**,
**SHADOW**, **ARCANA** — plus a **MASTERY** rail, all paid with **System Points**. Every
node shows its name, and the tree's landmarks (the hub, the World Tree capstone, the
Omniscience gifts) are drawn larger than the leaves.

<details>
<summary><b>Knowledge unlocks, repeatable nodes, tier gating and respec</b></summary>

<br>

Four knowledge unlocks span *every loaded plugin* via semantic filters:

- all shouts + words of power ("has a description", deduplicated by name)
- all enchantments ("referenced as a base enchantment")
- all ingredient effects
- all spells ("has a spell tome")

With *Allure - Pact of the Mazken* loaded, whoever has made its pact finds a fifth one: **Allure
Omniscience** raises that mod's Allure skill to 100 and learns its perks. Nobody else sees the node.

Plus **repeatable** nodes with no lock-out: **Perk Synthesis** (1 System Point → 5 perk
points, uncapped) and eight **mastery** utility stats in their own scrolling rail —
**Fleet of Foot** (move speed), **Beast of Burden** (carry weight), **Enduring Vigor**
(Health/Magicka/Stamina), **Storm Ward** (Shock Resist), **Warded Mind** (Magic Resist),
**Arcane Absorption** (Spell Absorption), **Iron Skin** (Armor Rating) and **Rapid
Recovery** (H/M/S regen). Each climbs 10 ranks across 5 named tiers (Novice through
Grandmaster, price rising per tier), with a level-up flourish on reaching Grandmaster — a
real, celebrated ceiling instead of an open-ended grind.

The tree is **gated by rebirth tier** (`Node::minPower`): NORMAL walks the self-made
stat/utility half, HERO additionally unlocks the four Omniscience gifts, ASCENDED
additionally unlocks the World Tree capstone. Sealed nodes render greyed with a "requires
HERO/ASCENDED rebirth" hint — or, on a dormant blessing, the level they awaken at (or
hidden entirely — see `IsekaiHero.ini`) — one shared graph, one source of truth, no
duplicate tables.

A **Respec** button refunds the points spent on stat nodes and reverts their effects; the
knowledge unlocks and Perk Synthesis are excluded, since neither can honestly be taken
back.

</details>

### Threat labels

The System's read on an enemy — the "Observation"/"Appraisal" move every isekai
protagonist gets — is not a node. It is simply **on**: a colour-coded
TRIVIAL/MANAGEABLE/DANGEROUS/LETHAL floating over what you are aiming at and over anything
fighting you, shrinking and dimming with distance. `F10` switches it off and on, and
`IsekaiHero.ini` decides who gets a label.

> *In VR the labels cannot float over each actor; they become a head-locked scan list of
> the nearest labelled actors, most dangerous first — see the VR box under Requirements.*

### Dimensional Storage

One chest inventory reachable from anywhere via the System panel. Crafting stations **read
and consume its contents in place** — the material count and the recipe both see the chest
without anything being shuttled around.

<details>
<summary><b>How it survives a full overhaul stack</b></summary>

<br>

Recipes a mod hides behind "do you carry this?" still appear (a single unit of each stored
material is lent while you craft, then returned), and other mods' pre-craft prompts — an
enchanter's "empower with a flawless gem?" — see the stored gems too. Stock is drawn from
what recipes require, so DLC materials come along (chitin plate, netch leather, corkbulb
root).

It **starts empty for every blessing** — you stock it from the System Shop's material
packs, so what it holds is what you chose to spend System Points on. A **storage codex**
(granted on reincarnation) is a table-free physical shortcut: use it from the inventory, close
the inventory, and the System panel opens with the storage button in it — and it never runs out.

</details>

### System Quests

The System hands you a kill objective — "Slay 25 Draugr" — announces it, counts your kills
top-centre as they happen, and pays System Points when it is done. Then it goes quiet for a
day and offers the next one on its own; it is never waiting for you to open a menu, and
never sends a low-level character after dragons. Targets are matched by actor *keyword*, so
creatures added by other mods count too. No quest markers and no busywork: it ticks over in
the background of however you were already playing, and it is what keeps System Points
coming in once the 79 milestones run out.

### Kill bounties and professions

Beside the objectives, the System simply watches. Every kill is tallied against the quarry
types it matches — the same keywords the objectives use — and each time a type crosses
another 50 it pays out. Harvesting, smelting, tanning, smithing, alchemy and enchanting
count as one track: every 25 of them pays a System Point. Neither needs an objective
standing, and both thresholds are settings. A character who never fights and only crafts
still earns.

### System Shop

A third button beside Skill Tree and Storage in the status panel, opening its own screen of
item cards. Spend System Points on **material packs** (smithing, alchemy, soul gems — each
in a small and a large size) or on gold, all delivered straight into the Dimensional
Storage. This is how the storage gets filled at all, and it means points keep mattering
long after the skill tree is bought out.

### System armour and weapons

The **ARMAMENTS** shelf sells gear made for this mod.

| Set (90 System Points) | Kind | Look |
|---|---|---|
| **Sovereign** | heavy | polished silver and engraved gold round a burning core, a sun disc floating behind the back |
| **Fallen Star** | heavy | meteor iron and bronze over glowing lava, a ring floating behind the head |
| **Rimebound** | heavy | chased silver, glacier ice, fur and midnight cloth |
| **Abyssal** | light | dark leather, black claw-shaped steel and cloth full of stars |

Each set is sold whole: cuirass, gauntlets, boots, headpiece and cape, with a design of its own
for women and for men. The three heavy sets have 129 armour together, the light one 103.
BodySlide sets for CBBE 3BA, the vanilla male body and HIMBO are included; the meshes as
installed fit 3BA (zeroed) and the vanilla man. Cloth, capes, the disc and the ring hang on
bones that [Faster HDT-SMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) moves:
**the armour needs it**, without it they do not follow the wearer. Where the women's armour
shows skin it uses the texture layout of CBBE.

| Weapon | Kind | Damage | Price |
|---|---|---|---|
| **Sovereign Oathblade** | sword | 15 | 40 SP |
| **Fallen Star Greatblade** | greatsword | 26 | 45 SP |
| **Abyss Fang** | dagger | 12 | 30 SP |
| **Frostbound Reaver** | war axe | 16 | 40 SP |
| **Ascended Stormbow** | bow | 20 | 45 SP |

The System's own gear cannot be improved at a grindstone or workbench.

The installer can add goods from other mods to the ARMAMENTS shelf: the swords of
Kingsglaive and the spell tomes of Radiant Bow and Phalanx and Soulmass Magic. Only mods you
have installed show up. The list is a text file,
`SKSE\Plugins\IsekaiHero\shop\mod-goods.txt`; every `.txt` in that folder is read when the
game starts, one `plugin | FormID | price | icon` per line.

### Custom UI and sound

Solo-Levelling-inspired panels in a holographic "projection" look (a translucent cyan
window with scanlines and a glow, tilted slightly toward the player; gold for the blessing,
awakenings and milestone rewards, red for warnings, the Shattered path and the reboot
confirmation, violet for Dormant and the Custom builder), custom SFX routed through the game's audio system, icon buttons, ESC handled
properly.

The **whole UI** — the tree, the System dialog panels, toasts, the level-up flourish and
the threat labels — is two HTML/CSS pages (`magelight/IsekaiHero/`) that
**[Magelight UI](https://www.nexusmods.com/skyrimspecialedition/mods/193303)** (1.7.0 or
newer) draws. It is a required mod. Without it the mod holds the reincarnation prompt back
and says so in the log rather than leave the character without a way to choose a blessing.
See `src/UI/Magelight.cpp` for the host side.

An optional **MCM** component puts 38 of the ini settings into SkyUI, each row carrying
the explanation the ini gives it. It needs [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604)
and [MCM Helper](https://www.nexusmods.com/skyrimspecialedition/mods/53000); the plugin
itself uses no MCM Helper API — the menu writes a plain ini that `Config` layers over the
shipped one, so a key the menu never mentions falls through rather than resetting.

### The System's voice

The System speaks at its big moments: when it binds the player, at the chosen blessing, on
a milestone, a System rank rise, a new and a finished System quest, the Dormant
awakening, a reboot, a LETHAL threat entering the labels, a guild promotion and a lost
co-save. A character level up stays silent; the System speaks when its own rank rises.
67 spoken lines in 20 sound descriptors (`IsekaiVOX_*`). The frequent moments pick
at random between a solemn, a cold and a plain delivery.

The voice has its own volume slider, **System Voice**, in Settings → Audio (the game's Voice
and Effects sliders do not touch it; Master does). Its lines keep playing while a System
window or any other menu is open. The game remembers the slider only with
[SSE Engine Fixes](https://www.nexusmods.com/skyrimspecialedition/mods/17230) and its
`bSaveAddedSoundCategories` setting; without it the slider is back at 100 % after every
restart.

It never talks over itself: a more important line (blessing, reboot) may cut a minor one, an
equal one waits for the running line, and minor lines keep a 4 s gap. LETHAL warns once per
enemy and at most once every 3 minutes. Loading a save forgets everything pending, and a
save with a higher rank does not announce it. Switch: `SystemVoice` in `[Voice]`
(`IsekaiHero.ini` and the MCM), default on.

The lines are in English and are listed in `voice/lines.tsv`; `voice/README.md` says how
they were made.

### How the System enchantments look

Each of the eight ENCHANT-band enchantments has its own effect: subtle while it is worn,
loud for a moment when it triggers. **Divine Judgment** sets small white-gold flames on the
steel and golden heat drifting through it; undead are struck by a shaft of sunlight.
**Stormchain** snaps with thin blue-white arcs along the bare blade, and a jagged bolt jumps
from the struck target to each enemy the chain reaches. **Soul Rend** trails dark blood mist;
a hit pulls it out of the target and back to the attacker. **System Breach** draws pale
fracture lines on the weapon, and a hit bursts into splinters that bend the view.
**Bulwark** is clear glass: nothing but a slight bend of the view until a hit on the wearer
runs out in rings. **Thorncrown** winds ember-lit briars round shoulders and back; a hit
sends embers and thorns back at the attacker. **Phoenix Heart** glows through cracks on the
chest that swell with the heartbeat; its rescue is a burst of fire. **Voidstep** keeps black
smoke at the feet, and a landing throws a low ring of it. Built from CC0 simulated and
rendered flipbooks and noise textures (Credits), no stylised sprites; at most 40 particles
idle and 200 per trigger, gone within 2 s, nothing left on a corpse or after unequipping.

### Optional SkyrimNet integration *(experimental, untested)*

When [SkyrimNet](https://github.com/MinLL/SkyrimNet-GamePlugin) (AI-driven NPCs) is
installed, the mod pushes the player's System status to it — the reincarnation and tier,
and each milestone earned — as persistent world-knowledge, so AI NPCs can react to the
isekai premise. One-way and soft-detected: no build- or load-time dependency, does nothing
without SkyrimNet, and can be switched off in `IsekaiHero.ini`.

> **Not yet verified in a running game with SkyrimNet.** It has no effect at all unless
> SkyrimNet is present, so it is safe for everyone else. See `src/SkyrimNet.cpp`.

---

## Requirements

| | |
|---|---|
| **Game** | Skyrim SE / AE / VR — one DLL covers all three, up to and including runtime **1.7.104** |
| **Required** | [SKSE64](https://skse.silverlock.org/) |
| **Required** | [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444) — on 1.7.x this has to be a current build; in VR, the VR Address Library for SKSEVR |
| **Required** | [Magelight UI](https://www.nexusmods.com/skyrimspecialedition/mods/193303) **1.7.0 or newer** — draws every screen of the mod |
| **Optional** | [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604) + [MCM Helper](https://www.nexusmods.com/skyrimspecialedition/mods/53000) — for the MCM component |
| **Optional** | [SkyrimNet](https://github.com/MinLL/SkyrimNet-GamePlugin) — for AI NPC awareness |
| **Optional** | [Enchantment Art Extender](https://www.nexusmods.com/skyrimspecialedition/mods/105492) — the weapon idle looks of Divine Judgment, Stormchain, Soul Rend and System Breach (without it the blade keeps only its membrane; hits and the rest still show) |
| **Optional** | [Light Placer](https://www.nexusmods.com/skyrimspecialedition/mods/127557) **4.0 or newer** — the lights of the enchantments, weapons and armour (without it they glow but light nothing) |
| **For the armour** | [Faster HDT-SMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) — moves the cloth, the capes, the sun disc and the ring; without it they do not follow the wearer. The rest of the mod does not need it |
| **Optional** | [RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080) — the right height for the heels of the women's boots |
| **Optional** | [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) or [HIMBO](https://www.nexusmods.com/skyrimspecialedition/mods/46311) with BodySlide — to build the armour for your body |
| **Optional** | [PGPatcher](https://www.nexusmods.com/skyrimspecialedition/mods/120946) and [Community Shaders](https://www.nexusmods.com/skyrimspecialedition/mods/86492) — for the True PBR textures (their own download) |

<details>
<summary><b>Skyrim VR (experimental)</b></summary>

<br>

The plugin is built for all three runtimes at once (CommonLibSSE-NG) and loads under
**SKSEVR** with the **VR Address Library for SKSEVR** — same archive, no separate VR build.
The mod's logic (blessings, milestones, passives, storage, crafting) is runtime-neutral.

The interface is the same Magelight UI pages as on a flat screen. Magelight brings its own
VR overlays, laser pointer and VR keyboard: the System panel sits where Magelight puts VR
panels, toasts and the level-up flourish sit in the upper field of view, and the threat
readings become a **head-locked scan list** (nearest labelled actors, most dangerous
first) because a view cannot be pinned over each moving actor. Without Magelight UI the
mod holds off the reincarnation prompt rather than stranding the character.

**This is untested in a headset.** The previous VR route (the ImGui overlay, PrismaUI and
ImGui VR Helper) is gone, and the new one has not been run on a VR install — there is none
here. Reports are welcome on [#35](https://github.com/dstNr/isekai-hero-skyrim/issues/35);
see [docs/VR.md](docs/VR.md) for status, requirements and the test checklist.

</details>

---

## Installation

Install `dist/IsekaiHero-v*.7z` with your mod manager and activate `IsekaiHero.esp`. The
archive is a **FOMOD**: it offers the MCM and the shop goods from other mods, and asks
whether the System boots itself or waits for your hotkey, and whether you want the threat
readings. Everything it sets is one line in `IsekaiHero.ini` and can be changed afterwards. The True PBR
textures are a second archive, `IsekaiHero-TruePBR-v*.7z`: install it as well, then run
PGPatcher. The plugin is **ESL-flagged** — it takes no load order slot, overrides no
vanilla records, and its position in the load order does not matter.

> **Safe to install mid-playthrough.** On an existing save the System boots on the next
> load, already-completed milestone quests are rewarded retroactively, and blessings only
> ever raise stats — never demote an established character.

In-game: **RShift + S** (remappable in `IsekaiHero.ini`) opens the `[ SYSTEM ] STATUS`
panel. Storage and skill tree live behind the icon buttons in its top-right corner.

---

## Building

Toolchain: **Visual Studio 2022 Build Tools** (MSVC + Windows SDK + CMake + Ninja) and
**vcpkg**.

```powershell
./build.bat            # configure + build + deploy DLL/PDB/icons into the game folder
./package.ps1          # pack a mod-manager-ready 7z into dist/
node tools/check.mjs   # consistency checks — no game, no compiler, ~1s
```

`build.bat` refuses to deploy while Skyrim is running (a locked DLL used to mean silently
testing stale code). It builds `RelWithDebInfo`, so Crash Logger can symbolicate our
frames.

The plugin logs richly to
`Documents/My Games/Skyrim Special Edition/SKSE/IsekaiHeroSKSE.log` — form resolution,
milestone grants, storage traffic. It is the first place to look when something misbehaves.

<details>
<summary><b>Testing — why there is no unit-test suite</b></summary>

<br>

Almost every line here orchestrates game API calls and cannot run outside Skyrim, so a unit
test suite would have caught very little. What actually went wrong during development was
different: **the same data described in two places drifting apart**, and **geometry whose
terms did not all scale together**. Two things cover that:

**`node tools/check.mjs`** — runs without the game. Verifies the skill-tree node table
against the playground mock, the shop catalog against its mock, that every advertised icon
exists, that the status JSON's fields are emitted/read/mocked consistently, that no two
zone frames or node tiles overlap and no node name can reach its neighbour, that `kVersion`
matches the highest co-save read gate, that every saved field is also loaded, and that no
source file is missing from `CMakeLists.txt`. *Every check exists because its bug happened
at least once.*

**The in-game self-test** — set `SelfTestKey` in `IsekaiHero.ini` (off by default) and press
it. Checks what is only decidable in a running game: that the ESP's forms resolve, that
**every quest target keyword actually exists in the load order** (a mistyped one fails
silently — the objective simply never completes), that all 79 milestone quests resolve,
that each material pack's sweep finds anything, and that the crafting hooks installed.
Writes a PASS/FAIL block to the log. This is the thing to ask a bug reporter for.

Neither can test anything that **changes state** — whether a purchase really arrives,
whether respec reverts correctly, whether a kill counts. That is what
[docs/MANUAL_TESTS.md](docs/MANUAL_TESTS.md) is: the in-game test plan, ordered by risk,
covering exactly the gaps the two layers above leave and nothing they already prove.

</details>

---

## Repository layout

| Path | Contents |
|---|---|
| `src/` | the SKSE plugin (System, Progression, SkillTree, Storage, Passives, Sounds, `UI/`) |
| `plugin/IsekaiHero.esp` | the ESL-flagged data plugin (abilities, container, sound descriptors) |
| `icons/`, `sounds/` | UI assets, deployed by the build/package scripts |
| `docs/` | Creation-Kit/xEdit guide for the ESP, ideas backlog, Nexus description |

The mod began as a Papyrus script project before being rewritten in C++. That original
version is not carried in `main`; it is preserved whole under the git tag `papyrus-v1.0`.

---

## For mod authors

Isekai Hero exposes a small C++ API so other SKSE plugins can read the player's System
state and reward them with System Points. There is no Papyrus surface — this mod ships no
scripts, and that is deliberate.

Vendor [`include/IsekaiHeroAPI.h`](include/IsekaiHeroAPI.h) into your plugin. It is one
file with no dependencies, MIT licensed like the rest of the source.

```cpp
#include "IsekaiHeroAPI.h"

// Any time from SKSE's kPostLoad onwards. nullptr means the mod is not installed;
// carry on without it.
if (auto* isekai = IsekaiHeroAPI::RequestInterface()) {
    if (isekai->IsActive() && isekai->HasNode(IsekaiHeroAPI::Keys::kAlchemicalInsight)) {
        isekai->GrantSystemPoints(25, "MyCoolMod");
    }
}
```

`GrantSystemPoints` is safe to call from any thread and takes effect on the next
main-thread frame. The `source` string is written to Isekai Hero's log with every grant,
so pass something that identifies your mod — when a player reports an implausible point
total, that line is what answers it. Every other call is a main-thread call.

To be told when the player's state changes, listen for our messages:

```cpp
SKSE::GetMessagingInterface()->RegisterListener("IsekaiHeroSKSE",
    [](SKSE::MessagingInterface::Message* m) {
        if (m->type == static_cast<uint32_t>(IsekaiHeroAPI::MessageType::kStateChanged)) {
            const auto* s = static_cast<IsekaiHeroAPI::StateChanged*>(m->data);
            // s is valid for this call only.
        }
    });
```

`IVIsekaiHero1` is frozen: no method will ever be added to it, removed from it, or
reordered within it. Later additions ship as a new interface version, and requests for V1
keep returning V1.

## Credits

- **UI sounds** by Nathan Gibson (Cyrex Studios) — [UI Sound Pack](https://cyrex-studios.itch.io/ui-sound-pack), used under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- **The System's voice** generated with [ElevenLabs](https://elevenlabs.io) text-to-speech (model `eleven_v4`, paid plan)
- **Weapon and armour meshes and textures** modelled and baked in [Blender](https://www.blender.org) for this mod
- **BodySlide sets of the armour** follow the sliders of [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) and HIMBO; no mesh or texture of either body is included
- **Divine Judgment flames**: *Flame03-hollow* and *SmallFlame01* flipbooks by Unity Labs ([Free VFX image sequences & flipbooks](https://unity.com/blog/engine-platform/free-vfx-image-sequences-flipbooks)), [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Crack texture *Cracks 10* from the [Noise Texture Pack](https://opengameart.org/content/noise-texture-pack) by Screaming Brain Studios, [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Both recoloured and re-laid out for the mod.
- **Soul Rend, Phoenix Heart and Voidstep smoke and fire**: *WispySmoke03*, *FireBall02* and *DiscSmoke01* flipbooks by Unity Labs ([Free VFX image sequences & flipbooks](https://unity.com/blog/engine-platform/free-vfx-image-sequences-flipbooks)), [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Recoloured and re-laid out for the mod.
- **Stormchain arcs**: frames of [Lightning animation](https://opengameart.org/content/lightning-animation) by Calinou, [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Split, tapered and recoloured for the mod.
- **Stormchain hit and Soul Rend smoke**: *vfx_sequence_x64_air* and *vfx_sequence_x64_smoke_1* from the [RPG VFX Pack](https://opengameart.org/content/rpg-vfx-pack) by System G6, [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Recoloured and re-laid out for the mod.
- **Bulwark, Phoenix Heart and Voidstep rings**: *ring/blueish_flame*, *ring/fire* and *ring/blueish_smoke* from [25 special effects rendered with Blender](https://opengameart.org/content/25-special-effects-rendered-with-blender) by rubberduck, [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Re-laid out for the mod.
- **Enchantment membranes and thorns**: *Vein 3*, *Milky 5*, *Super Perlin 1*, *Super Perlin 2*, *Super Perlin 11*, *Voronoi 10* and *Cracks 7* from the [Noise Texture Pack](https://opengameart.org/content/noise-texture-pack) by Screaming Brain Studios, [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Contrast-stretched, cut into sprites or recoloured for the mod.
- **Skill-tree node icons** by The Higalina Vault — [40 Spell Icons (Fantasy Style)](https://higalina.itch.io/40-spell-icons-fantasy-style-png-512x512). Every other icon in `icons/` is AI-generated artwork made for this mod.
- **Crafting integration** — the Dimensional Storage reads/consumes the chest at a
  workbench without moving items, adapting the zero-transfer hooking technique from
  [SCIE — Skyrim Crafting Inventory Extender](https://github.com/ohfor/scie) by ohfor, used
  under the MIT License. SCIE is **not a runtime dependency** — its approach (which engine
  functions to intercept, the `RemoveItem` vtable slot) is reimplemented here, credited in
  the source.

## Status

**v2.0.0**. Loaded in a modlist of about 2900 plugins on 1.6.1170, with every self-test
passed. The enchantments' looks and the fixes since 1.0.0 were built and checked, but not yet
played through end to end. The balance values are
all ini settings, so disagreeing with them is a number, not a fork. Skyrim VR is supported
in code but still untested in a headset ([docs/VR.md](docs/VR.md)). Version history in
[CHANGELOG.md](CHANGELOG.md), player-facing in
[docs/NEXUS_CHANGELOG.md](docs/NEXUS_CHANGELOG.md).

## Licence

MIT — see [LICENSE](LICENSE). Fork it, port it, patch it, translate it.

Two carve-outs, both spelled out in that file. The **sound effects** are
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) — keep them in a fork if you like,
just keep the credit to Nathan Gibson with them. The **40 skill-tree node icons**
(`icons/spells_*_frame.png`) come from a purchased pack under its own terms, which do not
allow relicensing them — replace them or licence them yourself if you fork. The other
**icons** (blessings, ranks, shop, UI) are AI-generated artwork made for this mod and come
along with the code.
