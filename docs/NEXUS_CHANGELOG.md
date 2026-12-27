# Nexus Mods — Changelog entries

What goes in the Nexus changelog field per version. **Keep it short: one line per
change, one sentence — what changes for the player, not why.** The why and the
technical detail live in `CHANGELOG.md`, the developer record. (0.5.0 and 0.4.0 below
are still in the older, longer style — that is how they already sit on Nexus.)

---

## 2.0.0

Added: **four armor sets in the System Shop** — Sovereign, Fallen Star, Rimebound (heavy) and Abyssal (light), five pieces each for women and men, with moving cloth, glowing stones and BodySlide files for 3BA and HIMBO; wearing them needs Faster HDT-SMP.

Added: **five System weapons in the shop** — Sovereign Oathblade, Fallen Star Greatblade, Abyss Fang, Frostbound Reaver and Ascended Stormbow.

Added: **shop goods from other mods** — an installer option that sells the swords of Kingsglaive and the tomes of Radiant Bow and Phalanx and Soulmass Magic, if you have those mods.

Added: **True PBR textures** for armor and weapons as a separate optional file.

Added: **Allure Omniscience** — an extra skill-tree node for players of Allure - Pact of the Mazken.

Changed: **all eight System enchantments have new looks**; what they do is the same.

Fixed: **the MCM's Hotkeys page is no longer blank** — it is now called System Hotkeys.

Fixed: **the storage opens again after using the Storage Codex** with menus that do not pause the game; the System now opens once you close the inventory.

Fixed: **Thu'um Omniscience no longer teaches Call Dragon, Summon Durnehviir and Bend Will early** — they wait for their quests.

## 1.1.0

Added: **eight System enchantments** — a new Enchant band in the skill tree teaches Divine Judgment, Stormchain, Soul Rend, System Breach, Bulwark, Thorncrown, Phoenix Heart and Voidstep.

Added: **the enchantments have their own effects** — flames, arcs and smoke on the blade (with Enchantment Art Extender), idle looks and hit moments on armor, light flashes with Light Placer.

Added: **the System speaks** — 67 voiced English lines at its key moments, with its own "System Voice" volume slider; switch it off with SystemVoice.

Fixed: **no more invisible, game-freezing window at the Greybeards' call** — reward windows wait until scenes and menus are over.

Fixed: **Iron Skin now really adds armor**; ranks you already bought apply on the next load.

Fixed: **the menu modifier key is no longer remembered as held** after the System menu closes.

Fixed: **a System rank bought in the skill tree is announced right away**, not after closing the menu.

## 1.0.0

Changed: **the interface is drawn by Magelight UI** — PrismaUI and the ImGui overlay are no longer needed.

Fixed: **loading a save without its .skse file no longer deletes the Dimensional Storage chest**, and the System warns instead of greeting you as a new soul.

Changed: **the first choice is NORMAL or TRANSMIGRATOR** — HERO, ASCENDED, DORMANT and CUSTOM are one step in, with a way back.

Changed: **picking plants pays a quarter of what it did** — four harvests count as one craft (HarvestsPerAction).

Added: **Adventurers Guild support** — guild missives, cleared dungeons and promotions pay System Points by their rank.

Fixed: **the English translation template now really ships**, in SKSE\Plugins\IsekaiHero\lang\template.txt.

Added: **AllSpellsExclude** — keep chosen plugins or spells out of the every-spell skill node.

## 0.9.0

Added: **Skyrim 1.7.104 support** — one download still covers SE, AE and VR.

Added: **a Mod Configuration Menu** — an optional installer component that puts 28 of the mod's settings in SkyUI, each with the explanation the ini gives it (needs SkyUI and MCM Helper).

Added: **the System notices what you actually do** — kills are tallied by enemy type and pay System Points every 50, and harvesting, smelting, tanning, smithing, alchemy and enchanting pay a point every 25 actions.

Added: **the right stick scrolls**, closing the last place a controller could not reach.

Added: **six settings for the power curve** — what each blessing grants, plus multipliers for every skill-tree price and every skill-tree bonus.

Added: **`QuestRewardScale`** — make the System's objectives worth more or less.

Added: **an API other SKSE plugins can use**, so other mods can read your System state and grant points.

Changed: **the System no longer sets your character level** — it grants the body instead, so enemies stop being dragged to their ceiling the moment you reincarnate. Existing characters are corrected once on the next load; your attributes, skills, perks and points are untouched.

Changed: **ASCENDED starts with 10 System Points instead of 500.**

Changed: **REBOOT now refunds your skill tree** instead of carrying it over, at what each node actually cost.

Changed: **the threat frame is one line over one underline** — only the health bar carries colour now.

Fixed: **ESC closes the System panel** instead of opening Skyrim's menu underneath it.

Fixed: **a second Dimensional Storage chest no longer appears at your feet** when you open it.

Fixed: **the Dimensional Storage is yours** — using it in an inn or a shop is no longer a crime, and no longer marks your items stolen.

Fixed: **the interface scale now reaches the threat labels in VR.**

Note: **the VR in-headset layer ships off** after a VR player reported it crashing the game on load; set `VRInHeadsetLayer = 1` to turn it back on.

---

## 0.8.0

Added: **the mod can be translated** — every line of text it shows goes through a language file; drop one next to the plugin and set `Language` in the ini.

Added: **controller support** — hold **LB** and tap **Back** to open the System menu, the left stick moves the cursor, **A** clicks and **B** closes; both bindings are in the ini.

Added: **a Skyrim VR interface** — threat labels float over enemies in the headset, and **B + Y** on both controllers opens the System menu without a keyboard (needs the optional ImGui VR Helper).

Added: **shop cards show what a potion does** — hover one and its effects are listed, read from the potion itself.

Added: **magicka and stamina on the threat frame**, as a thin blue and green strip under the health bar.

Added: **the health figure on the threat bar** ("312 / 480"), switchable with `ThreatLabelNumbers`.

Added: **`UiScale`** — one setting that makes the whole interface larger or smaller, in both the built-in and the PrismaUI view.

Added: **a FOMOD installer** — the PrismaUI patch is now an option inside the main download instead of a separate file, and the installer asks for your interface, your start and whether you want threat readings.

Added: **`IsekaiPoints`** console command that grants System Points, for testing.

Added: **`ThreatLabelAimRadius`** setting — how far off the crosshair an enemy may be and still be read.

Fixed: **Vitality and Vigor were swapped** — Vitality now restores health and Vigor restores stamina.

Fixed: **crafting materials appeared in your inventory and stayed there** after you left the workbench.

Fixed: **threat readings no longer need you to aim at an enemy's head** — anywhere on them works.

Fixed: **threat readings no longer show through walls, trees and terrain.**

Fixed: **the skill tree closed itself** when a mastery stat reached Grandmaster (PrismaUI only).

Fixed: **Skyrim VR no longer crashes on startup.**

Fixed: **reloading a save from before the System no longer keeps the level a blessing gave you.**

Changed: **REBOOT now hands your body back** — it restores the level, skills and attributes you had before your first blessing, instead of re-opening the choice and leaving the old physique behind.

Changed: **the storage codex item is called "Storage Codex"** instead of sharing the chest's name.

---

## 0.7.1

Fixed: **threat labels no longer hop around** over a moving enemy — the frame now sits over the head instead of dancing with the animation.

Added: **AutoStart** setting — set it to 0 and the System waits for your hotkey instead of booting itself, for alternate starts that begin somewhere the boot sequence does not belong.

Added: **TextSpeed** setting — speed the System's typewriter up, or set it to 0 to have panels appear instantly.

Added: **clicking a panel skips the rest of its text**, in both the built-in and the PrismaUI interface.

---

## 0.7.0

Added: **System Quests** — the System hands you a kill objective on its own schedule, announces it, counts your kills on screen and pays System Points when it is done.

Added: **Threat labels** — a target frame over each enemy with its level, health and a colour-coded TRIVIAL/MANAGEABLE/DANGEROUS/LETHAL verdict; shown for what you aim at and whatever is fighting you.

Added: **The ten System potions** are now buyable in the System Shop — four instant Restoratives and six one-hour Elixirs.

Added: **Shop categories** — Materials, Wealth, Restoratives and Elixirs on their own shelves instead of one long grid.

Added: **Five new skill-tree nodes** (Storm Ward, Warded Mind, Arcane Absorption, Iron Skin, Rapid Recovery) and **mastery tiers** — every utility stat now caps at 10 ranks across five named tiers.

Added: **System Rank** (E through S) with its own insignia in the status panel.

Added: **In-game self-test** that runs after every load and writes a PASS/FAIL report to the log, so a bug report only needs the log file.

Fixed: two milestones (*Hitting the Books*, *Trinity Restored*) never granted their Shock Resist bonus — both now pay out retroactively on the next load.

Fixed: skill-tree node names no longer overlap each other or the links between them.

Fixed: panel buttons no longer draw their icon and label over the frame when a row is crowded.

Changed: the Dimensional Storage now starts empty for every blessing and is filled from the shop's material packs; old saves keep what they hold.

Changed: the System Analysis skill-tree node and its `V` hotkey are gone — the threat reading is always on instead. A save that bought the node gets its 10 System Points back.

Changed: icons and panel text are easier to read — every icon now stands on a lit plate, and panel labels, values and headings are colour-coded.

---

## 0.6.1

Fixed: the System hotkey did nothing in Skyrim VR (a bug introduced by 0.6.0's own VR crash fix) — it now opens the menu as expected.

Fixed: the Dimensional Storage no longer leaves disabled "husk" chest references behind after a cell reset rebuilds it.

Changed: reduced heavy CSS effects in the PrismaUI menu for steadier framerates; looks the same, costs less to redraw.

---

## 0.6.0

Added: **Custom blessing** — a fifth path that lets you set the three pieces separately: starting gift, reward pace and skill-tree depth, each NORMAL/HERO/ASCENDED. So "the whole tree open but a normal start and rewards" is a valid build.

Added: **Reboot button** in the System menu — re-pick your blessing on an existing character (e.g. switch to a Shattered Dormant run) without uninstalling; your milestones, skill tree and points are kept.

Added: **Reworked System status menu** (PrismaUI patch) — a proper dashboard with tier header, milestone/point tiles, attunements and a scrolling titles list that stays on screen no matter how many you have.

Added: **Optional SkyrimNet integration (experimental, untested)** — if you run SkyrimNet, AI NPCs can react to your reincarnation and the deeds the System recognises. Not yet verified in-game with SkyrimNet running; does nothing at all without SkyrimNet, so it is safe for everyone else. Toggle in the ini.

Added: **Skyrim VR now loads** (experimental) — the mod no longer crashes on SkyrimVR, and its forms resolve there. In VR the UI needs the PrismaUI VR build. Still community-testing.

Fixed: **Character level no longer resets to 1 after loading a save.** (Skills, attributes, perks and gold were never affected — only the level number.)

---

## 0.5.1

Fixed: Level-up sound no longer missing with the PrismaUI patch installed.

Fixed: Better, steadier FPS in the System menu with the PrismaUI patch.

---

## 0.5.0

Added: **Two new ways to receive the blessing.** After picking HERO or ASCENDED you now choose *how* it reaches you — **Full** grants the flat start as before, **Shattered** keeps only what the tier is worth over time (the reward multiplier and the deeper skill tree) and starts you at the same mortal floor as NORMAL. On top of that a fourth blessing, **DORMANT**, takes no tier at all: you begin as an ordinary mortal and the System wakes on its own, to HERO at level 25 and ASCENDED at level 80. Nothing arrives early, nothing stays sealed for good — sealed skill-tree nodes even tell you the level they awaken at. Thresholds are configurable.

Added: **Skill-tree respec.** A Respec button refunds the System Points spent on stat nodes and reverts their effects, with a second click to confirm. The four Omniscience unlocks and Perk Synthesis are excluded on purpose: the System cannot un-teach a shout you already know, and those perk points are long since spent in your perk trees.

Added: **Repeatable utility nodes**, so there is always something worth saving points for — Fleet of Foot (move speed), Beast of Burden (carry weight) and Enduring Vigor (Health/Magicka/Stamina), each buyable again and again, each showing its current rank.

Added: **Optional settings ini** at *Data/SKSE/Plugins/IsekaiHero.ini* — a remappable System-menu hotkey (any scan code, modifier optional), an option to hide sealed skill-tree nodes instead of greying them, and the DORMANT thresholds. Ships with defaults and is safe to delete.

Added: **Optional PrismaUI patch.** A separate download renders the whole interface — skill tree, System panels, level-up flourish — as an HTML/CSS view instead of the built-in one. The mod detects it at load and falls back to its own UI when absent, so it is entirely optional and needs no new save. Only the patch requires PrismaUI; the base mod does not.

Fixed: **The System hotkey no longer fires while a menu is open.** Right Shift + S used to pop the panel open mid-typing — searching an inventory for "Salmon", entering a console command. It now stays quiet whenever a menu has the keyboard.

---

## 0.4.0

Added: Recipes gated behind "do you carry this material" now show up. Crafting overhauls like Complete Crafting Overhaul Remastered hide a recipe until you hold one of its components — a check the game reads straight off your real inventory, which no material-count hook can reach. When you step up to a forge/tanning rack/smelter/grindstone the storage now lends a single unit of each stored recipe material you lack, so the recipe appears; the full stock is still shown and spent from the chest, and the loaner goes back when you leave. One item per type, not stacks — no event flood. (Same trick Workbench Containers uses, done in-engine.)

Added: Other mods' pre-craft prompts see the storage too. An "empower this enchantment with a flawless gem?" prompt reads your carried inventory before the menu opens; the enchanter now lends stored gems the same way, so those prompts offer what's in the Dimensional Storage.

Added: DLC and add-on crafting materials are stocked. Materials are drawn from what recipes actually require, so DLC components come along — chitin plate, netch leather, corkbulb root and the rest of Solstheim's smithing/alchemy set. Existing chests gain them on load without a fresh start.

Fixed: Storage that stopped opening after a long questline is repaired. Finishing the Dragonborn main quest (many in-game days without opening the chest) let a cell reset leave the storage's hidden container disabled — clicking it just dropped you back to the game. It now detects an orphaned container and rebuilds it, keeping every stored item. Hardened against any cell-reset scenario, not just that one.
