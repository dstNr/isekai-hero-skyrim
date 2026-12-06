# System Enchantment VFX — the other six (Implementation Plan)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Stormchain, Soul Rend, Bulwark, Thorncrown, Phoenix Heart and Voidstep get their own
realistic effects (idle and trigger), shipped in one package together with Divine Judgment's
Enchantment Art Extender flames.

**Architecture:** Replaces Tasks 4–8 of `2026-12-04-enchantment-vfx.md` for these six; Divine
Judgment's idle (EAE, done 2026-12-06) is the pattern. Three hooks:
- weapon idle: `ARTO` (EnchantmentEffect) per weapon type, mapped by Enchantment Art Extender
  through an own keyword on the enchantment's main `MGEF`;
- weapon hits and armor idles: `ARTO` (MagicHitEffect) in the `MGEF`'s `HitEffectArt`;
- moments no record covers (armor reactions, Phoenix rescue, Voidstep landing, Soul Rend stream,
  Stormchain jump): the DLL applies art (`ApplyArtObject`, `RFCT` for connections).

**Tech Stack:** Python 3 NIF/texture builder (`isekai-asset-pipeline/tools`), `texconv` BC7,
byte-wise ESP edit script (`.superpowers/sdd/2026-12-04-enchantment-vfx/esp/`), C++23 SKSE plugin
on CommonLibSSE-NG with its unit tests, `tools/check.mjs`, houseCARL.

**Spec:** `docs/superpowers/specs/2026-12-04-enchantment-vfx-design.md`, with the owner's
rulings since (they win over the spec where they differ):
- 2026-12-05 "keine Comic-Effekte": only realistic sources (simulated / volumetric flipbooks,
  noise textures), no stylised sprites.
- 2026-12-06 the System accent at trigger moments is **realistic**: a short burst of small cyan
  `110,230,255` sparks and/or a short cyan light flash. No pixel squares, no hex glyph.
- 2026-12-06 all six in **one** package, the DLL moments included; installed after the PL slot
  (owner: "Bau die anderen Sechs ein").
- 2026-12-06 weapon idle art goes through EAE, one mesh per weapon type (the EFSH particle shader
  draws nothing on weapons).

## Global Constraints

- Everything in `2026-12-04-enchantment-vfx.md` → Global Constraints still binds (game 1.6.1170,
  SKSE 2.2.8, masters `Skyrim.esm` + `Update.esm`, ESL, NIF 20.2.0.7/12/100, BC7, colours,
  emissive < 2, idle ≤ 40 live particles and no light, trigger ≤ 200 and gone within 2 s with at
  most one short light, reactions ≤ one per actor per 0.4 s, owner's name nowhere, pipeline
  identity `SotN Maintainer <sotn@localhost>`, no version bump, no push), except:
  - the accent rule above replaces "pixel shards and/or hex glyph";
  - the next free local id is **`0xDD5`** (`0xDCD`–`0xDD4` are Divine Judgment's EAE arts and keyword).
- Visible sources: only the CC0 files in `E:\isekai-staging\vfx-quellen` (list and licences in
  its `QUELLEN.md`; helpers in `katalog.py`) and the CC0 Screaming Brain Studios noise packs in
  `E:\isekai-staging\noise`. Each used source gets a README credit line (the Divine Judgment line
  is the model).
- Weapon emitter geometry: reuse `DJ_WEAPONS` in `tools/build-enchant-vfx.py` (box, centre, radius
  per type). Weapon idle meshes follow `dj_flames()`; flipbooks through
  `particle_system(..., flipbook=, palette=)`; square atlas slots (`mixed_atlas(square=True)`).
- Smoke and mist use alpha blend (`ALPHA["blend"]`), fire, sparks and lightning additive.
- Installing into the SotN list: PL slot first; the owner's yes is given ("Bau die anderen Sechs
  ein"). Backup to `H:\SotN-Rollback\IsekaiHero\<date>-vor-vfx6\` before overwriting.

## The looks (binding, from the spec table and the 2026-12-05 source proposal)

| Enchantment | Idle | Trigger | Sources | Membrane (EFSH, supporting) |
|---|---|---|---|---|
| Stormchain `185,120,255` | small violet arcs crackling along the blade (EAE) | hit: spark shower + cyan accent; jump: a bolt from the struck target to each jump target | Calinou lightning frames; rpg `vfx_sequence_x64_air` | `0xD93`: Vein 3 noise, flickering violet |
| Soul Rend `200,30,50` | dark-red smoke drifting off the blade (EAE, alpha blend) | hit: smoke burst; red soul wisps from the target arcing to the attacker (stream) | Unity WispySmoke03; rpg `vfx_sequence_x64_smoke_1` | `0xD94`: Milky 5 dark membrane, Super Perlin 1 as holes |
| Bulwark `110,170,255` | barely visible blue shimmer at the outline (mostly the membrane, at most a few motes) | wearer hit: honeycomb lights up on a shield dome and runs out as a wave; ground ring | Blender `ring/blueish_flame`, `shockwave/blueish_flame`; Voronoi 10 noise as the cells | `0xD95`: Voronoi 10, fill alpha ≈ 0.1 |
| Thorncrown `255,60,50` | fine red thorn tendrils glowing at shoulders and back, slow pulse | wearer hit: thorns/red sparks fly back toward the attacker + cyan accent | Blender `shockwave/fire`; Cracks 7 noise | `0xD96`: Cracks 7, red glowing, fill alpha ≈ 0.1 |
| Phoenix Heart `255,140,40` | a few embers rising calmly from the chest | rescue: fire burst, fire ring on the ground, embers rain, gold-white core flash + light | Unity FireBall02; Blender `ring/fire` | `0xD97`: Super Perlin 11 ember veins, fill alpha ≈ 0.1 |
| Voidstep `140,60,255` | violet void mist only at the feet; dark sparks stay behind while moving (world space) | landing from a fall: void ring on the ground, mist whirls up | Unity DiscSmoke01; Blender `ring/blueish_smoke` | `0xD98`: Super Perlin 2 as holes, fill alpha ≈ 0.1 |

## Record ids (all new unless marked)

| Local id | Type | EditorID | Wiring |
|---|---|---|---|
| `0xDD5`–`0xDDB` | ARTO EnchantmentEffect | `IsekaiArtStorm_<Type>` (Dagger … Warhammer, `DJ_WEAPONS` order) | EAE JSON, keyword `0xDE3` |
| `0xDDC`–`0xDE2` | ARTO EnchantmentEffect | `IsekaiArtSoul_<Type>` | EAE JSON, keyword `0xDE4` |
| `0xDE3` | KYWD | `IsekaiMagicStormchain` | on `MGEF 0xDA0` |
| `0xDE4` | KYWD | `IsekaiMagicSoulRend` | on `MGEF 0xDA3` |
| `0xDE5` | ARTO MagicHitEffect | `IsekaiArtStormHit` | `HitEffectArt` of `0xDA0` and `0xDA2` |
| `0xDE6` | ARTO MagicHitEffect | `IsekaiArtSoulHit` | `HitEffectArt` of `0xDA3` and `0xDA4` |
| `0xDE7`–`0xDEA` | ARTO MagicHitEffect | `IsekaiArtBulwarkIdle`, `ThornIdle`, `PhoenixIdle`, `VoidIdle` | `HitEffectArt` of `0xDA6`, `0xDA7`, `0xDA8`, `0xDAA` (FXPersist stays set) |
| `0xDEB`, `0xDEC` | ARTO MagicHitEffect | `IsekaiArtSoulStream`, `IsekaiArtStormArc` | used by the RFCTs |
| `0xDED`, `0xDEE` | RFCT | `IsekaiFXSoulStream`, `IsekaiFXStormArc` (Face Target) | Soul Rend absorb script properties / DLL `StormArc` |
| `0xDEF`–`0xDF2` | ARTO MagicHitEffect | `IsekaiArtBulwarkReact` 1.2 s, `ThornReact` 1.0 s, `PhoenixRescue` 2.0 s, `VoidLand` 1.0 s | DLL |
| `0xDF3` | LIGH | `IsekaiLightFlash` | only if a NIF light is not usable (ledger a Ruling) |
| `0xD93`–`0xD98` | EFSH (changed) | the six membranes | retune as in the looks table |

## Review Focus

1. **Art that outlives its cause** — idle art leaves on unequip and death; trigger art has a
   finite duration; nothing on a corpse. Tested by: record checks (FXPersist only on the armor
   idles), finite `ApplyArtObject` durations in the DLL, test list X9.
2. **Flurries** — three attackers on one Bulwark/Thorncrown wearer: one reaction per 0.4 s.
   Tested by: unit test `ReactionReady` and the per-kind throttle test.
3. **Player-made copies of the weapon enchantments** — EAE must match them: keywords on the
   `MGEF`, never enchantment FormIDs. Tested by: a JSON check in `check.mjs` (no `Enchantments`
   key) and test list X2.
4. **A wearer with two pieces of the same armor enchantment** (Bulwark on body and shield) — one
   idle look, not two stacked. Tested by: ledger note from the record read (the engine shows one
   HitEffectArt per MGEF); test list X6.
5. **Missing asset** — no purple texture. Tested by: `check.mjs` path check over every new ARTO
   model and every texture the new NIFs name; self-test row `isekai.enchantvfx N of N resolved`.

---

### Task 1: Weapon looks — Stormchain and Soul Rend

**Files:** pipeline `tools/build-enchant-vfx.py`, `tools/vfx_textures.py`,
`tools/tests/test_particles.py`; mod `meshes/isekai/effects/{storm,soul}_<type>.nif`,
`storm_hit.nif`, `soul_hit.nif`, new textures under `textures/isekai/effects/`,
`EnchantmentArtExtender/IsekaiHero.json`, the ESP script `esp/vfx6.py` (new, same style as
`esp/eae.py`), `plugin/IsekaiHero.esp`.

**Interfaces:** consumes `DJ_WEAPONS`, `particle_system(flipbook=, palette=)`, `mixed_atlas(square=True)`,
`sheet_cells`. Produces looks `storm_<type>`, `soul_<type>`, `storm_hit`, `soul_hit` in `LOOKS`;
`esp/vfx6.py` with one function per record group, run as `python -I vfx6.py <in.esp> <out.esp>`
on top of the shipped plugin, so later tasks extend the same script.

- [ ] Step 1: failing tests in `test_particles.py`: each mesh within budget (idle ≤ 40, hit ≤ 200
  and ≤ 2 s), hits carry the cyan accent sparks system, smoke uses blend `0x10ED`, lightning/sparks
  `0x100D`, textures exist as PNG outputs, `soul_*` and `storm_*` lengths follow `DJ_WEAPONS`.
- [ ] Step 2: run → fail. Step 3: build textures from the named sources (violet / red palettes as
  in `holypal`), the meshes, run → pass; `housecarl_nif_inspect` would need install, so read
  every NIF back with `tools/tests/nifread.py` instead.
- [ ] Step 4: `vfx6.py`: the ARTOs `0xDD5`–`0xDE2`, `0xDE5`, `0xDE6`, keywords `0xDE3`/`0xDE4`
  (KYWD group exists since `eae.py`), `HitEffectArt` links, membranes `0xD93`/`0xD94` retuned
  (noise fill, fill alpha about half, duration about half). Independent read-back: only the named
  records changed, `HEDR` count = records + groups.
- [ ] Step 5: EAE JSON entries (keyword + `WeapType*`, as Divine Judgment's). `node tools/check.mjs`
  → pass. Commit both repos.

### Task 2: Armor idle looks and membranes — Bulwark, Thorncrown, Phoenix Heart, Voidstep

**Files:** pipeline as Task 1; mod meshes `bulwark_idle`, `thorn_idle`, `phoenix_idle`,
`void_idle`, textures; `esp/vfx6.py`.

- [ ] Step 1: failing tests: idle ≤ 40, no light block, no accent system, `void_idle` world-space
  particles with its emitter at the root (feet), `phoenix_idle` at chest height, `thorn_idle` at
  shoulder height.
- [ ] Step 2–3: build → pass. Attachment: HitEffectArt on an actor attaches at the root unless the
  NIF names an attach node; read how vanilla cloak art places itself (`Magic\FXFireCloak01.nif`,
  structure only) and copy the mechanism. Write the finding into pipeline `docs/EFFECTS.md`.
- [ ] Step 4: `vfx6.py`: ARTOs `0xDE7`–`0xDEA`, `HitEffectArt` links, `FXPersist` still set,
  membranes `0xD95`–`0xD98` per the looks table. Read-back. `check.mjs` → pass. Commit.

### Task 3: Connections — Soul Rend stream, Stormchain jump

As old plan Task 5, with ids `0xDEB`/`0xDEC` (art) and `0xDED`/`0xDEE` (RFCT); `src/EnchantVfx.cpp`/`.h`
created here with `StormArc(RE::Actor* from, RE::Actor* to)`; call sites in `Stormchain()` of
`src/Enchantments.cpp`. Step 1 of the old task (how the vanilla absorb stream reaches its facing
actor) stays first. Build with `build.bat` → `BUILD_OK`; unit tests pass. Commit.

### Task 4: Runtime moments — reactions, rescue, landing, light

As old plan Task 7, with ids `0xDEF`–`0xDF2` (+ `0xDF3` only on a ledgered Ruling), meshes
`bulwark_react`, `thorn_react`, `phoenix_rescue`, `void_land`, each with the cyan accent sparks;
the Phoenix rescue and the Thorncrown recoil carry the short light (NIF `NiPointLight` first).
`ReactionReady` and the per-kind throttle tests first. `OnRescue` replaces the 2 s
`ApplyEffectShader` flash in `PhoenixRescue`. Self-test row counts every new ARTO and RFCT of this
plan plus Divine Judgment's seven. Commit.

### Task 5: Test list, docs, package

As old plan Task 8: test list rows X1–X12 for all eight enchantments (X0 is Divine Judgment's
EAE idle, already sent), Part O, README credits for every new source, CHANGELOG, `EFFECTS.md`;
`check.mjs`, unit tests, `build.bat`, pipeline `pytest` → all pass; `package.ps1 -Version 1.0.0-vfx6`.
Hand the controller the package path and hashes. The controller installs (PL slot, backup,
protocol, `inventar.ps1`, SotN commit, PL message with the test list).
