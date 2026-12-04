# System enchantments — own visual effects (design)

Date: 2026-12-04. Builds on [the enchantments design](2026-11-20-system-enchantments-design.md)
and Part M of [CREATION_KIT_ESP.md](../../CREATION_KIT_ESP.md).

## Intent

The eight System enchantments work, but seven of them look like vanilla with a different colour:
a full-body membrane shader on the target or wearer and a vanilla blade glow. The owner wants
them to look "richtig high": effects you notice and remember, which make the System feel like a
power from somewhere else. Only System Breach has its own art so far (the glitch hit,
`systembreach_hit.nif`).

The owner approved the look on 2026-12-04 from animated 2D sketches
(`.superpowers/brainstorm/1575-1796374490/content/enchant-skizzen.html`, git-ignored; the table
below is the binding text of it): "Gefallen mir alle, so umsetzen".

## Style (decided: C)

Each enchantment keeps its own element look: colour, shape and motion. Every **trigger moment**
adds one shared System accent in System cyan `#6ee6ff`: a short burst of square pixel shards
and/or a two-ring hex glyph that spins and fades within about 0.5 s. The accent never appears
in the constant (idle) look. System Breach is the exception: cyan is its element, so its whole
look is the System look.

## Goals

- Own effect meshes with real particle systems for all eight, at the moments in the table.
- Refined membrane shaders (EFSH) as a supporting layer, not the main look.
- A short light flash at trigger moments where the engine allows it.
- Every moment readable in third person at normal combat distance, in a dark dungeon and in
  daylight, without ENB or Community/Open Shaders.

## Non-goals

- No change to what the enchantments do (magnitudes, durations, cooldowns, conditions).
- No new master and no new runtime dependency. Masters stay `Skyrim.esm` and `Update.esm`.
- No sound work. The existing sounds stay; a sound pass can follow later.

## Anti-goals

The work has failed, even if it technically works, if:
- a constant aura makes the wearer look like a glowing Christmas tree, or covers armor textures
  the way the vanilla full-body membrane does. Idle looks stay subtle; trigger moments may be loud.
- the visible content is Bethesda's (textures, recognisable vanilla meshes) in a public mod.
- it costs noticeable frame rate: five enemies hit in a row, plus the player in three enchanted
  pieces, must not drop the measured FPS by more than 5 % against the same scene without the
  new art.
- an effect sticks, never ends, or stays on a corpse or after unequipping.

## The eight looks (binding)

"Idle" is the constant look while the item is worn or drawn. "Trigger" is the moment the
enchantment acts.

| Enchantment | Colour | Idle | Trigger | Accent at trigger |
|---|---|---|---|---|
| Divine Judgment (weapon) | gold `255,200,90` | blade glows warm gold; fine light motes rise slowly from the blade | sun burst on the target: ring of rays plus an expanding light ring, embers falling under gravity. Against undead also a white-gold light pillar over the target | hex glyph at the hit point |
| Stormchain (weapon) | violet `185,120,255` | small violet arcs crackle along the blade | a lightning bolt jumps from the target to the next enemy, with a shower of sparks at each jump point | pixel shards at every jump point |
| Soul Rend (weapon) | deep red `200,30,50` | dark-red smoke drifts slowly off the blade | red soul wisps tear out of the target and fly in an arc back to the attacker's weapon | brief glitch flicker on the wisps |
| System Breach (weapon) | cyan `110,230,255` | cyan blade with a travelling scanline; now and then a pixel falls off | existing glitch shards, plus pixel blocks as real particles, a light flash, the error glyph and a short horizontal "picture tear" at the target | its own look is the accent |
| Bulwark (body, shield) | blue `110,170,255` | barely visible blue shimmer at the outline | when the wearer is hit: a honeycomb pattern lights up on an invisible shield dome and runs out as a wave | the hex cells are the accent |
| Thorncrown (body, shield) | red `255,60,50` | fine red thorn tendrils glow at shoulders and back, pulsing slowly | when the wearer is hit: thorns shoot out of the body, red sparks fly back toward the attacker | pixel shards at the recoil |
| Phoenix Heart (body, necklace) | ember `255,140,40` | a few embers rise calmly from the chest | the rescue: flame wings open, a fire ring spreads on the ground, feather-embers rain down, a gold-white core flash | hex glyph and pixel shards |
| Voidstep (boots) | dark violet `140,60,255` | only at the feet: violet void mist; dark sparks stay behind in the footsteps while moving | landing from a fall without damage: a void ring spreads on the ground, the mist whirls up | pixel shards in the ring |

## Approaches considered

1. **Own effect meshes written by a Python builder (chosen).** The asset pipeline already writes
   a valid Skyrim SE NIF from the file format (`isekai-asset-pipeline`,
   `tools/build-systembreach-hit.py`, docs `docs/EFFECTS.md`). It gains a particle writer. Vanilla
   particle NIFs serve only as the structural reference for block layout, flags and controller
   wiring: `Magic\ChillrendEnchFX.nif` (26 blocks: one `NiParticleSystem` with box emitter,
   gravity, rotation, scale, colour, age/death, LOD modifiers, `BSLagBoneController`, attached as
   enchant art) and `Magic\FXFireCloak01.nif` (three particle systems, a strip particle system, a
   mesh emitter, a `NiControllerManager` with sequences). Textures and every visible value are
   our own. This is the ruling from the enchantments plan's Task 7, extended to particles.
2. **Blender plus PyNifly.** Good for meshes (rune rings, wing planes, the ground ring) and for
   previews, but PyNifly writes no particle systems, so it cannot carry the main look. It stays
   in its preview role.
3. **Editing vanilla effect NIFs.** The fastest, but it ships Bethesda's visible content in a
   public mod, and the anti-goals rule that out.

## How it is wired

Three hooks, all existing engine paths:

- **`EnchantArt` on the weapon `MGEF`** for the idle blade look (vanilla precedent:
  `ChillrendEnchFrostDamageFFContact` → `ChillrendEnchFX`, `MQ203DragonDamageFFContact` →
  `FXDragonsBaneSwordStreakObject`). Each weapon enchantment's main `MGEF` gets a new `ARTO` of
  type Enchantment Effect. The blade `EnchantShader` stays as a supporting glow and is retuned
  where needed.
- **`HitEffectArt` on the `MGEF`** for the looks the engine already places on an actor: the
  weapon hits on the target and the armor auras on the wearer (constant effects with
  `FXPersist`). Divine Judgment's undead effect (`0xD9F`, already its own `MGEF`) carries the
  light pillar, so the pillar needs no code.
- **The plugin (`ApplyArtObject`)** for moments no `MGEF` field covers:
  - the Phoenix rescue (`PhoenixRescue`, replacing today's 2 s shader flash);
  - the Bulwark and Thorncrown reactions when the wearer takes a hit;
  - the Voidstep landing;
  - System Breach (already applied there today);
  - Stormchain's jump visual.

  Each runtime moment has a cooldown so a flurry of hits does not stack art: at most one
  reaction per 0.4 s per actor.

**Effects that connect two actors** (Soul Rend's wisps flying to the attacker, Stormchain's
bolt jumping to the next enemy) use the vanilla mechanism for exactly that: a visual effect
(`RFCT`) played on one actor with the other as facing object, the way vanilla's absorb effects
draw their stream (`magicAbsorbFX` script, `VisualEffect.Play(target, duration, facing)`).
The plugin can start the same effect natively. They are not approximated in place. *(Design
call after the builder check.)*

**Placement:** a trigger look sits on the actor (the chest node unless the table says feet or
ground), not at the exact world impact position. The sketches showed it the same way. *(Design
call.)*

**Fallback:** if `EnchantArt` shows no particles for these enchantments, the plugin attaches
the idle blade art itself while the weapon is drawn. The hook may change; the look may not.
*(Design call.)*

**Light flash:** it is required for the Phoenix rescue and System Breach, and optional
elsewhere. If a light in the NIF does not show in game, the plugin adds a short light for
those two. *(Design call.)*

The membrane shaders (`0xD91`–`0xD98`) stay as a supporting layer. The armor ones lose most of
their fill so the body stays readable; the weapon-hit ones become shorter and softer, with the
new art doing the work.

The shared System accent is one texture atlas (pixel shards, hex glyph) used by every trigger
mesh. A change of the accent is then one texture.

## Constraints

- Game 1.6.1170, SKSE 2.2.8; the DLL builds as today (`build.bat`), with no new address-library
  IDs beyond what CommonLibSSE-NG already uses for hit and animation events.
- The plugin stays a light plugin: every new record ≤ `0xFFF` (today the highest is `0xDCB`).
  New records are written like Part M: built from vanilla records' own subrecords, only named
  fields changed, read back by an independent parser and by houseCARL, `check.mjs` ESP checks
  green.
- NIF: Gamebryo 20.2.0.7, user 12, stream 100; no exporter strings; textures BC7 (`texconv`), in
  `textures\isekai\effects\`, meshes in `meshes\isekai\effects\`. Effect shader alpha additive
  (`0x100D`) unless a look needs alpha blend (smoke, mist).
- Emissive multiples below about 2 so colours do not clip to white (EFFECTS.md gotcha).
- Particle budget per instance: idle ≤ 40 live particles; trigger ≤ 200, gone within 2 s; at
  most one short light per trigger and none in idle looks.
- All visible content own. Vanilla NIFs may be read for structure only.
- Commits in the asset-pipeline repo use the identity `SotN Maintainer <sotn@localhost>` set
  locally in that repo. The owner's real name appears in no file, commit or report.
- Nothing is installed into the SotN modlist without a project-lead slot and the owner's yes for
  that step.

## Verification

- **Offline.**
  - Every new NIF is read by `housecarl_nif_inspect` (Skyrim SE stream, no unknown blocks) and
    imported by PyNifly.
  - Meshes get Blender preview renders, as for System Breach.
  - `check.mjs` gains a check that every new `ARTO` and `MGEF` model path exists in the repo, and
    keeps its light-plugin ceiling check.
- **Early spike (owner, 2026-12-04: "Früher Test ja").** One simple effect is built first:
  Divine Judgment's idle light motes, one emitter, one `ARTO` as `EnchantArt`. It rides along in
  the next collected run; it gets no run of its own. The other seven build on the particle writer
  only after the spike shows particles in game. The spike's install needs its own project-lead
  slot and the owner's yes.
- **In game, one collected run** through the test bridge, with a test list in the format of the
  enchantments test list.
  - Each of the eight idle looks and trigger moments is photographed with `camera_frame` at
    combat distance, dark and bright, and put into the "SotN Teststand" for the owner's look
    verdict (`sicht_urteil`).
  - The FPS budget is measured with `measure_fps` (scene above). It is a gate, not just a
    number to report: over 5 % means trim the particle counts and measure again before
    acceptance. *(Design call.)*
  - Stop and unequip checks: no art left on a corpse, after unequip, or after a reload.

## Left to the builder

- Particle parameters, emitter shapes, texture art and the exact block layout of each mesh,
  within the table and the budget.
- Whether a light flash lives in the NIF or in the plugin. Whichever the engine shows reliably;
  drop it for a moment where neither works, and say so.
- How the Stormchain jump is drawn: art on both actors, or an own beam projectile record. Pick
  after checking how `IsekaiSpellStormchainJump` is cast today.
- Detecting the Voidstep landing: animation event or fall-height tracking.
- Order of work and how the eight are grouped into tasks.
