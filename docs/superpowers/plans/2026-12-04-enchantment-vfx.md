# System Enchantment VFX Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Give the eight System enchantments their own particle effects: an element look, plus a
System-cyan accent at trigger moments.

**Architecture:**
- The asset pipeline's Python NIF writer is split out of the System Breach script and learns to
  write particle systems. One build script then produces every effect mesh and texture.
- The plugin wires them up three ways:
  - new `ARTO` records hung on the existing `MGEF`s (`EnchantArt`, `HitEffectArt`);
  - the absorb script's visual effects, for Soul Rend;
  - a small runtime module that applies art (and a light) at the moments no record field
    covers.
- An early spike checks the particle writer in game before the other seven are built.

**Tech Stack:**
- Python 3 (NIF and texture builder, ESP edit script), `texconv` (BC7).
- C++23 SKSE plugin on CommonLibSSE-NG, plus the existing unit-test project.
- `tools/check.mjs`; houseCARL (`housecarl_nif_inspect`, `housecarl_records`); Blender with
  PyNifly for previews.

**Spec:** `docs/superpowers/specs/2026-12-04-enchantment-vfx-design.md` (approved 2026-12-04).

## Global Constraints

- Game 1.6.1170, SKSE 2.2.8. Masters stay `Skyrim.esm` and `Update.esm`. The plugin stays ESL;
  every new record is ≤ `0xFFF`, the next free local id is `0xDCC`.
- NIF 20.2.0.7, user 12, stream 100, no exporter strings. Textures BC7 via `texconv`.
  - Meshes: `meshes\isekai\effects\`.
  - Textures: `textures\isekai\effects\`.
- Colours (RGB 0–255):

  | Look | Colour |
  |---|---|
  | Divine Judgment | `255,200,90` |
  | Stormchain | `185,120,255` |
  | Soul Rend | `200,30,50` |
  | System Breach and the System accent | `110,230,255` (`#6ee6ff`) |
  | Bulwark | `110,170,255` |
  | Thorncrown | `255,60,50` |
  | Phoenix Heart | `255,140,40` |
  | Voidstep | `140,60,255` |

- Emissive multiple < 2. Effect-shader alpha `0x100D` (additive) except smoke and mist.
- Particle budget per instance: idle ≤ 40 live particles, with no light. Trigger ≤ 200 live
  particles, all gone within 2 s, at most one short light.
- Runtime reactions (Bulwark, Thorncrown, Voidstep landing): at most one per actor per 0.4 s.
- The accent appears only at trigger moments: pixel shards and/or a two-ring hex glyph that
  fades within about 0.5 s.
- All visible content is our own. Vanilla NIFs are a structure reference only:
  `Magic\ChillrendEnchFX.nif` and `Magic\FXFireCloak01.nif`.
- The owner's real name appears nowhere. The pipeline repo commits as
  `SotN Maintainer <sotn@localhost>` (local config, Task 1). Mod repo: same identity, the hook
  checks it, never `--no-verify`.
- Do not raise the mod version. Do not push.
- Nothing goes into the SotN modlist and no game starts without a project-lead (PL) slot and the
  owner's yes for that step.
- FPS gate: the five-hit, three-piece scene may lose at most 5 % FPS against the same scene
  without the new art.

## Review Focus

1. **Art that outlives its cause.**
   - Expect: idle art leaves on unequip, sheathe-swap and death; nothing stays on a corpse; a
     reload shows only current gear.
   - Tested by: Task 6 step 5 (record flags), Task 7 (finite durations, dead-actor guard), test
     list rows X9–X10.
2. **Flurries and several attackers.**
   - Expect: a power-attack flurry or three archers on one Bulwark/Thorncrown wearer give at most
     one reaction per 0.4 s; the Phoenix rescue art plays once per rescue.
   - Tested by: Task 7 unit test `ReactionReady`, test list X7.
3. **NPC wearers and actors unloading mid-task.**
   - Expect: followers with the gear get the same looks, and a task whose actor is gone does
     nothing.
   - Tested by: Task 7 (`LiveActor` on every queued path), test list X8.
4. **Weapon sizes and first person.**
   - Expect: the blade art reads on a dagger and a greatsword alike, a bow shows no stray blade
     art, and first person is never blinded.
   - Tested by: Task 4 step 6 (emitter sized from the weapon's blade node), test list X3/X11.
5. **A missing or unresolved asset.**
   - Expect: no purple texture, no silent nothing; the self-test names every new art record.
   - Tested by: Task 3 `check.mjs` path check, Task 7 self-test row, test list X1.

---

### Task 1: Pipeline identity and a shared NIF writer

**Files:**
- Pipeline repo `%USERPROFILE%\Documents\GitHub\isekai-asset-pipeline`, new branch
  `feat/enchant-vfx` from `feat/systembreach-effect`.
- Create `tools/nifwriter.py`.
- Modify `tools/build-systembreach-hit.py`.
- Create `tools/tests/test_nifwriter.py`.

**Interfaces:**
- Produces `nifwriter.Nif`, `nifwriter.Block`, `nifwriter.encode(nif, block)` and the helpers
  `sized`, `net`, `avobject`, `time_ctrl`, `normbyte`, `self_check`. They move verbatim out of
  `build-systembreach-hit.py`.

- [ ] **Step 1: Set the identity in this repo only.**
  `git config user.name "SotN Maintainer"` and `git config user.email sotn@localhost` (no
  `--global`). Then `git checkout -b feat/enchant-vfx`.
- [ ] **Step 2: Write the failing test.**
  `test_systembreach_rebuild_is_byte_identical`: it runs `build-systembreach-hit.py --out <tmp>`
  and asserts the NIF's SHA-256 equals the mod repo's committed
  `meshes/isekai/effects/systembreach_hit.nif`. Before the move the test fails at
  `import nifwriter`.
- [ ] **Step 3: Move the writer.** Move the generic code into `nifwriter.py` and import it from
  the System Breach script. Effect-specific code stays.
- [ ] **Step 4: Run the test.** `python -I -m pytest tools/tests -q` → pass, hash identical.
- [ ] **Step 5: Commit.** `refactor: shared NIF writer module`.

### Task 2: Particle blocks and the spike mesh (Divine Judgment idle motes)

**Files:**
- Modify `tools/nifwriter.py`.
- Create `tools/build-enchant-vfx.py`, `tools/vfx_textures.py` and `tools/tests/test_particles.py`.
- Outputs go to `<mod>/meshes/isekai/effects/dj_blade.nif` and
  `<mod>/textures/isekai/effects/vfx_mote.dds`.

**Interfaces:**
- Produces `nifwriter.particle_system(nif, *, name, emitter, rate, life, speed, gravity,
  size_curve, colour_curve, texture, alpha, world_space) -> Block`. The emitter is a
  `("box", dx, dy, dz)`, `("cylinder", r, h)` or `("sphere", r)` tuple. Colour and size curves are
  lists of `(t, value)` over a particle's life.
- Produces `build-enchant-vfx.py --only <name> --out <dir>`. Names are: `dj_blade`, `dj_hit`,
  `dj_pillar`, `storm_blade`, `storm_hit`, `storm_arc`, `soul_blade`, `soul_hit`, `soul_stream`,
  `breach_blade`, `breach_hit`, `bulwark_idle`, `bulwark_react`, `thorn_idle`, `thorn_react`,
  `phoenix_idle`, `phoenix_rescue`, `void_idle`, `void_land`. Without `--only` it builds all.
- Produces `vfx_textures.write(name, path)`. Names are: `mote`, `ember`, `smoke`, `spark`,
  `accent` (pixel shards and hex glyph in one atlas), `hexcell`, `thorn`, `feather`, `bolt`,
  `wing`, `ring`.

- [ ] **Step 1: Write the failing test.** `test_particle_blocks_match_reference_layout`: it
  builds `dj_blade` and asserts the census, the flags and the emitter.
  - The block census equals `ChillrendEnchFX.nif`'s particle census:
    `NiParticleSystem`, `NiPSysData`, a box emitter, the age/death, spawn, position, gravity,
    rotation, bound-update, `BSPSysScaleModifier`, `BSPSysSimpleColorModifier` and
    `BSPSysLODModifier` modifiers, `NiPSysEmitterCtlr`, `NiPSysUpdateCtlr`,
    `BSEffectShaderProperty`, `NiAlphaProperty`, `BSXFlags`.
  - Its controller flags equal the reference's values. Read them once from the vanilla file with
    `housecarl_nif_inspect` / PyNifly and paste them into the test as constants.
  - The live particle cap is ≤ 40.
- [ ] **Step 2: Run it.** `python -I -m pytest tools/tests/test_particles.py -q` → fails
  (no `particle_system`).
- [ ] **Step 3: Implement.** Write `particle_system` with the encoders for those blocks, then
  `dj_blade`: gold motes rising slowly along the blade, about 18/s, life 1.2–1.8 s, colour
  `255,210,120` fading to 0, additive. Write `vfx_textures.write("mote", …)`: a soft round dot,
  256², with a white core.
- [ ] **Step 4: Run the tests.** `pytest tools/tests -q` → all pass, including Task 1's hash test.
- [ ] **Step 5: Check offline.**
  - `texconv -f BC7_UNORM -m 0 -y` the texture.
  - Copy both files into the mod repo.
  - `housecarl_nif_inspect paths=["<mod>\meshes\isekai\effects\dj_blade.nif"]` must report a
    Skyrim SE stream, no unknown blocks and one `NiParticleSystem`.
  - The PyNifly import in Blender (`render-systembreach-preview.py` pattern) must load without
    error.
- [ ] **Step 6: Commit both repos.**
  - Pipeline: `feat: particle systems in the NIF writer; Divine Judgment blade motes`.
  - Mod: `feat(art): Divine Judgment blade motes (spike)`.

### Task 3: Spike records, path check and the hand-off (STOP point)

**Files:**
- Modify `plugin/IsekaiHero.esp` through a script in this plan's SDD workspace
  (`esp/vfx.py`, reusing the helpers of
  `.superpowers/sdd/2026-11-20-system-enchantments/esp/build.py`, as Parts M and N were written).
- Modify `tools/check.mjs` and `docs/CREATION_KIT_ESP.md` (new Part O).
- Create `docs/superpowers/plans/2026-12-04-enchantment-vfx-testlist.md`.

**Interfaces:**
- Produces `ARTO 0xDCC IsekaiArtDJBlade`: type Enchantment Effect, `MODL
  isekai\effects\dj_blade.nif`. It is built from `ChillrendEnchFX`'s own subrecords with only
  EDID, MODL and OBND changed.
- `MGEF 0xD9D IsekaiME_DivineJudgment.EnchantArt = 0xDCC`.

- [ ] **Step 1: Write the failing check.** In `check.mjs`, add
  `check("esp: every own ARTO model exists in the repo", …)`: parse every `ARTO` in the ESP, read
  its `MODL`, assert `meshes/<MODL>` exists. Run `node tools/check.mjs` → it fails once Step 2 adds the record
  before the mesh is copied (or run it with the mesh temporarily absent).
- [ ] **Step 2: Write the records** with `vfx.py`. Then read them back:
  - with the independent parser: old records byte-identical, header count +1;
  - with `housecarl_records` on the written file (`EnchantArt` → `IsekaiArtDJBlade`).
- [ ] **Step 3: Run the checks.** `node tools/check.mjs` → all pass (74/74 or more; record the
  count). `pwsh -NoProfile -File tools/run-unit-tests.ps1` → pass.
- [ ] **Step 4: Write the test list.** Spike row **X0**: Divine Judgment on a drawn sword. Gold
  motes rise from the blade in third and first person, photographed with `camera_frame`; they
  end on sheathe and on unequip; no purple texture. Rows X1–X12 follow in Task 8.
- [ ] **Step 5: Commit.** `feat(esp): Divine Judgment blade art (spike)`. Package
  `package.ps1 -Version 1.0.0-vfxspike`. Hand the PL the checkpoint X0, the package path and its
  hashes.
- [ ] **STOP.** The install needs a PL slot and the owner's yes in this session, and the run is
  the next collected one. Tasks 4–8 start only after X0 passes.
  - If X0 fails: debug with superpowers:systematic-debugging against the reference NIF (block
    order, controller flags, emitter units, texture path), rebuild, and go round again in the
    next run.
  - Record the result in the ledger.

### Task 4: Weapon looks (blade art, hits, undead pillar, System Breach upgrade)

**Files:**
- Modify `tools/build-enchant-vfx.py` and `tools/vfx_textures.py`.
- Mod: new meshes `dj_hit`, `dj_pillar`, `storm_blade`, `storm_hit`, `soul_blade`, `soul_hit`,
  `breach_blade`, plus a rebuilt `systembreach_hit.nif`; textures `vfx_accent.dds`,
  `vfx_ember.dds`, `vfx_smoke.dds`, `vfx_spark.dds`.
- Modify `esp/vfx.py`.

**Interfaces:**
- New `ARTO` records:

  | Local id | EditorID | Type | Hung on |
  |---|---|---|---|
  | `0xDCD` | `IsekaiArtDJHit` | MagicHitEffect | `MGEF 0xD9D` `HitEffectArt` |
  | `0xDCE` | `IsekaiArtDJPillar` | MagicHitEffect | `MGEF 0xD9F` `HitEffectArt` |
  | `0xDCF` | `IsekaiArtStormBlade` | EnchantmentEffect | `MGEF 0xDA0` `EnchantArt` |
  | `0xDD0` | `IsekaiArtStormHit` | MagicHitEffect | `MGEF 0xDA0` `HitEffectArt` and `0xDA2` `HitEffectArt` |
  | `0xDD1` | `IsekaiArtSoulBlade` | EnchantmentEffect | `MGEF 0xDA3` and `0xDA4` `EnchantArt` |
  | `0xDD2` | `IsekaiArtSoulHit` | MagicHitEffect | `MGEF 0xDA3` and `0xDA4` `HitEffectArt` |
  | `0xDD3` | `IsekaiArtBreachBlade` | EnchantmentEffect | `MGEF 0xDA5` `EnchantArt` |

- The accent atlas `vfx_accent.dds` is used by every trigger mesh from here on.

- [ ] **Step 1: Write the failing tests** in `test_particles.py`, one per new mesh, each
  asserting:
  - its live cap within budget (blade ≤ 40, hit ≤ 200);
  - its longest particle life plus emitter time ≤ 2.0 s for hits;
  - every trigger mesh references `vfx_accent.dds`;
  - no emissive multiple ≥ 2.
- [ ] **Step 2: Run them** → they fail.
- [ ] **Step 3: Build the meshes** to the spec table: sun burst with ray ring and falling embers;
  white-gold pillar; violet blade arcs; spark showers; red blade smoke; the Soul Rend hit burst;
  cyan scanline blade. Upgrade the System Breach hit with pixel blocks as particles, a flash and
  the error glyph. Hits use the vanilla hit-effect frame (`IdleOnLoad`, `mIdle` sequence) from
  EFFECTS.md.
- [ ] **Step 4: Run the tests and check offline.** pytest passes; `housecarl_nif_inspect` (no
  unknown blocks) on every new NIF.
- [ ] **Step 5: Write the records.** Use `vfx.py` for the table above; retune the weapon-hit
  membranes `0xD91`, `0xD93`, `0xD94` shorter and softer (fill alpha about half, duration about
  half). Read back as in Task 3. `node tools/check.mjs` → pass.
- [ ] **Step 6: Weapon sizes.** Blade emitters are box emitters sized to the weapon's blade
  length via the art's attach. Check in Blender previews against a dagger and a greatsword
  (vanilla meshes, preview only). Bows: the enchant art must not show on a bow; if it does,
  ledger it and add a bow exclusion in Task 7.
- [ ] **Step 7: Commit both repos.** `feat(art): weapon enchantment effects`.

### Task 5: Connections (Soul Rend stream, Stormchain arc)

**Files:**
- Meshes `soul_stream`, `storm_arc`.
- `esp/vfx.py`.
- create `src/EnchantVfx.cpp` / `.h` with `StormArc` only; Task 7 extends it.

**Interfaces:**
- `RFCT 0xDD4 IsekaiFXSoulStream` and `RFCT 0xDD5 IsekaiFXStormArc`, each with flag Face Target.
- The Soul Rend `MGEF`s' absorb script properties (the vanilla `magicAbsorbFX` pattern) point to
  `0xDD4` in place of the vanilla visual effects.
- `EnchantVfx::StormArc(RE::Actor* from, RE::Actor* to)` applies `0xDD5` art on `from`, facing
  `to`, for 0.4 s.

- [ ] **Step 1: Find out how the vanilla stream reaches the facing actor.** Read the absorb
  `RFCT` and its art NIF (`housecarl_records`, `housecarl_nif_inspect sections=nodes`). Note how
  the length toward the facing reference is expressed. Write the finding into EFFECTS.md.
- [ ] **Step 2: Write the failing tests** for `soul_stream` and `storm_arc`: within budget,
  accent present, and the facing-axis layout equal to the vanilla stream's.
- [ ] **Step 3: Build the meshes, then run the tests** → pass.
- [ ] **Step 4: Write the records and wire them up.**
  - `RFCT` records and the script properties go through `vfx.py`.
  - `StormArc` is called in `Stormchain()` once per jump target, from the struck target to each
    jump target.
  - If Step 1 shows the length cannot follow the facing reference: ledger a Ruling. The arc
    then uses one fixed reach equal to `Logic::kStormchainRange`; the cost if wrong is that
    short jumps overshoot visually.
- [ ] **Step 5: Run the checks.** `node tools/check.mjs`, the unit tests, then build
  (`cmd /c "<repo>\build.bat"`) → `BUILD_OK`.
- [ ] **Step 6: Commit.** `feat(art): Soul Rend stream and Stormchain arc`.

### Task 6: Armor idle looks and membrane retune

**Files:**
- Meshes `bulwark_idle`, `thorn_idle`, `phoenix_idle`, `void_idle`; textures `vfx_thorn.dds`,
  `vfx_hexcell.dds`.
- `esp/vfx.py`.

**Interfaces:**
- New `ARTO` records:

  | Local id | EditorID | Type | Hung on |
  |---|---|---|---|
  | `0xDD6` | `IsekaiArtBulwarkIdle` | MagicHitEffect | `MGEF 0xDA6` `HitEffectArt` |
  | `0xDD7` | `IsekaiArtThornIdle` | MagicHitEffect | `MGEF 0xDA7` `HitEffectArt` |
  | `0xDD8` | `IsekaiArtPhoenixIdle` | MagicHitEffect | `MGEF 0xDA8` `HitEffectArt` |
  | `0xDD9` | `IsekaiArtVoidIdle` | MagicHitEffect | `MGEF 0xDAA` `HitEffectArt` |

- `void_idle` attaches at the root node with world-space particles, so the mist sits at the feet
  and the sparks stay behind in the footsteps.

- [ ] **Step 1: Write the failing tests:** idle caps ≤ 40, no light block, the accent texture
  absent from all four, and `void_idle` world-space with its attach node at the root.
- [ ] **Step 2: Run them** → they fail. **Step 3: Build the meshes** to the spec table.
  **Step 4: Run them** → they pass, plus `housecarl_nif_inspect`.
- [ ] **Step 5: Write the records.** Add the `ARTO`s; check that `FXPersist` stays set on the
  four `MGEF`s. Retune the armor membranes `0xD95`–`0xD98`: fill alpha to about 0.1 or off, so
  the edge glow stays and the armor texture stays readable. Read back as in Task 3.
- [ ] **Step 6: Run the checks and commit.** `node tools/check.mjs` → pass. Commit
  `feat(art): armor enchantment auras`.

### Task 7: Runtime moments (reactions, rescue, landing, lights, self-test)

**Files:**
- Extend `src/EnchantVfx.cpp` / `.h` (created in Task 5).
- Modify `src/Enchantments.cpp` (call sites), `src/EnchantLogic.h`,
  `tests/enchant_logic_tests.cpp` and `src/SelfTest.cpp`.
- Meshes `bulwark_react`, `thorn_react`, `phoenix_rescue`, `void_land`.
- `esp/vfx.py` (`ARTO 0xDDA`–`0xDDD`, `LIGH 0xDDE` if a plugin light is needed).

**Interfaces:**
- Produces `Logic::ReactionReady(double a_lastAt, double a_now) -> bool`: true when
  `a_now - a_lastAt >= 0.4`.
- Produces `EnchantVfx::Install()`, `OnWearerHit(RE::FormID wearer, RE::FormID attacker)`, `OnRescue(RE::Actor*)`,
  `OnLanding(RE::Actor*)` and `StormArc(...)` (Task 5). All take or recheck actors through
  `LiveActor` on the main thread.
- New `ARTO`s, applied by the plugin with a finite duration:

  | Local id | EditorID | Duration |
  |---|---|---|
  | `0xDDA` | `IsekaiArtBulwarkReact` | 1.2 s |
  | `0xDDB` | `IsekaiArtThornReact` | 1.0 s |
  | `0xDDC` | `IsekaiArtPhoenixRescue` | 2.0 s, replaces the 2 s shader flash |
  | `0xDDD` | `IsekaiArtVoidLand` | 1.0 s |

- [ ] **Step 1: Write the failing unit tests.**
  - `ReactionReady`: 0.39 s → false, 0.4 s → true, the first reaction ever (lastAt = −inf) →
    true.
  - `TEST(reaction set)`: a wearer with Bulwark and Thorncrown gets both reactions from one hit,
    each throttled on its own.
- [ ] **Step 2: Run them.** `pwsh -NoProfile -File tools/run-unit-tests.ps1` → they fail.
- [ ] **Step 3: Implement.**
  - Logic in `EnchantLogic.h`.
  - `EnchantVfx` holds a per-actor, per-kind last-reaction time.
  - `OnWearerHit` is fed from the existing `TESHitEvent` sink and only acts on a wearer who has
    the Bulwark or Thorncrown effect active. The Thorncrown art is applied facing the
    attacker, so the sparks fly toward them.
  - `OnRescue` is called from `PhoenixRescue` in place of `ApplyEffectShader`.
  - `OnLanding`: a `BSAnimationGraphEvent` sink on the player for the landing event (read the
    exact tag name off the player's graph events in game in Task 8 if unsure). It fires when
    Voidstep is active. Ledger a Ruling: player only, because NPCs rarely fall far; the cost if
    wrong is followers landing without the ring.
  - Guard every path against dead and unloaded actors.
  - Breach and the Phoenix rescue get their light: the NIF light first; the plugin light
    (`LIGH 0xDDE`, placed for 0.5 s) only if X5/X6 show the NIF light missing.
- [ ] **Step 4: Self-test.** It now lists every new art record. Row
  `isekai.enchantvfx N of N resolved`, with N = the number of `ARTO` + `RFCT` records added in
  Tasks 3–7.
- [ ] **Step 5: Run everything.** Unit tests, `node tools/check.mjs` and `build.bat` → all
  pass, `BUILD_OK`.
- [ ] **Step 6: Commit.** `feat(enchant): runtime effect moments`.

### Task 8: Test list, docs, package, hand-off

**Files:**
- `docs/superpowers/plans/2026-12-04-enchantment-vfx-testlist.md`.
- `docs/CREATION_KIT_ESP.md` Part O (every new record, how it was verified).
- `README.md`, `CHANGELOG.md`.
- Pipeline `docs/EFFECTS.md`.

- [ ] **Step 1: Write the test list.** Rows X1–X12, each with how it is measured:
  - X1 self-test row;
  - X2–X5 the four weapons' idle and trigger looks in a dark and a bright place (`camera_frame`
    photos into the "SotN Teststand", `sicht_urteil`);
  - X6 the four armor idle looks and their triggers;
  - X7 flurry throttle;
  - X8 follower wearer;
  - X9 unequip and death leave no art;
  - X10 reload;
  - X11 first person;
  - X12 the FPS gate with `measure_fps`, the five-hit, three-piece scene, with and without the
    new art. That needs two package states; describe them.
- [ ] **Step 2: Docs.** Update Part O, README (a short "how they look" paragraph), CHANGELOG
  under Unreleased, and the pipeline's EFFECTS.md (particle route, gotchas found).
- [ ] **Step 3: Verify.** `node tools/check.mjs`, the unit tests, `build.bat`, pipeline
  `pytest` → all pass.
- [ ] **Step 4: Commit both repos, package and hand off.** Package with
  `package.ps1 -Version 1.0.0-vfx`. Hand the PL the test list, the package path and hashes. The
  install waits for a PL slot and the owner's yes.
