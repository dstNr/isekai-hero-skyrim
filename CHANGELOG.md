# Changelog

All notable changes to Isekai Hero are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/), and the project uses
[Semantic Versioning](https://semver.org/).

## [Unreleased]

### Fixed
- **Phoenix Heart** no longer crackles for as long as the armor is worn.
- **Voidstep** no longer makes two thirds of the wearer's body disappear, and **Soul Rend** no
  longer cuts holes into the target.
- **System Breach** no longer turns the whole weapon white. Stormchain (weapon and target) and Soul
  Rend (weapon) had the same fault: a glow over the whole surface instead of a thin rim.

## [2.0.0] — 2026-12-27

Saves carry over from 1.1.0 and 1.0.0; the co-save format is still v17. In game so far: loaded in a
modlist of about 2900 plugins on 1.6.1170, self-test 40 of 40. Not played through: the reworked
enchantment looks, the three fixes from Nexus reports and Allure Omniscience.

### Added
- **Allure Omniscience, an optional node** (key 32, 40 SP, HERO, needs Dragon's Voice): raises the
  Allure skill of Allure - Pact of the Mazken to 100 and learns every perk of its tree. It is in the tree only
  while that mod is loaded and the player has made its pact (`SkillTree::Available`); everyone
  else sees the tree as before. The mod does the work itself: `src/AllureBridge.cpp` calls
  `AllurePact_Core.MasterAll` through the VM, before the points are taken and again on every load,
  so perks it adds later come too. Not refundable, like the other Omniscience nodes.
- **An ARMAMENTS shelf in the shop, with five System weapons**, one copy per purchase:
  | Weapon | Kind | Damage | Critical | Price |
  |---|---|---|---|---|
  | Sovereign Oathblade | sword | 15 | 8 | 40 SP |
  | Fallen Star Greatblade | greatsword | 26 | 13 | 45 SP |
  | Abyss Fang | dagger | 12 | 6 | 30 SP |
  | Frostbound Reaver | war axe | 16 | 8 | 40 SP |
  | Ascended Stormbow | bow | 20 | 10 | 45 SP |

  Four of them are new: stepped black stone broken apart over running lava, struck violet
  glass around a slow night sky, glacier ice laid in shards around a sapphire, and silver
  wings, each feather with its quill, with lightning along the limbs. Each has plain and True PBR textures, animated stones and glow, and a
  small Light Placer light without shadows. Records `0xE04`–`0xE0B` (Part Q of
  `docs/CREATION_KIT_ESP.md`). They cannot be improved at a grindstone, like the sword.
- **The Sovereign armour as one card, "Sovereign Armor Set"** (90 SP): cuirass, gauntlets,
  boots, diadem and cape, always together. The card lists the pieces with their armour
  ratings and shows only when the plugin holds all five records.
- **The armour itself**: Sovereign Cuirass (54, slot 32), Gauntlets (20, slot 33), Boots
  (20, slot 37), Diadem (25, slot 42) and Cape (10, slot 46), heavy, for women (heeled boots)
  and men: polished silver and engraved gold round a burning core, a sun disc at the back,
  glowing amber stones, plain and True PBR textures and small Light Placer lights. The cloth
  at the waist and the cape hang on bones of their own that Faster HDT-SMP moves; the armour
  needs it, because without it these parts do not follow the wearer. BodySlide
  sets for CBBE 3BA, the vanilla male body and HIMBO are included; the built meshes fit 3BA
  (zeroed) and the vanilla man. Records `0xE0C`–`0xE15` (Part R of
  `docs/CREATION_KIT_ESP.md`).
- **The Fallen Star armour, a second set** ("Fallen Star Armor Set", 90 SP): Cuirass,
  Gauntlets, Boots, Crown and Cape with the armour ratings and slots of the Sovereign pieces.
  Dark meteor iron and engraved bronze over glowing lava, for women (heeled boots) and men,
  with the same plain and True PBR textures, lights, moving cloth and BodySlide sets. Records
  `0xE16`–`0xE1F` (Part S of `docs/CREATION_KIT_ESP.md`).
- **The Rimebound armour, a third set** ("Rimebound Armor Set", 90 SP): the same five pieces,
  ratings and slots in chased silver, clear glacier ice, fur and midnight cloth, with an arch
  of ice at the back. Records `0xE2A`–`0xE33` (Part T of `docs/CREATION_KIT_ESP.md`).
- **The Abyssal armour, a fourth set and the first light one** ("Abyssal Armor Set", 90 SP):
  Cuirass (46), Gauntlets (15), Boots (15), Diadem (19) and Cape (8), 14 in weight all
  together. Dark leather, black claw-shaped steel and cloth and crystal full of stars, for
  women (heeled boots) and men, with the same textures, lights, moving cloth and BodySlide
  sets as the others. Records `0xE20`–`0xE29` (Part U of `docs/CREATION_KIT_ESP.md`).
- The women's boots of all four sets have heels and carry RaceMenu's `HH_OFFSET`, so with RaceMenu
  the wearer stands at the right height; without it the heels sink into the ground.
- The chest light of all four armours is tied to the cuirass record instead of its mesh, so it
  stays when a body converter such as UBE gives the armour meshes of its own. It needs Light
  Placer 4.0 or newer.
- **Each armour has a moving light of its own**, as part of the cuirass: a gleam that runs over
  the sun disc (Sovereign), rising embers round halo and shoulders (Fallen Star), frost mist
  that falls through the ice arch and over the cape (Rimebound) and star fog that drifts
  through the skirt (Abyssal). They need no other mod and follow body, cloth and BodySlide.
- **All four armours and the five weapons were gone over once more**: rebuilt shoulders that
  move with the arm, far fewer places where plates, gloves and capes cut into each other,
  worn metal, leather and cloth in layers instead of one even shine, cut stones with facets
  and depth, and main textures at 4096. The shop cards show the new models.
- **The women's versions of all four armours were shaped anew**: closer to the figure, with a
  clear edge under the bust, and slimmer heels. The Sovereign armour has bright metal scales
  on arms, upper chest and legs and knee-high boots; the Fallen Star armour has one sleeve and
  a short skirt of quilted leather, a shorter corset and longer boots.
- **The sun disc of the Sovereign armour and the ring of the Fallen Star armour float** behind
  the wearer, for women and men, far enough away for most weapons on the back. Faster
  HDT-SMP moves them, a little behind every movement. Deep
  shields on the back still go through them.
- **Installer option "Shop goods from other mods".** Eleven more ARMAMENTS cards: the three
  swords of Kingsglaive (45 SP each), the tome of Radiant Bow (40 SP) and the seven tomes of
  Phalanx and Soulmass Magic (15 to 30 SP). It installs one text file,
  `SKSE\Plugins\IsekaiHero\shop\mod-goods.txt`; the plugin reads every `.txt` there at
  startup and looks the items up in the load order, so there is no new master, and a mod that
  is not installed simply has no card. Name, damage and spell description come from the item.
  Each card has its own icon: the three swords in their blue, green and red, and a tome per
  spell with that spell on the cover.
  Radiant Bow is sold as its tome because the bow exists only while it is conjured.
  The shelf scrolls now, with the slim bar the other screens have.

### Fixed
- **The MCM's Hotkeys page is no longer blank** (Nexus reports). MCM Helper finds a page by its
  exact spelling, but the game keeps one spelling per string, the first one loaded: with another
  mod's "hotkeys" in the load order, "Hotkeys" was never found. The three one-word pages are
  now System Interface, System Hotkeys and System Diagnostics.
- **The storage opens again after the System was opened with the Storage Codex** (Nexus report).
  With menus that do not pause the game (Skyrim Souls) the System opened on top of the inventory,
  and the chest cannot open over an inventory. The System now waits until the inventory is
  closed, and the hotkey and reward windows treat an unpaused menu as open too
  (`Readiness::GameMenuOpen`).
- **Thu'um Omniscience no longer hands out three quest shouts early** (Nexus request). Call Dragon,
  Summon Durnehviir and Bend Will wait until their quest has taught a word; the next load then
  unlocks the rest. An early Bend Will could free the stones on Solstheim before their quest.
  Characters who already have them keep them.
- **The cape no longer disappears when the cuirass is worn** (Sovereign, Fallen Star,
  Rimebound). Their cuirass records also claimed the cape's slot 46; now only capes do.
- The sword lies the right way round in the inventory: its marker turned it about the wrong
  axis.
- Four effect shaders named a sound that does not exist (`0xD93`, `0xDF8`, `0xDFA`, `0xDFB`):
  a colour had been written into their ambient-sound field. Stormchain crackles on its target
  again, and drawing a blade with Stormchain, Soul Rend or System Breach makes the vanilla
  enchantment sound. The looks do not change.

### Changed
- **The looks of the eight System enchantments were redone**; what they do is unchanged. Divine
  Judgment: white-gold flames that stand on the steel, golden heat drifting through it, and a shaft
  of sunlight on undead. Stormchain: thin blue-white arcs snapping along bare steel, and jagged
  bolts from target to target. Soul Rend: dark blood mist. System Breach: pale fracture lines on
  the weapon and splinters that bend the view on a hit; it has weapon art through Enchantment Art
  Extender now, matched by the new keyword `IsekaiMagicSystemBreach` (`0xDFC`). Bulwark: clear
  glass that bends the view, no outline. Thorncrown: ember-lit briars. Phoenix Heart: glowing
  cracks on the chest that swell with the heartbeat. Voidstep: black smoke, and a closed ring on
  landing. The cyan sparks on every trigger are gone. Smoke takes the light around it, and with
  Open Shaders' particle lights Phoenix Heart lights its surroundings (`ParticleLights`).
  War axe and warhammer effects sit on the head. Records `0xDF6`–`0xE03`
  (`docs/CREATION_KIT_ESP.md`, the 2026-12-22 sections).
- **The True PBR textures are a second archive**, `IsekaiHero-TruePBR-vX.Y.Z.7z`, with the
  `PBRNifPatcher` rules that belong to them. They are most of the size and do nothing without
  PGPatcher and Community Shaders. `package.ps1` builds both archives; its privacy gate walks both
  and now also finds the name in UTF-16 and in any letter case.
- **The Flameforged Oathblade is a new sword, the Sovereign Oathblade.** Steel split around
  running strands of light, a layered pale-gold sun for a guard, and cut stones that glow from inside:
  their light drifts through the facets on an eight-second round, single facets spark, and
  stones and strands pulse together.
  2048² textures, and a second, True PBR set
  (`textures\pbr\isekai\weapons`, with the `PBRNifPatcher` entry PGPatcher needs). With
  Light Placer stone and strands also light what is around them. It is as long as an iron sword now;
  damage 15 instead of 20 and critical 8 instead of 10, just above Daedric.

## [1.1.0] — 2026-12-19

### Added
- **Eight System enchantments in a new Enchant band of the skill tree**, hanging off Arcane
  Omniscience (key 7), each its own one-shot node at 30–40 SP that teaches one enchantment
  for the enchanting table (HERO for six, ASCENDED for System Breach and Phoenix Heart; not
  refundable, like the other knowledge nodes). Weapons: Divine Judgment (sun damage, double
  against undead), Stormchain (shock that jumps to up to three more hostiles), Soul Rend
  (absorbs health and magicka), System Breach (damage that ignores armor and resistances).
  Armor: Bulwark (armor rating and damage reduction), Thorncrown (reflects part of melee damage,
  capped below 100 %), Phoenix Heart (regeneration and a rescue heal at low health once a
  minute), Voidstep (speed, cheaper stamina, no fall damage). Records `0xD91`–`0xDB6` (Part M
  of `docs/CREATION_KIT_ESP.md`); Stormchain, System Breach and the Phoenix rescue run in the
  plugin. Arcane Omniscience does not teach the eight. The Phoenix cooldown survives a reload
  (co-save v17; older versions cannot read a v17 co-save). Self-test rows for the eight and
  the tree.
- **The System speaks.** 67 English lines (ElevenLabs, model `eleven_v4`) at eleven moments:
  binding, the blessing, milestone, System rank rise, new and finished System
  quest, Dormant awakening, reboot, a LETHAL threat, guild promotion and a lost co-save.
  Played through 20 SNDRs `IsekaiVOX_*` (`0xDB7`–`0xDCA`) with the files in
  `Sound\fx\isekai\voice\`. A more important line may cut a minor one, an equal one waits,
  minor lines keep 4 s apart; LETHAL warns once per enemy and at most every 180 s; a load
  drops anything pending and a higher rank in a loaded save stays silent. No line on
  window open, shop or skill-tree purchase, and none on a character level up (the System
  speaks on its own rank rise; the 12 `levelup` takes stay in `IsekaiVOX_levelup`, unused). Switch `SystemVoice` (`[Voice]`, ini and MCM,
  default 1). Self-test row `System voice descriptors N/20 resolved`; `check.mjs` checks the
  descriptors and their files.
- **The System's voice has its own volume slider**, *System Voice* in Settings → Audio
  (SNCT `IsekaiAudioCategorySystemVoice`, `0xDCB`, directly under `_AudioCategoryMaster`).
  The lines first used the game's Voice category, which pauses under every menu, so a line
  waited until the System window closed; now they keep playing in menus. The Voice and
  Effects sliders no longer affect them. The slider is saved only with SSE Engine Fixes'
  `bSaveAddedSoundCategories`; without it it resets to 100 % on restart. `check.mjs` checks
  the category and that all twenty descriptors use it.
- **The System enchantments have their own effects** (CC0 flipbooks and noise textures, credited
  in the README). Divine Judgment's golden flames, Stormchain's violet arcs and Soul Rend's
  dark-red smoke sit on the blade through Enchantment Art Extender (optional; one mesh per weapon
  type, matched by the keywords `IsekaiMagicDivineJudgment`, `IsekaiMagicStormchain`,
  `IsekaiMagicSoulRend` on the effect, so table-made copies get them too). Hits: a violet spark
  shower and a bolt to each Stormchain jump target (0.4 s, fixed reach 800); Soul Rend smoke
  and one stream of soul wisps back to the attacker (it replaces the vanilla absorb beams).
  Armor idles as hit art kept by FXPersist: a faint Bulwark veil, Thorncrown's thorn tendrils,
  Phoenix Heart's embers, Voidstep's mist at the feet; their membranes now 0.1 alpha with
  CC0 noise fills and no shader particles. The plugin plays the moments no record covers:
  Bulwark's cell burst and ground ring and Thorncrown's recoil toward the attacker on a hostile
  hit (each at most once per actor per 0.4 s; heals and self-hits show nothing), the Phoenix
  rescue burst (replacing its shader flash) and the Voidstep landing ring (player, tag
  `JumpLandEnd`). Short light flashes for the rescue and the recoil through Light Placer
  (optional; the FOMOD now installs the `LightPlacer` folder). Every trigger carries a burst of
  small cyan System sparks. Records `0xDCD`–`0xDF2` (Part O of `docs/CREATION_KIT_ESP.md`);
  self-test row `isekai.enchantvfx` (35 of 35 resolved); `check.mjs` refuses an EAE entry that
  names enchantments instead of keywords. Untested in game; test list
  `docs/superpowers/plans/2026-12-04-enchantment-vfx-testlist.md`.

### Fixed
- **Invisible window froze the game at the Greybeards' call** (Nexus bug report). The
  "Dragon Rising" milestone fired during the scripted scene after the first dragon soul and
  opened its reward window over it: the window took the input without being drawn. Reward
  windows (milestones, the Dormant awakening) now wait until no game menu or dialogue is
  open, the game is not paused and the player's controls are not locked, checking once a
  second. The reward itself is still granted at once.
- **Iron Skin added no armor** (Nexus bug report). The node wrote the player's `DamageResist`
  base directly, which never took effect: neither the inventory armor rating nor
  `getav damageresist` changed. It now rides a new ability `System: Iron Skin`
  (MGEF `0xDF4` `IsekaiME_DamageResist`, SPEL `0xDF5` `IsekaiAB_DamageResist`, Peak Value
  Modifier on DamageResist like the vanilla `AbResistDamage`; Part P of
  `docs/CREATION_KIT_ESP.md`). Ranks already bought apply on the next load; a leftover base
  write from the old code is cleared then, so it cannot stack. Self-test now
  expects 10 ability spells.
- **Sticky hotkey** (Nexus bug report): after the System menu, the game could act as if
  the menu modifier (Right Shift) were still held, so S alone reopened the menu. A key
  released while a panel holds UI mode may not report its release; held keys are now
  forgotten on the first input after a panel closes (keys still down re-report at once).
- **Rank-up voice only after closing the menu.** A System rank reached by buying a skill
  tree node was announced only once the menu closed: the rank is checked on the player's
  update tick, which does not run while the panel pauses the game. A purchase or respec
  now checks (and announces) the rank at once.

## [1.0.0] — 2026-11-18

### Added
- **`IsekaiHeroCraft.DebugGrantNext()`**, a Papyrus native for test runs: it pays out the
  next milestone the character is still owed exactly as finishing its quest would (gold
  panel, rewards, co-save). Nothing before reincarnation. Queued for the next frame; the
  log says `Debug grant: requested by script`. Console `completequest` raises no quest event,
  so this is how a test run reaches the milestone payout without playing the quest.
- **The English language template ships**, in `SKSE\Plugins\IsekaiHero\lang\template.txt`
  next to where `lang\<code>.txt` is read. The Nexus page already said it did.
- **A lost co-save is caught instead of greeted as a new character** (Nexus report:
  progress, System and storage gone, the System "recognised" the player again). A save with
  no Isekai record whose character still carries a System ability or a storage chest is
  marked lost: the log says so (`Co-save: no Isekai Hero record, but …`), a HUD line tells
  the player to restore the `.skse` file, the automatic reincarnation is held (the System
  key still starts over on purpose) and the abilities are left on the character, so a save
  made afterwards still shows the loss. The self-test has a `co-save` line (`read (vN)`,
  `none …` or a FAIL on `LOST`), and `State loaded` now names the chest and the record
  version.
- **Adventurers Guild pays System Points** (`src/GuildBridge.cpp`, Nexus request). The
  guild sends SKSE mod events; `AG_MissiveCompleted` (missive, notice, Jarl's bounty) and
  `AG_DungeonCleared` pay rank+1 (E=1 … S=6), `AG_RankChanged` three times that, all times
  `AdventurersGuildPoints` ([AdventurersGuild], ini and MCM, default 1, 0 = off) and the
  reward pace. Only once the System is bound. No link against the guild: without it the
  events never come. Log `GuildBridge: <event> '<what>' rank X -> +N SP`.
- **`AllSpellsExclude`** ([SkillTree], ini only): plugins or single spells
  (`Plugin.esp|0xID`, comma-separated) the every-spell node does not teach (Nexus request).
- **`HarvestsPerAction`** ([Progression], ini and MCM, default 4): picks per profession
  action. Harvesting shared the craft track one for one and paid far faster than any
  station (Nexus feedback); the leftover picks are not saved.
- **The self-test also writes machine-readable lines, and scripts can start it.**
  Every run (after each load, the hotkey, or the new Papyrus native
  `IsekaiHeroCraft.RunSelfTest()`) ends with one `[SELFTEST] isekai.<test-id> PASS|FAIL
  <detail>` line per check and `[SELFTEST] ENDE`, so a test runner can grade a log without
  reading the human table (a warning counts as FAIL there). Two checks are new: `readiness`
  (says whether the character still waits for its reincarnation, refs #36) and `hotkeys
  armed` (every configured keyboard key is in the table the input handler uses, with its
  modifier). Outside the full run, a few events write their own block — the test line, then
  ENDE: the storage chest after open and at close (`storage-chest-after-open`/`-at-close`,
  FAIL when it stands in the player's cell above its sink depth, refs #38), the crafting
  token return (`craft-token-return`, FAIL when a token would not move) and a settings
  reload that changed the hotkey table (`hotkeys-rebind`, refs #37). The line format and
  the sink rule live in the engine-free `src/SelfTestFormat.h` and are unit-tested.
- **Unit tests for the readiness gate and the automatic reincarnation trigger** (refs #36).
  The decisions moved into `src/ReadinessLogic.h`, which has no engine dependency:
  `Evaluate` (blocker order), `ChangeReporter` (one log line per change), `WorldGate`
  (chargen start room) and `DecideTrigger` (the gate order of `TryTrigger`). Behaviour is
  unchanged. `tests/readiness_tests.cpp` pins it down, among others that an already
  reincarnated character never polls readiness — which is why a loaded save logs at most the
  one blocker from the pre-load revert and never `Readiness: ready`. Run with
  `pwsh -NoProfile -File tools/run-unit-tests.ps1` (MSVC Build Tools only, no vcpkg).

### Fixed
- **Loading a save without its co-save deleted the storage chest.** `PruneOrphanChests`
  kept only the chest the state named; with no state it named none and removed the real
  chest with its contents. It now does nothing while no chest is known.
- **Ordinator's "Recycle Materials" no longer duplicates the crafting tokens, and "Fuel the Inferno" no longer burns a dragon soul for them.**
  On menu close the token return moves up to a few hundred materials out of the player's
  inventory into the storage chest. Every move raises `OnItemRemoved` on the player's
  scripts; Ordinator's recycle effect (active while seated at an advanced bench) re-added
  half of them with a "Materials Recycled" message each, and its refund effect counted the
  return as a craft. The DLL now exports the Papyrus native
  `IsekaiHeroCraft.IsStorageTransfer(ObjectReference)` — true when the container is the
  Dimensional Storage chest — and ships `Scripts\IsekaiHeroCraft.pex` plus its source. A
  listener patch passes `akDestContainer` and skips the move. It is keyed on the event's own
  container rather than a "lending now" flag because the queued events can run long after
  the return finished. The Ordinator patch itself is not part of this mod.
- **A changed hotkey takes effect when the MCM closes, not after a restart, and an unmapped key in the MCM now means "no key"** (refs #37).
  Hotkeys were registered once at load while the settings reload on a journal close only
  re-read the inis, so a rebound key kept its old binding until the game restarted. The
  reload now clears the table and rebinds every hotkey from the fresh values, which also
  disarms a key set to 0.
- **The Dimensional Storage chest has nothing left to see** (refs #38). The chest is a real
  reference parked 3000 units below the player, yet players sometimes found it standing
  beside them. Its base record (`IsekaiStorageContainer`, CONT `0xD7A`) now uses
  `meshes/isekai/storage/empty.nif` — a single `BSFadeNode` with no geometry and no
  collision, written byte by byte as a minimal SSE NIF — so wherever the reference ends up,
  nothing shows. The chest's position is now also logged after it opens and closes, so a
  report of it surfacing again says where it actually was.

### Changed
- **The blessing choice asks one thing first: NORMAL or TRANSMIGRATOR.** HERO, ASCENDED,
  DORMANT and CUSTOM sit behind TRANSMIGRATOR with a BACK button (also Escape and pad B).
  Five blessings at once were too much for a first life (Nexus feedback). New strings
  `blessing.chooseStart`, `blessing.transmigrator`, `button.transmigrator`, `button.back`
  replace `blessing.choose`.
- **The whole interface is now drawn by Magelight UI instead of ImGui and PrismaUI.**
  Every screen — the System panels, the skill tree, storage and shop, the blessing choice,
  toasts, banners, the level-up flourish and the threat labels — is one of two HTML/CSS
  pages (`magelight/IsekaiHero/`: `system.html` and `hud.html`, with the shared
  `theme.css`, `common.js` and the per-screen scripts in `screens/`), shipped to
  `Data\Magelight\IsekaiHero\` together with the icons and a build-generated `version.js`
  that lets the plugin check the pages belong to its build. The plugin talks to them over
  Magelight's API (`src/UI/Magelight.cpp`) and drives the HUD from a vtable hook on
  `PlayerCharacter::Update`, so the interface needs no new Address Library IDs and the same
  DLL still serves SE, AE and VR.
- **New look: a holographic "projection".** A translucent cyan window with scanlines, a
  glow and a slight tilt toward the player. Each panel gets its tone from the plugin (spec 7.2):
  gold for the blessing choice, AWAKENED / TRANSCENDED and milestone payouts, red for the
  reboot confirmation, a failing self-test and the SHATTERED button (its Full/Shattered
  question stays cyan), violet for the Dormant path and the Custom builder. The timings carry over
  from the old overlay (toast line 3.2 s, banner 5.5 s, flourish 3.2 s). Threat labels keep
  their four verdicts and the 12-label cap.
- **Magelight UI 1.7.0 or newer is a new requirement.** Without it the mod does not start
  the reincarnation: it writes the reason to its log, shows one note
  (`ui.needsMagelight`) and waits, on every runtime, so a character can never be left
  without a way to choose a blessing.
- **Threat labels in VR are a head-locked scan list** (up to 12 actors, nearest first,
  most dangerous on top) because Magelight cannot pin a view over each moving actor. Flat
  screens keep the labels above heads. VR stays experimental and untested; `docs/VR.md` is
  rewritten for the new route.
- **The FOMOD no longer asks how the interface is drawn.** The PrismaUI option and the
  "Built-in" choice are gone; the installer asks the start behaviour, the threat readings
  and (optionally) the MCM. Icons are installed with the pages under
  `Data\Magelight\IsekaiHero\icons\` instead of `Data\SKSE\Plugins\IsekaiHero\icons\`;
  the self-test checks them there.
- **`package.ps1` stages the complete page set** (pages, theme, shared and screen scripts,
  `version.js`, icons) and `tools/check.mjs` fails when a file a page loads is not staged.
- **A choice the System is waiting for no longer waits unseen, and the controller drives the
  screens by focus.** A decision panel (the blessing choice) that
  loses its window and is not offered again by itself shows one native HUD note naming the
  System-menu key, once per decision. The pad works the pages as keys through Magelight's
  controller layer (d-pad and left stick move the focus, A presses, B closes everything
  but a decision, a right-stick click swaps to a pointer); the ini, the Nexus text and
  `docs/MANUAL_TESTS.md` say so instead of describing the old cursor bridge.
- **The reboot confirmation is no binding decision.** Escape, pad B or a lost window count
  as CANCEL; only an explicit REBOOT reboots. In VR the "choice is waiting" note names the
  `VRMenuButton` when one is set.
- **A finished rebirth now signals other plugins with the `IsekaiHero_RebirthComplete` ModEvent.**
  Sent through `SKSE::GetModCallbackEventSource()` right after the "Reincarnation applied" log
  line, once per rebirth (all three selection paths end in the one `ApplyReincarnation`; a
  save load never reaches it). `strArg` is the blessing's power name (NORMAL / HERO /
  ASCENDED), `numArg` its tier (0 / 1 / 2; a DORMANT start reports NORMAL). The send is queued
  to the main thread, and the log line `RebirthComplete sent: strArg=... numArg=...` marks it.
- **The log names which readiness condition holds the awakening back** (refs #36). The
  ready check moved out of `System.cpp` into `Readiness`, runs the same tests in the same
  order, and now says which one failed (once per change) instead of just "not ready yet".
  When movement controls are the blocker, the raw `enabledControls` mask is logged too.
- **VR startup logs every step between the overlay hook and the PrismaUI view** (refs #35).
  A VR game with `VRInHeadsetLayer = 0` still died silently right after `overlay armed`,
  and nothing after it was logged. The swap-chain probe now logs before creating and after
  releasing its throwaway chain, the module that owns `Present` is named before we patch it
  (anything other than `dxgi.dll` means another plugin hooked it first), the first VR
  `Present` call is logged on the way in and out along with every distinct swap chain (up
  to four), and each call into PrismaUI is marked before it is made.
  *Superseded within this release: the overlay and PrismaUI bridge this logging covered
  were removed, see Removed below.*

### Removed
- **The ImGui overlay, the PrismaUI bridge and view, and the ImGui VR Helper layer.** The
  `Present` hook, the `imgui` dependency, `extern/imgui-vr-helper/`, `prisma-patch/` and the
  PrismaUI installer option are gone. The ini keys `VRInHeadsetLayer` and
  `VRThreatLabelHeight` are retired (an old ini that still has them loads as before), and
  so is the two-button controller chord that came from the VR helper.

## [0.9.0] — 2026-09-17

### Changed
- **The Flameforged Oathblade is out of the shop for now.** Its balance is not settled, so
  the card and the ARMAMENTS shelf it lived on are commented out in `src/Shop.cpp` rather
  than deleted. The ESP record, the mesh, the textures and the icon all still ship — only
  the way to buy one is gone. Putting it back is uncommenting three places there, one line
  in `playground/mock.js`, and regenerating `lang/template.txt`.
- **The System no longer sets your character level** (#29, #17, and the pace half of #32).
  A player reported that there was "no good way to set the difficulty" — enemies were either
  impossible and then trivial, or trivial from the start. Both halves were one fact: the
  blessing set the character level (150 for ASCENDED), Skyrim's levelled lists key off that
  level, and so every scaling enemy was pulled to its ceiling in a single step. The
  attribute grant was derived from the same number, which is why it was worth `+497` per
  stat and why the skill tree's own attribute nodes read as noise beside it.
  The blessing now grants a **body**: Health, Magicka and Stamina are raised *to* a target
  (180 for HERO, 600 for ASCENDED — what the old level worked out to), never past it and
  never twice, so a DORMANT character awakening at level 80 still receives only what they
  are missing. Your skills, attributes and perks make you stronger; the world stays where it
  is. DORMANT is fixed by the same change — it used to jump twice, and the second jump was
  the whole 150.
  ASCENDED's starting System Points drop from 500 to 10. The 500 were marked in the source
  as a test value, and they bought the entire 260-point tree twice over; HERO seeds 5 at a
  2× reward scale, so 4× seeds 10. A tier's advantage is its scale, which is what the design
  always said.
  Eight values move into the ini and the MCM: both skill-tree multipliers and each tier's
  skills, body and starting points. The price multiplier is fixed when a character is
  reincarnated rather than read live, because a respec gives back exactly what was paid and
  could not keep that promise if the price moved underneath the purchase; the strength
  multiplier is live, because node effects are recomputed from scratch on every load.
  **Existing characters** are corrected once on the next load, back to the level they had
  before their blessing. Nothing else is touched — attributes, skills, perks and points all
  stay. A character blessed on this build is marked as needing no correction the moment the
  blessing is applied, so the migration can never mistake an earned level for a granted one.
  A save from before the pre-blessing baseline existed (or a SHATTERED start, which never
  captures one) keeps what it has; REBOOT already says plainly that it cannot hand that body
  back.
  This also removes a reported bug on its way out: the granted level lived on the shared
  ActorBase, so once ASCENDED had written 150 there, loading a save the System had never
  touched left *that* character at 150 and fired level-gated quest mods. There is no grant
  left to write, and what the one-shot migration writes is the character's own earned level
  rather than a ceiling — so the symptom should not appear, even though nothing reverts that
  field.
  **REBOOT** changes with it. It no longer restores a character level: since the blessing
  grants none, the baseline's level is simply what the character had earned by then, and
  writing it back would confiscate every level lived since. It now **refunds the skill
  tree** instead of carrying it over — re-applying the blessing re-reads the price
  multiplier, and a tree bought at the old prices could otherwise be respec'd at the new
  ones. The refund happens first, at the price each node actually cost, and the new prices
  then apply to an empty tree. No points are lost, only their allocation.
- **The threat labels are one line over one underline** (#26). The plate is gone. What it
  drew was the verdict colour three times over — the level badge, the plate's two edges
  and the whole health bar — with magicka blue and stamina green competing underneath;
  four saturated things at once, which is what the report meant by "too many
  high-contrast elements competing". Restyling a plate does not fix a frame that says the
  same thing four ways, so now exactly one element carries colour: the underline, which is
  the health bar and keeps the verdict's colour, so red still means lethal rather than
  low. The level, the name and the health figure share one dim row, the verdict names in a
  word what the bar says in a colour, and the text is outlined rather than backed by a
  panel — which is what lets the panel go away without the name vanishing over snow.
  Nothing was dropped: level, name, health figure, verdict and the resource hairline are
  all still there, and the frame is shorter than it was.
- **Skyrim 1.7.104 support.** The plugin now builds against `alandtse/CommonLibSSE-NG`
  v7.5.4, pulled in as the `extern/CommonLibSSE-NG` submodule, instead of the
  `commonlibsse-ng` vcpkg port. That port still ships CharmedBaryon's 3.7.0 from May 2023,
  and upstream itself marks it unmaintained. It cannot run 1.7: it classifies the runtime
  by minor version, so `1.7` falls through to "SE", and its address library reader only
  knows database formats 1 and 2 while 1.7.99+ ships format 5. One DLL still serves SE, AE
  and VR. What the move required:
  - `RE::DebugNotification` became `RE::SendHUDMessage::ShowHUDMessage`.
  - `BSGraphics::Renderer`'s `data` member is gone; the device, context and swap chain now
    come from `GetDevice()`, `GetRendererDataSingleton()` and `GetCurrentRenderWindow()`.
    The swap chain used to be read from `renderWindows[0]`, which the library warns is not
    necessarily the current window — this fixes that too.
  - VR wands are no longer one `kVRLeft`/`kVRRight` pair but a primary and a secondary per
    headset family; hotkeys now bind across all six.
  - `MenuGuard` grew three vtable layouts. 1.7.99 inserted two virtual functions into
    `MenuEventHandler`, moving `ProcessButton` from slot 05 to 07 (VR has it at 08), so
    CommonLibSSE-NG made the `Process*` methods non-virtual dispatchers — leaving nothing
    to override. The logic sits in a base class and three thin subclasses place the slot;
    the runtime picks one and logs which.

### Added
- **A Mod Configuration Menu, as an optional installer component** (#27). Five pages
  covering 28 of the 32 ini settings, each row carrying the explanation the ini gives it —
  the reported problem was that the settings existed and nobody could find them, so no new
  knobs were added. Requires SkyUI and MCM Helper, which is why it is optional: a player
  happy with the built-in panel installs nothing new and loses nothing.
  - The plugin uses no MCM Helper API. MCM Helper writes a plain ini, and `Config` layers
    it over the shipped one — a key the MCM never mentions falls through to the shipped
    value rather than resetting. Nothing is ever written back.
  - Settings take hold when the journal closes, which is where SkyUI's MCM lives. Hotkeys
    are the exception: they are registered once at load and still need a restart.
  - SkyUI only lists a mod that owns a quest carrying an MCM Helper script, and that was
    the one step waiting on the Creation Kit — which Steam's 2026-09-04 update replaced
    with 1.7.99.0, an editor that dies with an access violation on creating a quest, and
    CKPE has no build for it. So `QUST 0xD90` was written into the plugin directly, every
    field modelled on a plugin whose MCM demonstrably works, matching it in subrecord
    sequence, DNAM, alias fill and VMAD layout. The quest ships in the main plugin while
    its script ships with the optional component, so leaving the component unticked costs
    one Papyrus "cannot open store" line and nothing else.
  - `Language`, the controller buttons and the VR wand button stay ini-only. MCM Helper
    stores engine settings, which have no string type, and the pad buttons are masks the
    keymap control cannot capture. The menu says so on the page where they would have been.
- **The right stick scrolls** (#2). The controller already reached every screen — the left
  stick drives a cursor and A clicks, which covers the panels and the skill-tree canvas
  with one mechanism — but not the skill tree's mastery rail: dragging inside a child
  window pans the tree behind it rather than scrolling the rail, so the one scrollable
  surface in the mod was unreachable without a mouse wheel.
- **The System notices what you actually do** (#30). Two tracks, both off a single setting
  each, and both paying into System Points rather than into new records:
  - **Kill bounties.** Every kill is tallied against the quarry types it matches — the same
    ActorType keywords the objectives use — whether or not an objective is standing. Each
    time a type crosses another multiple of `KillsPerBounty` (50 by default) the System
    pays `KillBountyPoints`. An actor that is honestly two types counts for both.
  - **Professions.** Harvesting, smelting, tanning, smithing, alchemy and enchanting count
    as one track: every `ProfessionActionsPerPoint` of them (25 by default) pays a System
    Point. Taking materials out of the Dimensional Storage at a station does not count —
    a crafted item arrives with no previous container, a withdrawn one carries the chest.
  - The co-save grows to version 15 for the tally and the action count. Older saves load
    with an empty tally, which is the truthful answer rather than a loss.
- **`QuestRewardScale`, so the System's objectives can be made worth more or less** (#32).
  A multiplier on what an objective pays, in the `[Quests]` block, clamped to 0.1..10.0.
  It applies where the payout is snapshotted — when the objective is handed out — so an
  objective already standing keeps the number it was written with and changing the setting
  cannot move a finish line the player is already running at. How often objectives arrive
  was already tunable through `FirstTaskHours` and `TaskIntervalHours`.
- **A public API other SKSE plugins can use** (#28). A versioned pure-virtual interface
  behind an exported `RequestPluginAPI`, the same pattern this mod already consumes from
  PrismaUI. Foreign plugins can read whether the System is active, the tier, points, rank
  and whether the player holds a given skill-tree node, and can grant System Points with an
  attributed source; a state-changed message is dispatched for listeners. Nothing mutates
  structure, and there is no Papyrus surface — the mod stays script-free. Ships as the
  single dependency-free header `include/IsekaiHeroAPI.h`.
- **The Flameforged Oathblade**, the first weapon this mod ships as a mesh rather than as
  code. The mesh is generated geometry converted to a Skyrim NIF with collision, BSX flags
  and an attachment point built from measured numbers rather than copied blocks; the
  pipeline is written up in the
  [asset pipeline repository](https://github.com/dstNr/isekai-asset-pipeline).
  **It cannot be bought in this release** — see *Changed*. The record, the mesh, the
  textures and the icon all ship, so the blade is one console command away, but the shop
  card and the ARMAMENTS shelf it lived on are parked until its numbers are settled.
- A weapon's shop card shows its **damage and critical damage**. `DescribeEffects()` used
  to return early for anything that is not a potion, which would have left a 40-point item
  showing a name and a price and nothing else.
- `tools/icon-cutout.py`, because image models asked for a transparent background paint the
  checkerboard into the pixels instead. It removes only background reachable from the
  border, so highlights inside the subject survive.

### Fixed
- **ESC closes the status panel again.** `DismissSystemWindow` only acted on a panel
  carrying exactly one text choice, in which case it pressed that button. The status
  panel's three buttons are all icon-only and NEW TASK is off unless `QuestRerollButton`
  is set, so the count was zero, the function returned having done nothing, and the press
  fell through to Skyrim's own menu — which is the sound players heard under a panel that
  stayed open. With the reroll button switched on it was worse: ESC fired NEW TASK. A
  single text choice still answers that choice, because that is what dismissing an "OK"
  prompt means; anything else is a view rather than a question and now simply closes.
- **The menu guard really goes to the front of the handler chain now.** Its move only ran
  when `AddHandler` happened to append it last, and the success line was logged either
  way. `MenuControls` queues registrations while it is dispatching and flushes them later,
  so that test could miss and leave the guard mid-chain while the log claimed otherwise.
  It now finds its own index, rotates from there, and logs where it moved from — or logs
  an error if it is not in the chain at all.
- **The VR in-headset layer now ships off, because with it the game crashed on load.** A VR
  player reported that installing this mod alongside ImGuiVRHelper sends Skyrim VR to the
  desktop as the mods finish loading - every time, on a load order of five mods, and
  without writing a crash log. Their two logs place it precisely: without the helper,
  `DrawVRFrame()` returns immediately because no client is connected, and the mod runs and
  the menus work; with it, that same function does real D3D work on every `Present` call.
  The correlation is exact, and it is the only thing that differs.
  The cause is **not** known. The hook is installed by patching the `IDXGISwapChain` vtable
  in `dxgi.dll`, which every swap chain in the process shares, and it does not check which
  one it was called for - so calling into the helper from a frame that is not the game's is
  one candidate among several. A silent exit with no crash log is itself a clue: it points
  at a stack overflow or a fail-fast rather than an ordinary access violation. None of that
  is proof, and there is no VR install here to get proof on.
  So `VRInHeadsetLayer` is a new ini setting, and it is **0**. Off, the mod behaves exactly
  as the working log shows and ImGuiVRHelper can stay installed for other mods; on, you get
  the world-anchored threat labels, the HUD-plane notifications and the B+Y chord, and you
  are the person helping find this. Shipping it on would have handed every VR player a
  guaranteed crash instead.
  Two things came out of the same reading. `Config::Load()` now also runs at
  `kPostPostLoad`: the VR handshake has to happen there (it is the first message after
  every plugin's `kPostLoad`, so the helper is listening whatever order the DLLs loaded
  in), but settings were not read until `kDataLoaded`, so the new gate would only ever have
  seen its compiled default and turning it on would have done nothing. And the VR overlay's
  log line claimed "drawing goes to ImGuiVRHelper" whether or not the helper was installed,
  which in a log from a machine without it reads as a path taken that never was; it now
  says what the hook actually is.
- **`UiScale` now reaches the threat labels in VR** (#26). It was the one surface the
  setting did not cover: the VR path drew its frames at a fixed size. The flat path has
  scaled with both resolution and `UiScale` since 0.8.0, so the 4K complaint behind the
  report does not apply there. The VR scale is clamped so a frame can never grow out of
  its band into the one above it, and distance falloff stays off in VR, where the
  billboard already shrinks in world space. **Untested — there is no VR install here.**
- **A second Dimensional Storage chest no longer appears at your feet when you open it.**
  `Open()` moves the chest into the player's cell and then asked `Is3DLoaded()` on the very
  next line to decide whether the reference was still alive. `MoveTo` updates a reference's
  cell and position at once but hands the 3D attach to the engine's queue, so a perfectly
  healthy chest reads as having none — and every open in a cell it had not been in was
  treated as an orphaned reference, rebuilt, and the fresh one `PlaceObjectAtMe` drops at
  the player's feet is the chest players saw appear. The check never protected the
  activation it was guarding either: the rebuild branch went straight on to activate its
  fresh chest without asking about 3D, and that path worked. A genuinely orphaned
  reference is a disabled or deleted one, which `Open()` and `ResolveChest` still catch —
  that is the cell-reset repair from 0.5.0, and it is unchanged. Contents were never at
  risk: each false rebuild migrated them.
- **The Dimensional Storage is the player's property.** Transferring items in or out while
  standing in an NPC-owned cell — an inn, a shop, a house — was a crime: a bounty, items
  flagged stolen, and witnesses turning hostile, a follower included. A reference that
  carries no owner of its own inherits the owner of the cell it sits in, and `Open()` moves
  the chest into whatever cell the player is standing in, so the storage became the
  innkeeper's. It now carries an explicit `ExtraOwnership` naming the player, applied on
  every access rather than only at creation, so saves that already hold an unowned chest
  are repaired on the next open. Reported on Nexus by two players independently.
  Items already flagged stolen stay flagged: clearing the flag on anything put into the
  storage would make it a laundering machine, which a vanilla container is not.
- **A deleted, empty weapon record left the plugin.** Part K's duplicate `WEAP 0xD8E` was
  deleted in the Creation Kit, which keeps the shell rather than removing it: the plugin
  shipped a record carrying the Deleted flag, no editor ID and a zero-byte body. Not
  cosmetic — the editor loaded it as a weapon and read fields out of a body that was not
  there, which is the `Bad reach value (0.00) found for weapon ''` warning every session
  opened with. The record is gone, the WEAP group and `HEDR`'s record count shrank with it
  (45 → 44), and nothing referenced it.
- `package.ps1` and the FOMOD now carry `meshes\` and `textures\`. Without them the ESP
  would have shipped pointing at a mesh that was not in the archive.

### Notes
- **The repository is public, and the licence now says what it actually grants.** It used
  to offer reuse of everything under `icons/`, 40 files of which are a purchased
  third-party pack. `LICENSE` and the README name the two asset carve-outs separately —
  the sound effects (CC BY 4.0, with their author credited) and the purchased frames — and
  state that the remaining 34 icons are ours under the MIT terms. The generated 3D assets
  are carved out too. The archived Papyrus implementation left `main`; the `papyrus-v1.0`
  tag preserves it whole.
- **The asset pipeline moved to its own repository.** Blender, ComfyUI, Meshy, Outfit
  Studio and BodySlide share nothing with an SKSE plugin but the finished meshes, so the
  specs, the weapon guide, the ComfyUI workflows, the mannequin renderer and the collision
  script now live in
  [dstNr/isekai-asset-pipeline](https://github.com/dstNr/isekai-asset-pipeline). The
  shipped meshes and textures stay here.
- **The compiled MCM script is scrubbed before it ships.** `PapyrusCompiler.exe` stamps the
  Windows account name and the machine name into every `.pex` header, and there is no
  switch for it. The privacy gate caught it on the first packaging run, so
  `tools/pex-scrub.mjs` rewrites those two header strings and verifies the result by
  walking the string table rather than asserting the rewrite was safe. Run it after every
  recompile — the gate says so if it is forgotten.
- The Creation Kit assigned the two new records FormIDs above the ESL ceiling (`0x2311`
  and `0x2313`) and blanked their object bounds. Both were repaired and the failure is
  documented as Part K of `docs/CREATION_KIT_ESP.md`; `tools/check.mjs` is what caught the
  FormIDs.

## [0.8.0] — 2026-08-16

The release where the mod stopped assuming its player sits at a keyboard, reads English,
and looks at a flat screen. It also stopped guessing at what it sells: a potion card now
reads its effects off the potion.

Co-save format **v14** (the REBOOT snapshot). Older saves load untouched; a save written by
this version cannot be read by 0.7.x.

### Added
- **Translations** (#4). Every player-visible string — 335 of them — goes through `L()` /
  `LF()`, with the English text staying in the source as the fallback. Drop a
  `lang/<code>.txt` next to the plugin and set `Language`; anything a translation does not
  cover falls back rather than showing a key.
  - `tools/extract-strings.mjs` harvests the template from the data tables and the web
    view, and **rejects a key it cannot see at build time** — a key built at runtime
    (`L(x ? "a" : "b")`) is invisible to the extractor and would be a string that can never
    be translated. It found one the day it was written.
  - Keys come from an identifier the tables already have (a milestone key, a node key) or
    from a written-out `key` field, never from a slug of the English name. A slug is a rule
    implemented twice — here and in the extractor — and the day the two disagree the
    translation silently dies.
  - **The PrismaUI view translates itself.** The whole table is pushed into the page as
    JSON when the DOM is ready, and its own chrome is HTML, so it needs no round trip.
- **Controller support for the interface** (#2). Hold **LB** and tap **Back** to open the
  System menu; inside a panel the **left stick** moves the cursor, **A** clicks and **B**
  closes. Both bindings are in the ini (`GamepadMenuButton` / `GamepadMenuModifier`, by
  name: `A`, `LB`, `Back`, `DPadUp`, …), and `None` switches the controller off.
  - A cursor rather than ImGui's gamepad focus navigation, deliberately. Focus nav only
    reaches widgets, and the skill tree is a pannable canvas with no widgets in it — a
    controller player would have got the panels and not the tree. One mechanism covers
    every screen.
  - A combination rather than a single button because a controller has none spare: every
    face button, both shoulders and both sticks are bound in vanilla. Holding LB fires its
    own action (a shout) on the way in, which is the price of not stealing a binding.
  - **The hotkey table now keys on the input device as well as the code.** It had to:
    a gamepad button arrives as its XInput mask, and those collide head-on with keyboard
    scan codes — D-pad up is `0x0001` and so is ESCAPE, Start is `0x0010` and so is Q. A
    single map keyed by the bare code would have silently made them the same hotkey.
  - **The PrismaUI patch is covered too**, by the opposite mechanism: PrismaUI hands its
    view the keyboard and mouse but not a controller, so the plugin forwards the pad's
    buttons into the page and the page moves DOM **focus** — D-pad steps through targets,
    A activates, B closes. A page has elements to focus; an ImGui canvas does not. Each
    renderer gets whichever is the cheap answer for it.
- **An interface inside the headset** (#7, #11), through **ImGuiVRHelper** — threat labels
  as world-anchored billboards over the actors they belong to, toasts on the HUD layer, and
  a **B + Y controller chord** that opens the System menu without a keyboard. Untested
  against a real headset; there is none here.
  - `VRThreatLabelHeight` sets how tall a billboard stands in the world, in metres. The
    chord is rebindable through `SKSE\Plugins\IsekaiHero\vrbindings.json`.
  - Two helper clients rather than one: the labels are world quads, the toasts are HUD, and
    the helper treats those as different kinds of client.
- **The shop says what a potion does.** Hovering a card shows its effect list — and the
  list is **read off the form at runtime**, not written into the catalog beside the name.
  Spelling the effects out a second time is a promise the ESP is free to break, which is
  exactly what #24 turned out to be. The effect names arrive already translated by the game.
- **Magicka and stamina on the threat frame** (#25), sharing one thin strip under the health
  bar — magicka blue on the left, stamina green on the right. A full row each made the frame
  half again as tall over every caster, which is what kept this off before; sharing a row
  costs five pixels, so it is on by default now.
- **`IsekaiPoints [n]`**, a console command that grants System Points (default 100,
  negative takes them away). Points come from milestones and nowhere else, so testing the
  skill tree or the shop otherwise meant playing up to whatever was being tested. There is
  no slot to add a console command to in Skyrim, so it takes over an unused developer one;
  the log names which.
  - `DebugPointsKey` in the ini does the same on a key, for the one case the console cannot
    cover: it will not open while one of our own panels owns the screen.
- **`ThreatLabelAimRadius`**, how far off the crosshair an actor may be and still be read.
- **A FOMOD installer**, with the **PrismaUI patch folded into it** — that used to be a
  second download. It costs the archive nothing: the patch is one HTML file plus the same
  74 icons the mod already ships, so the installer points both destinations at one source
  folder. Pictures on the steps, and three questions — interface, start, threat readings.
- **`UiScale`** (default 1.0, clamped 0.5..3.0). One multiplier over everything the mod
  draws, on top of the resolution scaling that was already there — those answer different
  questions. Scaling with resolution keeps the interface the same *apparent* size on a 4K
  screen, which is not the same as whether someone can read it. Asked for by a player with
  impaired vision, and it covers the PrismaUI patch too.
- **REBOOT hands the body back.** It used to say outright that it could not claw back a
  FULL blessing's stats, which made the button half a promise: it re-opened the choice and
  left an ASCENDED physique behind, so "reboot into a Shattered run" changed the label and
  not the character. The mortal is now captured once — level, the 18 skills, base
  Health/Magicka/Stamina — at the moment the first grant is applied, and restored before
  the choice re-opens. Captured once and never overwritten, so a second reboot returns to
  the *original* person rather than to whoever the last blessing made. **This is the
  co-save v14 change.** Nothing is captured where nothing was granted (NORMAL, Shattered, a
  gift-less CUSTOM), and the panel says so instead of pretending.
- **The health figure on the threat label** (#25), centred on the bar — `ThreatLabelNumbers`,
  default on. A bar answers "roughly how much is left"; a fight where it matters whether
  that is 40 or 400 wants the number.

### Changed
- **The aim test measures the whole actor, not its head.** The label hangs over the head, so
  that is what the crosshair was compared against — and at conversational range a person's
  chest is hundreds of pixels below their skull. Aiming at someone's face produced a
  reading and aiming at *them* did not. It now measures against the segment from their feet
  to their head, and the radius above is the sideways tolerance it was always meant to be.
- **The threat frame's level badge is a diamond**, not a disc. Everything else the System
  draws is angular — the plate's own lean, the panels' corner brackets — and the circle was
  the one round thing among it.
- **The installer asks two independent questions** where it used to offer one list of named
  presets. "Alternate start" and "Quiet HUD" were mutually exclusive options in the same
  radio group despite having nothing to do with each other. A FOMOD cannot edit a file, only
  choose one, so the options raise flags and the settings file is picked from the pair.
  - **The "Modlist testing" preset is gone.** Its settings are all one ini line away, and it
    was the one preset that was not about how you want to play.
- **The two restorative potion icons swapped**, so the red bottle is the one that restores
  health (see #24 below).
- **The repo has a LICENSE** (#13): MIT, with the sound effects and the icons carved out —
  those are not ours to relicense. MIT also keeps the ImGui VR Helper route open, since MIT
  code may link an LGPL library without becoming LGPL.

### Fixed
- **The Vigor and Vitality restoratives were the wrong way round** (#24), reported on Nexus.
  Vitality restores health and Vigor restores stamina, which is also what the mod's own
  passive names have always said. The two records swapped their magic effect rather than
  their names, so editor IDs, FormIDs and the shop's catalog are untouched. Which effect is
  which was read out of `Skyrim.esm` rather than taken from the documentation — the
  documentation is where the mistake came from.
- **The storage codex finally does something** (#6, #11). It is used from inside the
  Inventory menu — that is where a potion is always drunk — and the old handler acted
  right there: it called `Open()` straight out of the event, on the event thread, with the
  inventory still on screen. A container menu cannot open over an inventory menu, so the
  whole sequence ran, logged nothing and produced no visible result. It now marks itself
  pending and opens on the next menu close, on the main thread.
  - It opens the **System menu** rather than the chest. The storage is one button inside
    it, so this is strictly more than it did before — and it is the only way in that needs
    no key at all, which is what Skyrim VR and anyone with a colliding hotkey need (#11).
  - Still `StorageCodex = 0` by default, but for a different reason: no longer "it does
    nothing", now "it has not been tested in a running game yet".

- **Threat labels read through walls and terrain** (#23). Reported: a reading on Thadgeir
  inside Falkreath, taken from the road above through both a tree and the ground. The filter
  chain asked mode, distance and projection — and projection only ever answers "is this
  point on screen". A wall is on screen too. It now asks the game's own
  `Actor::HasLineOfSight`, which is what the AI uses to decide whether it can see *you*, so
  the label agrees with the thing it is a label for.
- **A blessing left its level in a save that predates the System** (#21). Reported: new
  character, save before the System runs, take ASCENDED by mistake (level 150), reload the
  earlier save to undo it — and the character is still 150 in a game the System never
  touched, firing level-gated quest mods. The character level is set through
  `actorData.level`, which belongs to the ActorBase and is loaded once per process; a save
  load does not restore it, and the old save carries no record of ours to lower it from.
  Restarting Skyrim cleared it, which was the clue.
- **Crafting materials turned up in the inventory and never left.** Recipes that gate on a
  carried material need one real item in the inventory to become visible, so the plugin
  lends one of each and takes it back when the menu closes. The return list was cleared
  unconditionally — including when there was no chest to return anything to — and a
  forgotten entry is stranded for good, because nothing else in the game knows the item was
  ever on loan. Each station visit lost a few more; one session went from 275 lent tokens
  down to 34, with the difference sitting in the player's pockets. The return is now
  verified by reading the inventory back, and whatever did not move stays on the books.
- **The skill tree closed itself when a mastery node hit Grandmaster** (PrismaUI only). The
  celebration took the view over as if it were a screen of its own, the tree re-push put the
  tree back but not the screen id, and the celebration's own timer then hid the tree the
  player was still using. It is an overlay now, and plays over whatever is on screen.
- **"GRANDMASTER" hung out of its row** in the mastery rail. The tier tag could not shrink
  and could not wrap; it wraps now, which is also the only answer that survives translation
  — every language spells the five tiers a different length.
- **The renderer struct is no longer read under VR**, which is what crashed Skyrim VR on
  startup: `BSGraphics::Renderer`'s layout is flat-screen only. The swap chain is found by
  creating a throwaway one on a hidden window instead.
- **The storage codex finally does something** (#6, #11). It is used from inside the
  Inventory menu — that is where a potion is always drunk — and the old handler acted
  right there: it called `Open()` straight out of the event, on the event thread, with the
  inventory still on screen. A container menu cannot open over an inventory menu, so the
  whole sequence ran, logged nothing and produced no visible result. It now marks itself
  pending and opens on the next menu close, on the main thread.
  - It opens the **System menu** rather than the chest. The storage is one button inside
    it, so this is strictly more than it did before — and it is the only way in that needs
    no key at all, which is what Skyrim VR and anyone with a colliding hotkey need (#11).
  - Still `StorageCodex = 0` by default, but for a different reason: no longer "it does
    nothing", now "it has not been tested in a running game yet".
  - Its item is no longer called "Dimensional Storage" (#5), which is the container's own
    name and made it read as a stray copy of the chest rather than the key to it.

### Security
- **The release archive is checked for the author's real name in full.** The check used to
  look at the DLL only, which is how 0.5.0 shipped a 130 MB `.pdb` with the name in
  thousands of records: the scrub ran, reported clean, and never looked at the file next to
  it. It now walks every staged file before packing, so it cannot be outgrown by adding
  something to the archive.

## [0.7.1] — 2026-08-07

A player-feedback release, and every item in it comes from one report. A tester running
the mod through a modlist reads the same boot sequence on every restart; an alternate
start with a modern-world prologue puts that sequence somewhere it does not belong; and
the threat labels danced over anything that moved.

No save-format change — 0.7.0 saves load untouched.

### Added
- **`AutoStart`** (`[System]`, default 1). Off, the System does not bind itself when the
  player first takes control — it waits for the menu hotkey and boots wherever the player
  is standing when they press it. `TryTrigger`'s cell heuristic can tell a chargen room
  from the world, but nothing can tell an intended prologue from a start gone wrong; this
  hands that one judgement to the player rather than guessing at it per start mod.
  The hotkey already had nothing to show before reincarnation (the status ledger of an
  unbound character is an empty form), so it now runs the boot sequence instead — which
  doubles as a way back in if the automatic trigger ever fails to fire.
- **`TextSpeed`** (`[System]`, default 1.0, clamped 0..20). A multiplier on the typewriter;
  0 types nothing and shows the whole text at once. Applied once, in `ShowSystemWindow`
  before the renderer split, so the built-in panel and the PrismaUI view stay in step.
- **Clicking a panel skips the rest of its reveal**, in both renderers. The buttons are
  hidden until the reveal finishes, so the skip click can never also press one.

### Fixed
- **Threat labels no longer hop about over a moving actor.** They were anchored to
  `worldBound.center + radius * 0.9`, and `worldBound` is recomputed from the current
  *pose*: it swells when a bandit swings, when a wolf leaps, when anything draws a weapon,
  and its centre bobs with every stride — so the label danced around the head instead of
  sitting over it. The anchor is now the 3D root (the actor's placement, which the pose
  hangs off) plus `Actor::GetHeight` (base bounds times scale). Neither term changes with
  animation. The animated bound stays as a fallback for actors whose base object carries
  no usable one. This also steadies the crosshair pick, which projects the same point.

## [0.7.0] — 2026-08-06

The System starts giving you work: kill objectives on its own schedule, threat readings
over the enemies themselves, and a HUD layer to announce both. The ten System potions go
live, the shop grows categories, and the whole UI gets a colour and legibility pass.
Co-save version 13 — existing characters pick everything up on the next load.

### Fixed
- **Two milestones have never granted anything.** *Hitting the Books* (College of
  Winterhold) and *Trinity Restored* (Thieves Guild) both award Shock Resist, but the ESP
  carried ability spells for only eight actor values and Shock Resist was not among them —
  a passive with no ability behind it grants nothing and reports nothing. The ESP now has
  a ninth ability and both pay out, retroactively on the next load for existing characters.
  Found by counting: the milestone table names nine distinct actor values against eight
  abilities, which `tools/check.mjs` now asserts permanently.

### Added
- **The ten System potions are live** — four instant Restoratives (health, magicka,
  stamina, cure disease and poison) and six one-hour Elixirs, sold in the System Shop at
  3 and 6 System Points for ten at a time. Their ESP records now exist, so the cards that
  had been waiting on them appear.
  The built-in shop moved from four columns to six in the same change: eighteen cards at
  four columns produced a 1454px-tall window, taller than a 1080p screen and with no
  scrolling to fall back on.
- **Consistency checks (`node tools/check.mjs`)** and an **in-game self-test**
  (`SelfTestKey` in the ini, off by default). Deliberately not a unit-test suite: every
  translation unit force-includes CommonLibSSE through the PCH and most of the code
  orchestrates game API calls, so unit tests would have caught very little of what
  actually broke. The recurring failure was different — the same data described in two
  places drifting apart, and layout terms that did not all scale together.
  The static checks cover the node table vs. the playground mock, the shop catalog and its
  icons, the status JSON contract across all three layers, zone/tile/label geometry,
  `kVersion` against the highest co-save read gate, save/load field symmetry, and
  `CMakeLists` completeness. The self-test covers what only a running game knows: form
  resolution, **whether every quest target keyword exists in the load order** (a mistyped
  one fails silently), shop deliverability, and hook installation.
- **System Quests** — the System hands out a standing objective ("Slay 25 Draugr") and pays
  System Points for it. This closes an imbalance the shop created: milestones were the only
  *source* of points and there are a finite 79 of them, while the sinks kept growing (skill
  tree, then material packs, gold, potions, and a Dimensional Storage that no longer arrives
  pre-stocked). Quests give points an income that comes from playing.
  - Targets are matched by **keyword**, not by race — `ActorTypeUndead`, `ActorTypeAnimal`,
    `ActorTypeDaedra` and so on. A creature mod's draugr counts without the mod knowing we
    exist, the same semantic-filter approach the skill tree's knowledge unlocks use; a race
    list would go stale the moment anyone installs a creature pack.
  - One objective at a time, and the System keeps its own schedule: the first arrives 12
    game hours into a character's life, each later one a day after the last is finished
    (`FirstTaskHours` / `TaskIntervalHours` in the ini, 0 for "immediately"). An objective
    that is simply there the moment you are reincarnated, and again the second you finish
    one, is a chore list rather than something that happens to you.
  - The **first** objective of a character's life is always the same reachable one (wild
    beasts). Every later one is rolled, never the quarry just finished, and never one the
    character is too low to go and find — no level-4 character is sent after dragons.
  - Counts and payouts scale with character level and are snapshotted when the objective is
    handed over, so levelling mid-hunt cannot move the finish line you are walking towards.
  - A kill counts when the killer is the player **or one of their teammates** (followers,
    summons, reanimated thralls). Strict "player only" reads as broken in play — a poison, a
    rune or a follower's final blow is most of a mage's or a sneak's kills.
  - Announced and tracked the way an MMO does it: a banner when one is handed over, and a
    single line top-centre counting up on each kill that replaces itself rather than
    stacking. The status panel carries the full objective.
  - A **NEW TASK** button that re-rolls the objective on the spot exists behind
    `QuestRerollButton` in the ini, off by default. It is a testing tool, not a feature:
    free and instant, it walks straight around the schedule the objectives are supposed to
    arrive on. `docs/MANUAL_TESTS.md` turns it on.
  - Co-save version 13 (the objective, its snapshotted target and payout, the clock and how
    many objectives this character has had), appended behind version gates like every field
    since v3. **Existing characters pick up an objective on the next load** — no reboot, no
    new game.
- **Five new repeatable skill-tree nodes**, closing the resistance/regen gaps a player
  pointed out (fire and frost resist existed, shock resist didn't): **Storm Ward**
  (Shock Resist), **Warded Mind** (Magic Resist), **Arcane Absorption** (Spell
  Absorption), **Iron Skin** (Armor Rating) and **Rapid Recovery** (Health/Magicka/
  Stamina regeneration). Same utility-rail rules as Fleet of Foot and friends — NORMAL
  tier, no prerequisites.
- **Mastery tiers** for every utility-rail stat (Beast of Burden, Fleet of Foot,
  Enduring Vigor and the five above): capped at 10 ranks, split into 5 named tiers
  (Novice through Grandmaster, 2 ranks each) with the price rising per tier instead of
  staying flat. Reaching Grandmaster fires the same flourish (rings, title punch,
  sound) a milestone gets. Earlier builds left these uncapped — buying the same node
  forever read as a shop, not a skill tree; a real, celebrated finish line reads as
  actual progression. Perk Synthesis is unaffected (a flat SP-to-perk-point exchange,
  not a stat to master). Both renderers show the tier on the node (a roman-numeral
  badge/pip escalating bronze to gold) and in its tooltip.
- **Scrollable utility rail** (both renderers): the rail no longer lays out nodes at a
  fixed height that silently overflowed past the window once enough of them existed —
  it now scrolls, so future additions don't need the whole rail re-tuned.

- **System Rank** in the status panel (both renderers): a derived E through S label next
  to the tier, computed from milestones earned, character level and System Points ever
  invested in the tree. No new state — a pure readout, the same isekai/tower-climbing
  "what rank am I" every save already has the numbers for.
- **Threat labels** — the signature "Observation"/"Appraisal" isekai move, floating over
  the actor itself: a colour-coded TRIVIAL / MANAGEABLE / DANGEROUS / LETHAL from the level
  difference, shrinking and dimming with distance.
  - This replaces the **System Analysis** node and its `V` hotkey, both removed. Gating a
    threat read behind a purchase and a key press is backwards for something you want to
    know *before* you commit to a fight — by the time you have pressed a key and read a
    panel, the decision has been made for you. A save that bought the node has its 10
    System Points refunded on the next load.
  - By default the labels appear on what you are **aiming at** and on whatever is
    **actually fighting you** (`ThreatLabelTargets = aggro`). `hostile` restores the older
    behaviour of marking every enemy in range whether or not it has noticed you; `all` adds
    townspeople; `crosshair` is aim only. `ThreatLabelKey` (default `F10`) switches the whole
    display off and on mid-session.
  - Drawn as a **target frame**: an angular plate leaning right, the level in a disc on the
    left, the name over a health bar, the verdict closing the right end. Text is outlined
    rather than boxed — an outline is what keeps small text readable over grass or snow
    without putting a rectangle on the screen.
  - SE/AE only — they are drawn by the same ImGui overlay as the mod's panels, which Skyrim
    VR does not get.
- **System Shop** — a third icon button in the status panel, next to Skill Tree and
  Storage: spend System Points on filled soul gems (Grand ×1, Common ×5) or gold ×1000,
  delivered straight into the Dimensional Storage. Gives points a second place to go once
  the tree is bought out, so they never stop mattering.
- **Storage codex** — a physical fallback to open the Dimensional Storage: the
  `IsekaiStorageToken` item already sat unused in the ESP; using it from the inventory now
  opens the chest directly, table-free, no System panel needed. It never runs out (the
  same token is handed straight back) and every reincarnated soul is granted one — on
  reincarnation, and backfilled on load for saves from before this existed.

### Changed
- **Every icon stands on a lit plate.** Measured, not guessed: the art is transparent-backed
  but dark-bodied (average 38-60 of 255 across its opaque pixels), so on a navy panel only
  the cyan edges survived and each icon read as a few floating strokes. The built-in
  renderer can only change what is behind — ImGui's image tint multiplies, so it darkens and
  never lifts — so both renderers now put a lit plate under every icon, and the web view
  additionally lifts the art itself. Two rules were actively dimming icons on the darkest
  surfaces in the UI and are gone.
- **The System panels read in colour**, in both renderers. The panel body was one flat
  wall of text in which the numbers you opened it for were no easier to find than the
  words around them. Row labels are now the System's cyan and their values stay bright,
  and a heading standing on its own is an accent line. The rule comes from the text's own
  shape — a short all-caps run before a column gap is a label — rather than from markup:
  one string feeds both renderers, so anything else would have to be understood by both.
- **The System Rank is a block, not a line**: the crest in the built-in status header now
  carries the rank spelled out beside it, and the web view's rank letter is no longer
  white. Both use the same ramp, the one every ranked game has trained people to read —
  steel at E, the System's cyan at C, gold at S. Written once per renderer because
  neither can read the other's, and compared by `tools/check.mjs` so they cannot drift:
  two screens showing one character's rank in different colours would be worse than
  neither being coloured at all.
- **Panel buttons stack their icon above the label** in both renderers when a row is too
  crowded for both side by side. Five blessing choices split the panel five ways, and an
  icon beside a letter-spaced "ASCENDED" does not fit in a fifth of it — the built-in UI
  had started dropping the icons entirely, and the web view drew the label under the icon
  and off the edge of the button.
- **Skill tree redesigned** in both renderers, after the old one read as "23 identical
  dark tiles in a spider web":
  - **Named zones.** Nodes now declare a `SkillTree::Zone` (CORE / MIGHT / ARCANA /
    SHADOW / MASTERY) and each branch is drawn inside its own tinted, labelled frame.
    The three branches existed only in the source's section comments before; nothing on
    screen grouped them.
  - **Always-on node names.** Every graph tile carries its name underneath. Finding out
    what a node was previously meant hovering it, one at a time.
  - **Size hierarchy** via `Node::scale`: the hub, the World Tree capstone and the four
    Omniscience gifts are drawn larger, so the tree's landmarks read as landmarks
    instead of as another +100 Health leaf.
  - **Fitted layout.** Both renderers now scale and centre the node coordinates into the
    available box rather than using them as literal offsets, so the graph fills the
    window instead of leaving a third of it empty, and the table can be re-arranged
    without re-tuning against a window size.
  - **The mastery rail became rows**: icon, stat name, ten rank pips grouped into the
    five tiers, and the current tier — a column of bare icons said nothing about what
    any of them did or how far along it was.
- **The System Shop is its own screen** instead of the generic dialog panel with text
  buttons: item cards with icon, quantity, price and a Buy button, the balance in the
  header, and unaffordable entries visibly out of reach but still readable (the price is
  what you are saving up for). Purchases refresh in place. The catalog moved into
  `Shop::Catalog()`/`Shop::Buy()` so the web patch and the built-in UI offer exactly the
  same goods at the same prices, rather than each hardcoding a button list.
- **The Dimensional Storage now starts empty, for every blessing.** It used to arrive
  pre-stocked for a HERO/ASCENDED starting gift, and every load quietly topped it up with
  any material type it was missing. Both are gone: the chest is filled through the shop's
  new **material packs** instead, so its contents are something you chose to spend System
  Points on. HERO and ASCENDED still get there sooner — their reward scale multiplies
  point income — but nothing is handed over unearned.
  **Existing saves keep whatever their chest already holds**; they simply stop gaining
  new material types on load.
- **Shop catalog rebuilt around material packs**: Smithing / Alchemy / Soul Gems, each in
  a small and a large size (the large one is five times the materials for three times the
  price), plus gold in two sizes — eight cards, and both renderers now wrap them into
  rows. Quantities are *per material type*, and the packs are the same three sweeps the
  chest used to be stocked from, so there is still only one definition of what counts as a
  smithing material. The individual Grand/Common soul gem entries are gone, replaced by
  the soul gem packs.
  Prices are deliberately low — 5 System Points for a pack, 15 for a crate, so kitting out
  all three categories costs 45 and fits inside a starting blessing. Two things set that:
  the chest used to hold 500 x the reward scale of every material for free (2000 of each
  at ASCENDED), so a paid pack has to land in the same league or the change reads as a
  nerf; and points are genuinely scarce — a full ASCENDED run earns roughly 550 on top of
  its 500 starting points while the skill tree alone can absorb ~1170. The shop must not
  compete with the tree for them.
  Icon art for the eight cards is not included — see `docs/SHOP_ICON_PROMPTS.md`; cards
  render without an image until the files exist.
- `UI::IsSystemScreenOpen()` replaces the hand-written
  `IsSystemWindowOpen() || IsSkillTreeOpen()` in the four "don't act over a live screen"
  guards. Each new screen previously had to be remembered at every call site — and the
  new shop window was in fact missed at all four until this existed.
- `Storage::Available()`'s doc comment corrected — it has never required a HERO/ASCENDED
  blessing (NORMAL gets the same empty storage as a stash); the comment just said so.
  Noticed while giving the Shop the same gate. No behaviour change.

## [0.6.1] — 2026-07-28

A small follow-up to 0.6.0: a VR bug introduced by 0.6.0's own VR fix, a performance pass
on the PrismaUI menu, and save hygiene for the storage chest. No save format change.

### Fixed
- **The System hotkey did nothing in Skyrim VR.** 0.6.0's fix for the VR overlay crash
  skipped the whole `Overlay::Install` function in VR — including the input registration
  that makes the hotkey fire at all, which happened to sit after the early return. So VR
  loaded and ran, but the System menu never opened on keypress. Input registration now
  runs before the VR check; only the crash-prone swap-chain hook is still skipped in VR.
- **Dimensional Storage no longer leaves orphaned chest references behind.** When the
  storage's hidden container was rebuilt after a cell reset, the old reference was only
  disabled, so a long save could accumulate several dormant husks (save bloat, and the
  kind of "unattached" entries a save cleaner like ReSaver flags). Rebuilds now delete
  the old reference, and any husks left by earlier builds are swept on load.

### Changed
- **Reduced heavy CSS effects in the PrismaUI menu** (masks, stacked shadows, gradients)
  that PrismaUI's own performance notes flag as costly on its CPU renderer. The menu
  looks the same at a glance but repaints (opening a panel, hovering, the flourish) cost
  noticeably less, for steadier framerates.

## [0.6.0] — 2026-07-27

A big content-and-polish release on top of 0.5.x: a fully configurable blessing, a
proper status dashboard, a way to re-choose your path mid-run, optional AI-NPC
integration, and the groundwork for Skyrim VR — plus a fix for the character level
resetting on load. Save-safe: existing saves keep everything and derive the new fields
from their tier.

### Added
- **"Custom" blessing.** A fifth path that unbundles the tier into three independent
  dials — starting gift, reward pace and skill-tree depth, each NORMAL/HERO/ASCENDED —
  chosen one at a time. Lets you build, say, "the whole skill tree open but a normal
  start and normal rewards"; it self-balances because nodes are still bought with System
  Points earned at your chosen pace. Presets are unchanged. Save format is now v10
  (existing saves derive the new fields from their tier, so they behave exactly as
  before).
- **Dedicated PrismaUI status screen.** With the PrismaUI patch the System status is now
  its own dashboard — tier header with an awakening badge and the Skill Tree / Storage
  icon buttons, milestone/System-Point tiles, an attunements grid and a scrolling titles
  ledger (bounded, so it stays on screen even with every milestone earned) — instead of
  the plain monospace text the generic panel showed. Reboot and Close sit in the footer
  (Reboot two-click). The built-in ImGui ledger is unchanged.
- **"Reboot System" button** in the status panel: re-opens the blessing choice on an
  existing character (e.g. Hero → a Shattered Dormant run) without the fragile
  uninstall/reinstall dance. Two-click confirm; milestones, skill tree and System Points
  are kept. Stats a previous *Full* blessing already handed out are not clawed back.
- **Optional SkyrimNet integration — experimental, untested** (AI-driven NPCs): when
  SkyrimNet is installed, the mod pushes the player's System status — reincarnation,
  tier, each milestone — as persistent world-knowledge so AI NPCs can react to the isekai
  premise. One-way, soft-detected, does nothing without SkyrimNet, toggle in the ini.
  **Not yet verified in-game with SkyrimNet running** (like the VR support below); it is
  inert for anyone without SkyrimNet, so it cannot affect other setups.

### Fixed
- **Character level no longer drops to 1 after a load.** The blessing's level (e.g. 150
  for a full ASCENDED) is stored on the player's actor base, which does not persist for
  the player — so it reverted on load. It is now re-asserted from the save's memory on
  every load, the same way the passives are. (The rest of the blessing — skills,
  attributes, perks, gold — always persisted; only the level number was affected.)
- **Skyrim VR no longer crashes on load.** The ImGui overlay hooked the desktop swap
  chain, which is invalid on the VR renderer — it now skips that hook in VR. In VR all
  UI goes through the PrismaUI patch (needs PrismaUI's 1.5.0 VR build); the reincarnation
  prompt is held rather than stranding the character when no VR UI is available.
- **VR form resolution.** Our spells/sounds/storage container resolved to null in VR;
  they now resolve via the plugin's partial index, the way the form dump already did.

## [0.5.1] — 2026-07-26

A small follow-up to 0.5.0, both fixes in the PrismaUI path. No save format change.

### Fixed
- **The level-up sting is no longer swallowed under PrismaUI.** Closing a System
  panel takes the game out of menu-pause, and the engine's resume pass discards any
  sound started in that same frame — so the reincarnation/milestone sting never
  reached the speakers. Sounds that follow a panel closing now play just past the
  unpause frame. (The built-in ImGui UI never paused, so it was never affected.)
- **Higher, steadier FPS while the System menu is open (PrismaUI).** Two UI accents
  animated continuously — a sweep under the section headers and a pulsing ring on
  every affordable node — which kept the web renderer repainting the whole view every
  frame. Both are now static; the menu looks the same at rest but lets the renderer
  idle, so the framerate holds.

### Internal
- The developer's real name is no longer embedded in the shipped DLL (SKSE author
  field, PDB path, source-path strings) and the debug `.pdb` is no longer packaged.
  No player-facing effect.

## [0.5.0] — 2026-07-24

Acting on a detailed player report: more ways to play, more to spend points on, an
optional web UI, and a couple of quality-of-life fixes. Save-safe — an existing save
keeps its blessing, nodes and points; the new fields default cleanly on load.

### Added
- **"Shattered" awakening for HERO and ASCENDED.** After choosing the blessing you
  now choose how you receive it. **Full** is the blessing as before — skills, level
  and fortune granted at once. **Shattered** keeps the tier's payoff (the ×2 / ×4
  reward pace and the deeper skill tree it unlocks) but takes **no** flat starting
  grant: you begin at the same mortal floor as NORMAL and earn every step. Higher
  ceiling, same floor — for players who want the power but want to work for it.
- **"Dormant" blessing — the System grows with you.** A fourth choice at rebirth: the
  blessing sleeps instead of being taken. You begin as an ordinary mortal, and the
  System wakes on its own — to **HERO at level 25**, then to **ASCENDED at level 80**,
  each with its own awakening. Nothing is handed to you early and nothing is sealed
  away for good: the deeper skill-tree nodes open as you grow into them, and their
  tooltip names the level they awaken at rather than a rebirth you cannot take back.
  Combines with the Full/Shattered question above — **Dormant + Shattered** grows only
  the System's reach (reward pace, tree depth) and never hands over a grant at all.
  Thresholds are configurable (`[Dormant]` in the ini).
- **Skill-tree respec.** A **Respec** button in the tree refunds the System Points spent
  on stat nodes (attributes, Thu'um cooldown, move speed) and reverts their effects; it
  asks for a second click to confirm and hides itself when there is nothing to refund.
  The four *Omniscience* unlocks and *Perk Synthesis* are deliberately **not** refunded —
  the System cannot un-teach a shout you already know, and those perk points are long
  since spent in your perk trees. (Vanilla perks are out of scope; dedicated respec mods
  handle those.)
- **Repeatable utility nodes in the skill tree.** Three new NORMAL-tier nodes you can
  buy again and again, so there is always something to spend System Points on:
  **Fleet of Foot** (+3% move speed per rank, up to +30%), **Beast of Burden**
  (+25 carry weight per rank) and **Enduring Vigor** (+25 Health/Magicka/Stamina per
  rank). Each purchase shows its current rank. (No attack-speed node — that road is
  a well-known source of animation and mod conflicts.)
- **Optional settings ini** (`Data/SKSE/Plugins/IsekaiHero.ini`) — ships with defaults,
  safe to delete.
  - **`HideSealedNodes`** — hide skill-tree nodes gated above your rebirth tier instead
    of showing them greyed with a "requires HERO/ASCENDED" hint.
  - **`[Dormant]`** — `DormantHeroLevel` (25) and `DormantAscendedLevel` (80), the levels
    at which a dormant blessing wakes. Changing them affects a running save.
  - **Remappable System-menu hotkey** (`[Hotkey]`): `SystemMenuKey` and
    `SystemMenuModifier` take any DirectInput scan code (hex or decimal; modifier `0` =
    none). Default unchanged — Right Shift + S. The ini lists the common codes.
- **Optional PrismaUI UI patch.** A separate download renders the **whole** Isekai UI —
  the skill tree, the System dialog panels (blessing/awakening choice, the status
  ledger, milestone payouts) and the level-up flourish — as an HTML/CSS view through
  the [PrismaUI](https://www.prismaui.dev) framework instead of the built-in ImGui one.
  The base mod's DLL auto-detects at load: with PrismaUI **and** the patch's view files
  both present the web UI is used; otherwise it falls back to ImGui, always safe. UI
  data stays single-source in the plugin (handed to the view as JSON, clicks call back
  into the same logic) — nothing to keep in sync by hand.
  - Patch archive: `IsekaiHero-PrismaUI-Patch-v*.7z` (just the view files under
    `Data/PrismaUI/views/IsekaiHero/`). No extra DLL.
  - Player requirements for the patch:
    **[PrismaUI](https://www.nexusmods.com/skyrimspecialedition/mods/148718)** and
    **Media Keys Fix** (PrismaUI's own dependency). The base mod needs neither.

### Fixed
- **The System hotkey no longer fires while a menu is open.** Right Shift + S used to
  pop the panel open mid-typing — searching an inventory for "Salmon", entering a
  console command. It now stays quiet whenever a menu has the keyboard.

## [0.4.0] — 2026-07-23

Crafting now holds up inside a full overhaul stack, and the Dimensional Storage
survives a long playthrough. Save-safe: existing chests are repaired and topped up
on load; no save format change.

### Added
- **Recipes gated behind "do you carry this material" now show up.** Crafting
  overhauls like Complete Crafting Overhaul Remastered hide a recipe until you hold
  one of its components — a check the game reads straight off your real inventory,
  which no material-count hook can reach. When you step up to a forge/tanning
  rack/smelter/grindstone the storage now lends a single unit of each stored recipe
  material you lack, so the recipe appears; the full stock is still shown and spent
  from the chest, and the loaner goes back when you leave. One item per type, not
  stacks — no event flood. (Same trick Workbench Containers uses, done in-engine.)
- **Other mods' pre-craft prompts see the storage too.** An "empower this
  enchantment with a flawless gem?" prompt (e.g. Thaumaturgy) reads your carried
  inventory before the menu opens; the enchanter now lends stored gems the same way,
  so those prompts offer what's in the Dimensional Storage.
- **DLC and add-on crafting materials are stocked.** Materials are drawn from what
  recipes actually require, so DLC components come along — chitin plate, netch
  leather, corkbulb root and the rest of Solstheim's smithing/alchemy set. Existing
  chests gain them on load without a fresh start.

### Fixed
- **Storage that stopped opening after a long questline is repaired.** Finishing the
  Dragonborn main quest (many in-game days without opening the chest) let a cell
  reset leave the storage's hidden container disabled — clicking it just dropped you
  back to the game. It now detects an orphaned container and rebuilds it, **keeping
  every stored item**. Hardened against any cell-reset scenario, not just that one.
- **No more endless bear traps / stutter after visiting a station.** Lending scripted
  modded materials (a craftable bear trap, a campfire kit) tripped their
  "container changed" scripts into spawning copies of themselves. Everything the
  storage moves or stocks is now limited to the official masters (Skyrim + DLC),
  which carry no such scripts — the requested DLC materials still come through, since
  DLC *is* official.
- **Materials are reliably available at every station again.** A thread-safety rework
  of the in-place crafting hooks fixed a case where the storage's materials were
  counted but not offered, and removed two count hooks that never actually reached
  the recipe/prompt code they were meant for.

## [0.3.1] — 2026-07-17

Follow-up fixes to the crafting rework. No save format change.

### Fixed
- **Other mods' pre-craft checks now see the Dimensional Storage.** Scripts and
  recipe conditions read a different item-count path (`PlayerCharacter::GetItemCount`)
  than the crafting menu does, so anything gated on "do you have this material" only
  saw your carried inventory. Two symptoms this fixes:
  - Enchantment "empower" prompts (e.g. spend a flawless gem) now offer gems that
    live in the storage.
  - Crafting overhauls that hide recipes behind an item-in-inventory condition no
    longer hide the ones whose materials are in the storage. The count hook is scoped
    to crafting stations, so nothing changes elsewhere.
- **No more duplicate enchantments at the table.** "Arcane Omniscience" marked every
  same-named base enchantment known, listing an effect several times. It now keeps one
  per name (harmless — applied strength scales with your skill, not the base form).

## [0.3.0] — 2026-07-17

Crafting reworked to read the Dimensional Storage in place, and the storage stock
completed. Save-safe: existing chests are topped up on load; no save format change.

### Added
- **Zero-transfer crafting.** Crafting stations now read *and consume* the
  Dimensional Storage directly — nothing is shuttled into your inventory, so there
  is no script-event lag and no timing race. Covers the whole forge family
  (smithing, tempering, smelting, tanning), alchemy, and enchanting. Materials are
  hooked in place only while you stand at a station; everything else is untouched.
  (Technique adapted from [SCIE](https://github.com/ohfor/scie), MIT.)
- **Every filled soul gem in storage**, black included — enumerated from the game
  data so none is missed. Older chests are brought up to the full set on load.

### Fixed
- **All material types are available at every station.** The old lending filtered
  by item type, so ingredient-based recipes (e.g. Daedra Hearts for Daedric
  smithing) had no materials at the forge. The in-place hooks don't filter — if it
  is in the chest, the recipe can use it.
- Crafting no longer stutters when opening a station in a heavily scripted load
  order (no more mass item shuffling).

## [0.2.1] — 2026-07-17

Shout unlocking, fixed properly. No save changes — an existing save loads as-is
(shouts already added to a save by 0.2.0 stay in the menu; a fresh character sees
the clean, corrected list).

### Fixed
- **"All shouts" now actually makes them usable.** Thu'um Omniscience added the
  shouts to the menu but the words stayed locked and could not even be unlocked
  with dragon souls — the word-unlock call was a no-op on some setups. The word's
  `kKnown` flag is now set directly (the same mechanism that already works for
  enchantments), so every learned word is immediately usable, no soul needed.
- **Only real player dragon shouts are unlocked now.** The unlock filters to
  described, three-word Thu'um and excludes the non-player forms that used to slip
  in: racial/beast greater powers (Battle Cry, Voice of the Emperor, Beast Tongue,
  the werewolf howls), the dragon-AI copies (`Dragon Unrelenting Force` and kin,
  while the real `Dragon Aspect` is kept), and the "for DRAGONS only" variants.

## [0.2.0] — 2026-07-17

The first round of full-modlist testing and feedback. Save-safe: existing saves
carry over cleanly — every skill node you already unlocked stays unlocked (the new
tier gate only limits *new* purchases), and existing storage chests are never
touched on load.

### Added
- **Dimensional Storage for NORMAL souls.** Every reincarnated soul now gets the
  pocket dimension — panel button, chest, automatic crafting-station lending.
  NORMAL receives it **empty**, as a personal stash to fill; HERO and ASCENDED
  remain pre-stocked (blessing-scaled).
- **Safe mid-playthrough installation.** Add the mod to an existing save and the
  System boots on the next load: pick your blessing, and every milestone quest you
  already completed is recognised and rewarded retroactively.
- **Nexus header image** and an AI-usage disclaimer in the mod description.

### Changed
- **The skill tree now deepens with your rebirth tier.** NORMAL walks the
  self-made half (stats, resistances, Perk Synthesis, faster Thu'um). HERO
  additionally unlocks the four **Omniscience** gifts (shouts, enchantments,
  ingredients, spells). ASCENDED additionally unlocks the **World Tree** capstone.
  Sealed nodes stay visible but greyed, with a "requires HERO/ASCENDED rebirth"
  hint — one shared graph, no duplicate tables.
- **System menu hotkey moved to Right Shift + S** ("S" for System; was RShift+F10),
  to stay clear of contested keys in large modlists.
- **Blessings only ever raise stats.** On an existing save an established character
  never loses levels, skills or perks; attribute bonuses count only the levels
  actually gained.

### Fixed
- **Perk points are read unsigned — the cap is 255, not 127.** A character with 200+
  banked perk points used to display as a negative number in the tree; the ASCENDED
  blessing now grants a genuine full pool.
- **No milestone rewards before the reincarnation intro.** Alternate-start mods that
  auto-complete early main-quest stages no longer trigger payouts before the System
  is bound.
- **Reincarnation waits for the game world.** In character-creation rooms (e.g. NYA)
  the System now holds until you actually enter the world instead of firing in the
  creation room.

## [0.1.0] — 2026-07-16

Initial release — the native SKSE C++ / CommonLibSSE-NG rewrite with its own
ImGui UI (the archived Papyrus original lives under `papyrus/`, git tag
`papyrus-v1.0`).

### Added
- **Reincarnation on first control**, start-mod independent (vanilla, `coc`,
  Alternate Start, Skyrim Unbound) with a paced `[ SYSTEM ]` boot sequence.
- **Three blessings** — NORMAL / HERO / ASCENDED — that scale every reward
  ×1 / ×2 / ×4 for the whole run.
- **79 quest milestones** across the main quest, Companions, College, Thieves
  Guild, Dark Brotherhood, Civil War, Dawnguard and Dragonborn — each paying a
  passive stat bonus, System Points, and dragon souls / perk points on the big
  beats. Already-completed quests are recognised retroactively.
- **Passives as real abilities**, aggregated under Active Effects and recomputed
  from scratch on every load.
- **System skill tree** with **mod-aware knowledge unlocks** spanning the entire
  load order (all shouts, enchantments, ingredient effects and spells), plus a
  repeatable **Perk Synthesis** node (1 System Point → 5 perk points).
- **Dimensional Storage** whose contents are automatically available at crafting
  stations — station-aware, so the forge never shuttles alchemy ingredients.
- **Custom ImGui UI** in a Solo-Leveling look and **custom sound effects** routed
  through the game's audio system.
- **ESL-flagged plugin** that overrides nothing — load-order position is irrelevant.

[1.0.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v1.0.0
[0.9.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.9.0
[0.8.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.8.0
[0.7.1]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.7.1
[0.7.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.7.0
[0.6.1]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.6.1
[0.6.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.6.0
[0.5.1]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.5.1
[0.5.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.5.0
[0.4.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.4.0
[0.3.1]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.3.1
[0.3.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.3.0
[0.2.1]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.2.1
[0.2.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.2.0
[0.1.0]: https://github.com/dstNr/isekai-hero-skyrim/releases/tag/v0.1.0
