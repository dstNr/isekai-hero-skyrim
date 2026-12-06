# System Enchantment VFX — test list

For collected runs in the SotN modlist, through the test bridge. Build under test: the
`feat/system-enchantments` head named in the hand-off (X0: package
`IsekaiHero-v1.0.0-vfxspike.7z`; X1–X12: package `IsekaiHero-v1.0.0-vfx6.7z`). The deploy into
the modlist goes through the SotN project lead. Measure first (self-test row, log lines,
`skyrim_nodes`, `actor_check`, `game_events_watch`, `measure_fps`); photos with `camera_frame` go into
the "SotN Teststand" and are judged with `sicht_urteil` only where the question is taste. A
missing texture shows as purple.

Setup: a `SotNTest_` save of a bound character with the eight System enchantment nodes bought
(as in the enchantments test list, E2), an Enchanting table, filled grand soul gems and one
follower. Enchant at the table (that also tests player-made copies, Review Focus 3): a dagger, a
sword and a greatsword with Divine Judgment; one sword each with Stormchain, Soul Rend and System
Breach; one Stormchain war axe and one Soul Rend warhammer; Bulwark on a cuirass **and** a shield,
Thorncrown on a helmet, Phoenix Heart on a ring, Voidstep on boots. Places: a dark interior and
an exterior in daylight. Targets: a hostile group of 4+ (bandit camp) and three melee attackers
for the flurry.

Weapon idle art hangs in the weapon's 3D as a node named `<Look>_<type>` (`DivineJudgment_sword`,
`Stormchain_waraxe`, `SoulRend_warhammer`, …), armor idles as `BulwarkIdle`, `ThorncrownIdle`,
`PhoenixIdle`, `VoidstepIdle`, trigger art as `StormchainHit`, `StormchainArc`, `SoulRendHit`,
`SoulRendStream`, `BulwarkReact`, `ThorncrownReact`, `PhoenixRescue`, `VoidstepLand`.
`skyrim_nodes(ref, filter=<name>)` counts them. If the bridge does not list art nodes (art is
attached under the actor's 3D, so it should), the row falls back to the photo and says so.

| # | Check | How it is measured | Pass |
|---|---|---|---|
| X0 | Divine Judgment blade art (spike) | Equip the Divine Judgment sword, draw it; photograph the blade with `camera_frame` in third person and in first person; sheathe; draw again, then unequip | Gold motes rise from the blade in third and first person; they end on sheathe and on unequip; no purple texture |
| X1 | Self-test and startup log | Log after load (`logs_check`); `LightPlacer.log` | `[SELFTEST] isekai.enchantvfx PASS` with `35 of 35 resolved` and no `missing`; `[SELFTEST] isekai.enchantments PASS`; `EnchantVfx: watching the player's landings (JumpLandEnd)`; no `EnchantVfx: … not found`; `LightPlacer.log` holds the lines `Reading {}...` (one per config file) for `enchant_moments.json` and `divine_judgment.json`, with no parse error after them |
| X2 | Divine Judgment (regression) and EAE matching | Draw the DJ dagger, sword, greatsword in turn; `skyrim_nodes(filter="DivineJudgment_")` per weapon; photos dark and bright | One node per drawn weapon, named for its type (the table-made copies are matched through the keyword); flames as in X0; no purple |
| X3 | Stormchain: idle, hit, jump arc | Draw the Stormchain sword and war axe (`skyrim_nodes(filter="Stormchain_")`); hit one of the 4+ hostiles; `skyrim_nodes(ref=<target>, filter="StormchainHit")` right after; `camera_frame` photo series of the hit and of the jump, dark and bright | Idle node per type; small violet arcs crackle along the blade, not a glow strip. Hit: a violet spark shower falling, a short crackle, a small cyan spark burst. Jump: one bolt from the struck target **toward** each jumped enemy (local +Z aims at the other actor; a bolt pointing straight up means the facing axis is wrong); the bolt has a fixed reach of 800 units, so it overshoots a near target (accepted); gone within 0.4 s. Kill a target with the hit: no bolt from or to the corpse. The hit art animates once and ends (it has no `NiMultiTargetTransformController`; a frozen or never-ending burst fails). Watch: if the hit art is cut off instantly, the cause may be FXPersist on the weapon MGEFs (fix: clear that flag bit) |
| X4 | Soul Rend: idle, hit, stream | Draw the Soul Rend sword and warhammer (`skyrim_nodes(filter="SoulRend_")`); hit one target; within 0.5 s `skyrim_nodes(ref=<target>, filter="SoulRendStream")`; photos dark and bright | Dark-red smoke drifts off the blade toward the tip (alpha blend, darkens, not a glow). Hit: smoke puffs, cyan accent. Stream: **exactly one** `SoulRendStream` node per hit and no vanilla blue magicka beam; red wisps leave the target and arc toward the attacker (not upward); at melee range they overshoot behind the attacker (accepted, note how far); gone within 1 s. Two cyan accents land together on a Soul Rend hit (known; note if it reads too dense). Watch: if the hit art is cut off instantly, the cause may be FXPersist on the weapon MGEFs (fix: clear that flag bit) |
| X5 | System Breach (regression, unchanged) | Hit with the Breach sword; photo | Cyan glitch shards animate and fade within about 1 s; nothing on a corpse (E6b) |
| X6 | The four armor idles and their triggers | Wear each piece alone, then all; `skyrim_nodes(filter=...)` for the four idle names; photos dark and bright at combat distance. Triggers: a hostile melee hit on the Bulwark and on the Thorncrown wearer; Phoenix: drop below 25 % by a hit; Voidstep: jump and land (`game_events_watch(prefixes=["JumpLand"])`) | Idles: Bulwark **barely visible** (a faint blue Voronoi veil at fill alpha 0.1 and about six motes); Thorncrown fine red tendrils at shoulders and back, slow pulse; Phoenix a few embers rising from the chest; Voidstep violet mist **only at the feet** (none at the knees or above) with dark sparks left behind while running. **Bulwark on cuirass and shield: one `BulwarkIdle` node, not two** (Review Focus 4); likewise Voidstep on two pieces, if the table allows it, shows one `VoidstepIdle` (two would be about 52 live particles, over the idle budget of 40). Triggers: Bulwark cells burst about the body and a blue ground ring (1.2 s); Thorncrown red sparks and thorns fly **toward the attacker** with a short red flash; Phoenix fire burst, fire ring, ember rain, a white core and a gold-white flash of about 0.45 s that lights the room, then dark again; Voidstep landing: the tag `JumpLandEnd` arrives and a violet smoke ring with a rising whirl plays once (a ring on every landing, also small hops, is known). Watch: the ring plays on every jump landing, not only falls; the owner decides after X6 whether a fall-height gate is wanted. Each trigger with the cyan accent, all gone within 2 s. A follower's healing spell on a Bulwark or Thorncrown wearer shows **nothing** (hostile hits only). Watch: root-attached art (Bulwark, Voidstep) while sneaking or mounted; three reactions on one hit (Phoenix + Bulwark + Thorncrown, about 220 particles and two lights) |
| X7 | Flurry throttle | Three melee attackers on a wearer of Bulwark and Thorncrown for 10 s; sample `skyrim_nodes(filter="BulwarkReact")` and `filter="ThorncrownReact"` every ~0.3 s (or count photos of a series) | At most one reaction per kind per 0.4 s: never more than 3 `BulwarkReact` (1.2 s / 0.4 s) and never more than 3 `ThorncrownReact` (1.0 s / 0.4 s) nodes at once; unit tests `ReactionReady`, `ReactionSet` and `HostileHit` back it up |
| X8 | Follower wearer | Give the follower a Stormchain sword, Bulwark cuirass and Phoenix ring; let them fight; `skyrim_nodes(ref=<follower>, ...)` | The follower's weapon idle and armor idles show as on the player; Bulwark/Thorncrown reactions and the Phoenix rescue play on them; the follower's Stormchain never jumps to the player (E5). The Voidstep landing ring is player-only by design: a follower in Voidstep boots shows the idle but no landing ring (not a failure) |
| X9 | Unequip and death leave no art | Unequip each weapon and armor piece; `skyrim_nodes` for its idle name at once and after 2 s. Kill an NPC who wears Bulwark and Phoenix (follower kit or `equipitem` on a bandit), then `skyrim_nodes(ref=<corpse>, filter="Idle")` and `filter="React"`. (a) Leave the cell and return; also save a `SotNTest_` game near the corpse and check the corpse again after the next start's load (loading only from a fresh start). (b) Kill an NPC wielding a Stormchain or Soul Rend weapon and look at the dropped and the still-held weapon | No idle node 2 s after unequip (the art may vanish without a fade; that is expected); on the corpse no idle, no reaction, no rescue, no Stormchain arc from or to it; (a) the corpse still shows no idle art after the return and after the load; (b) no EAE art on the dropped or the still-held weapon |
| X10 | Reload | With all pieces worn and a weapon drawn, save (`SotNTest_`), quit to the main menu via the pause menu, load | Exactly one node per idle look again (none doubled, none missing); the landing watcher re-attaches (a landing still plays X6's ring) |
| X11 | First person | X2–X4 weapon idles and a Voidstep landing in first person; forward, left, right and backward landings (`game_events_watch`) | Weapon idles visible in first person; the landing tag arrives in first person and on directional landings, else note which landings miss (known risk: the sink sits on the first behaviour graph only; MT_JumpLandLeft/Right/Back carry no trigger) |
| X12 | FPS gate | Same place, same camera, no movement: the player wears three enchanted pieces (Bulwark, Thorncrown, Phoenix Heart) and hits five enemies in a row with the Stormchain sword (or five attackers hit the player); `measure_fps(seconds=10)` over the hits. Two variants. (A) Two package states, A and B (see below). (B) After the install, at the same spot and in the same scene: measure once with the six enchantments equipped (effects on = B) and once with them unequipped (effects off = baseline A), with no backup swap. (B) is the planned variant, because no run happens before the install. In both variants: three runs per state, take the median of the three mean FPS values per state, compare the medians | Median FPS of B at most 5 % below the median of A (spec gate). Over 5 %: trim particle counts and measure again before acceptance |

**X12 states.** B is the package under test. A is the same mod without the new art: the state
installed before this package, which the project lead backs up to
`H:\SotN-Rollback\IsekaiHero\<date>-vor-vfx6\` before overwriting (mod head `b2768fd`: Divine
Judgment's EAE flames and System Breach, the six with their old membranes, no new ARTO or DLL
moments). Simplest honest order: measure A in a start before the install, then install and
measure B. If the install came first, A means swapping the mod folder back from that backup for
one start (an install step: it needs the project lead's slot and the owner's yes) and returning
to B after.

Known open points the run settles: whether hit art without a `NiMultiTargetTransformController`
plays its `mIdle` (X3, X4, X6); the +Z facing (X3, X4, X6 Thorncrown); whether Light Placer's
`models` light art applied by `ApplyArtObject` and whether its `fadeController` clock starts with
the art (X6: about 0.45 s Phoenix, 0.3 s Thorncrown); the landing tag `JumpLandEnd` (X6, X11);
the membrane alphas and particle counts, tuned by eye after the photos.
