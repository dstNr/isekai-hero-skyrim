What is uploaded to Nexus as **2.0.0**.

2.0.0 fills the System Shop with four armour sets and five weapons made for this mod, gives the
eight System enchantments new looks, and fixes three reports from Nexus (the blank Hotkeys page,
the storage behind the Storage Codex, quest shouts taught too early). Nexus goes from 1.0.0
straight to this version, so players there also get everything from 1.1.0.

**Requirements unchanged:** Magelight UI 1.7.0 or newer, SKSE64, Address Library. New:
**the armour sets need Faster HDT-SMP**, without it cloth, capes, disc and ring do not follow the
wearer; the rest of the mod does not need it. Optional for the armour: RaceMenu (height of the
heels), BodySlide with CBBE 3BA or HIMBO. Where the women's armour shows skin it uses the
texture layout of CBBE. Light Placer has to be 4.0 or newer for the armour's lights.

**Saves carry over from 1.0.0 and 1.1.0.** The co-save stays at version 17; 1.0.0 cannot read it.

Archives:

- `IsekaiHero-v2.0.0.7z`: the mod, one FOMOD with the optional MCM and the optional shop goods
  from other mods.
- `IsekaiHero-TruePBR-v2.0.0.7z`, optional: the True PBR textures of armour and weapons, for
  PGPatcher and Community Shaders.

**Test status.** The unit tests and the consistency check (`check.mjs`) pass, and the mod loads in
a modlist of about 2900 plugins on 1.6.1170 with all 40 self-test rows passed. Not yet played
through in game:

- the new looks of the enchantments
- the three fixes, and the four of 1.1.0
- Allure Omniscience
- anything in a VR headset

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
