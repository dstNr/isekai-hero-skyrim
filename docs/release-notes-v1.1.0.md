What is uploaded to Nexus as **1.1.0**.

1.1.0 gives the System a voice and eight enchantments of its own, and fixes the four bugs
reported since 1.0.0 (the invisible window at the Greybeards' call, Iron Skin, the sticky
menu key, the late rank announcement).

**Requirements unchanged:** Magelight UI 1.7.0 or newer, SKSE64, Address Library. New and
optional: [Enchantment Art Extender](https://www.nexusmods.com/skyrimspecialedition/mods/105492)
for the weapon looks, [Light Placer](https://www.nexusmods.com/skyrimspecialedition/mods/127557)
for the light flashes.

**Saves carry over from 1.0.0, one way.** The co-save moves to version 17 (the Phoenix
Heart cooldown). A save written by 1.1.0 is not read by 1.0.0.

Archive: `IsekaiHero-v1.1.0.7z`, one FOMOD with the main mod and the optional MCM.

**Test status.** Built and checked: the unit tests and the consistency check (`check.mjs`)
pass. Not yet confirmed in game:

- the enchantments' effects ([test list](https://github.com/dstNr/isekai-hero-skyrim/blob/main/docs/superpowers/plans/2026-12-04-enchantment-vfx-testlist.md))
- the four fixes
- anything in a VR headset

The System voice was heard in game during development.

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
