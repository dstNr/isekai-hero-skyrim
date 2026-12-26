# In-game test plan

What still has to be tested by hand, and nothing else.

Two layers already run automatically — **don't spend time re-testing what they prove**:

- `node tools/check.mjs` — data tables, geometry, contracts, save-format wiring.
- The in-game self-test (`SelfTestKey` in the ini) — that forms resolve, keywords exist,
  sweeps find materials, hooks installed.

What neither can do is **anything that changes state**. A self-test that bought a node,
spent points and reverted them would corrupt the save it was meant to check. So this list
is exactly the set of "does the thing actually happen" questions.

## Before you start

1. Set `SelfTestKey = 0x57` (F11) in `IsekaiHero.ini`.
2. Load your save, press F11, and read the report in
   `Documents\My Games\Skyrim Special Edition\SKSE\IsekaiHeroSKSE.log`.
3. **If anything there says FAIL, stop and send me the log.** Everything below assumes
   the preconditions hold; testing features whose forms did not resolve just produces
   confusing results.

Log lines to keep an eye on throughout: the mod writes what it does, so a test that
"seems" to work but logged nothing usually did not work.

---

## Priority 1 — changed most recently, least proven

### 0.9 Nexus feedback (co-save, blessing choice, harvests, spell exclusions)

| Step | Expected |
|---|---|
| Load a reincarnated save with its `.skse` file. | Log `State loaded (reincarnated=true, …, chest=0x…, record=v16)`; self-test `co-save` PASS `read (v16)`. |
| Copy that save's `.ess` without its `.skse` under a new name, load it. | Log error `Co-save: no Isekai Hero record, but the character carries System abilities …`; HUD line about the missing System data; self-test `co-save` FAIL `LOST …`; no blessing choice appears by itself; no `Storage: removed … orphaned chest husk(s)`. Loading the original save afterwards shows the chest and its contents unchanged. |
| A new game. | Log `Co-save: no Isekai Hero record in this save — a character the System has not met yet` is NOT written (new game has no load); the blessing choice comes as usual. |
| Blessing choice. | Two buttons, NORMAL and TRANSMIGRATOR, gold. TRANSMIGRATOR opens HERO / ASCENDED / DORMANT / CUSTOM / BACK. BACK, Escape and pad B return to the first screen. Each gift then runs as before (FULL/SHATTERED, the CUSTOM builder). |
| Pick 8 plants with the defaults. | Log `Professions: N actions (harvest)` only on payouts; the action count rises by 2, not 8 (`State saved … ` professionActions in the co-save, or the payout every 100 picks). |
| With Adventurers Guild: complete a missive or clear a dungeon, get promoted. | Log `GuildBridge: listening …` after load; per event `GuildBridge: AG_MissiveCompleted '<title>' rank E -> +1 SP` (times the reward pace), a toast `Guild work recognised`, the points in the status panel. Before the reincarnation: no line, no points. |
| `AllSpellsExclude = Skyrim.esm|0x0001C789` (Fireball), then buy the every-spell node on a character that does not know it. | Log `SkillTree: N spells learned from tomes, 1 skipped by AllSpellsExclude`; Fireball not learned. |

### 1.0 The 0.9.1 fixes (#36, #37, #38)

Three reports, three checks. Test from the packaged archive in MO2 — `build.bat` does not
reach it. The log for all three is the modlist's:
`Documents\My Games\Skyrim.INI\SKSE\IsekaiHeroSKSE.log`.

**A rebound hotkey takes hold when the MCM closes (#37).** MCM, **System Hotkeys** page.

| Step | Expected |
|---|---|
| Set **Toggle threat labels** to F9, close the MCM. | The log gains a `UI: N hotkey(s) armed:` line that lists F9. |
| Press F9 in game. | The threat labels toggle. |
| Press F10 (the old key). | Nothing happens. |
| Set **Toggle threat labels** to unmapped, close the MCM, press F9. | Nothing happens, and the next `hotkey(s) armed` line no longer lists F9. |
| Unmap the System menu **Modifier** in the MCM, close it, press S alone. | The System panel opens (an unmapped key means no modifier, not a bogus key). |
| Open and close the journal twice, changing nothing. | The log gains **no** new `hotkey(s) armed` line - an unchanged table stays quiet. |

**The chest stays out of sight (#38).** On a **0.9.0 save that already has a chest.**

| Step | Expected |
|---|---|
| Open the storage from the status panel five times in an interior, and five times in an exterior. Each time, look around. | The chest is never visible, never standing next to you. |
| Take an item out and put one in. | Both work as before. |
| Read the log: each open and each close wrote a `Storage: chest 0x... after open` or `... at close` line (cell, z, player z, 3D loaded or not). | Present for every open. |
| Search the log for `is not where it was sunk`. | **No match.** If there is one, keep the file and send it: the line says how far above the sink depth the chest stood. |

**Readiness names what it waits for (#36).** Start a **new game** with `AutoStart` on.

| Step | Expected |
|---|---|
| Play through the intro, then read the log. | `Readiness: not ready — ...` lines during the intro, each naming the blocker (`3D not loaded`, `character creation open`, `loading screen`, `movement controls locked` with an `enabledControls=` mask, ...). One line per change, not one per tick. |
| Look for the line after the last blocker. | `Readiness: ready` appears. A later blocker (for example the loading screen when an alternate start teleports out of its chargen room) may log again, followed by another ready. |
| Look at what follows the first ready. | The boot sequence starts only after a `Readiness: ready` line. |

### 1.1 System Quests (new, and it touched the save format)

**Setting up.** Objectives now arrive on a **timer** — 12 game hours for the first of a
character's life, a day after each completed one. That is right for playing and useless
for testing, so put this in `IsekaiHero.ini` before you start:

```ini
[Quests]
FirstTaskHours = 0
TaskIntervalHours = 0

[Diagnostics]
QuestRerollButton = 1
```

With the first two at 0 the next objective is handed over within a second of the last one
ending, which is the only way to walk this table in one sitting. The third adds a **NEW
TASK** button to the status panel that re-rolls the objective on the spot — you cannot
choose which quarry you draw, so without it testing a specific one means hunting whatever
the dice picked.

**Put all three back afterwards.** They exist for this table and they undo the feature
they test: with them on you will never see the behaviour the rows below are about.

The seven quarries and where to find one quickly:

| Objective | Kill | Where |
|---|---|---|
| Draugr | `ActorTypeUndead` | any barrow — Bleak Falls Barrow is next to Riverwood. Skeletons and vampires count too. |
| wild beasts | `ActorTypeAnimal` | wolves on any road |
| Dwarven automata | `ActorTypeDwarven` | any Dwemer ruin |
| Daedra | `ActorTypeDaedra` | **fastest of all: conjure an atronach and kill it.** It is your summon, so it is a teammate, and it is Daedra. |
| giants | `ActorTypeGiant` | the camps around Whiterun |
| trolls | `ActorTypeTroll` | mountain passes; the road to High Hrothgar |
| dragons | `ActorTypeDragon` | the slowest one to test; leave it |

To spawn one instead, open the console, click nothing, and use a leveled list — e.g.
`player.placeatme 0003BCBC 1` for a draugr. `help "troll" 4` lists what your load order
has if you want a different one.

| Step | Expected |
|---|---|
| **Leave the ini at its defaults.** Start a new character and open the status panel straight after the blessing. | **No objective**, and `none — the System is quiet for another 12h`. Nothing is handed over at rebirth. |
| Sleep 12 game hours. | The first objective arrives on its own — a banner, no menu involved — and it is **wild beasts**, not a random draw. |
| Now set both ini values to 0 and reload for the rest of this table. | The next objective appears within a second of the last one finishing. |
| Load a save. Open the status panel (`RShift+S`). | An **Objective** row: a target, a progress bar, `0 / N`, and `+X SP`. |
| Press **NEW TASK**. | Panel comes straight back with a **different** objective at `0 / N`, and a **banner appears top-centre** naming it. |
| Kill one matching creature (the objective names which). | Counter goes up by exactly **1**, and a line fades in top-centre: `Draugr   1 / 25`. |
| Kill several in a row. | **One** line counting up, not one per kill — progress toasts replace each other. |
| Finish it, then check the status panel. | No objective. Instead: `none — the System is quiet for another Nh`. |
| Wait or sleep out that countdown. | The next objective arrives **on its own**, with a banner, without opening any menu. |
| Compare the target count at level 5 and at level 50. | The higher-level character is sent after noticeably more, and paid proportionally more. |
| At a low level, press NEW TASK repeatedly. | Never dragons or giants — those need level 25 / 20. |
| Let a follower land the killing blow on one. | Counter still goes up — teammates count on purpose. |
| Kill it with a poison, a rune or a summon instead of in melee. | Counter still goes up. Anything the player or a teammate causes counts; that is deliberate, since a mage or a sneak lands few direct blows. |
| Kill something that does *not* match. | Counter does **not** move. |
| Finish the objective. | Level-up sting, System Points increase by the advertised amount, and the next objective follows once the interval is up. |
| Save, quit to desktop, reload. | Same objective, same progress — **and no second objective handed out on the way in**. |

**This last row is the important one.** The objective, its snapshotted target and payout,
the clock and how many objectives the character has had all live in the co-save (v13). If
progress resets to 0 on reload, none of it is persisting; if a **fresh** objective appears
every time you load, the clock is not.

> A counter that never moves at all, on every quarry, points at the kill detection.
> A counter that never moves for **one specific** quarry points at that keyword. That is
> not hypothetical: "Falmer" hunted `ActorTypeFalmer`, which does not exist, and the
> objective could never be finished. `node tools/check.mjs` now fails on an invented
> keyword, and the in-game self-test reports one that is missing from your load order.

### 1.1b Mob danger level (threat labels)

No longer a purchase and no longer a panel — the verdict floats over the actor itself. The
`System Analysis` skill-tree node and the `AnalyzeKey` setting are gone; a save that bought
the node gets its **10 SP refunded on the next load** (the log says so). The old `V`
binding is gone entirely — the display now has an off/on key of its own on **`F10`**
(`ThreatLabelKey`), which is a different job from analysing one target.

| Step | Expected |
|---|---|
| Load a save that had bought System Analysis. | Log: `'System Analysis' was removed from the tree — refunding 10 SP`, and the points are there. |
| Point the crosshair at a wolf. | A coloured verdict floats above it. |
| Look away from it, while it is still calm. | The label goes. The default labels what you aim at, nothing else — until something attacks. |
| Let it attack you. | It keeps its label without being aimed at, and so does anything else fighting you. |
| Walk past a sleeping bandit camp without waking it. | **No labels.** This is the row the default exists for — `hostile` would mark every one of them from across the valley. |
| Back away from something that is fighting you. | The label shrinks and dims with distance, then disappears past the range — but stays **readable** the whole way. Dimming past legible is the bug this row is for. |
| Look at one against snow, and again against a dark cave wall. | Readable on both. The text is outlined, so no glyph edge ever lies directly on the scene. |
| Stand in a market square. | No labels on townspeople. |
| Press **`F10`** (`ThreatLabelKey`). | `Threat display OFF` top-centre, and every label goes. Press again for `ON`. |
| Save, quit, reload after switching them off. | They are back **on** — the toggle is a display switch, not part of the character. |
| Set `ThreatLabelTargets = hostile`, reload. | Every enemy in range is marked again, noticed or not (the pre-0.6.2 behaviour). |
| Set `ThreatLabelTargets = all`, reload. | Now everyone has one, shopkeepers included. |
| Set `ThreatLabelTargets = crosshair`, reload. | Only what you are looking at, even mid-fight. |
| Set `ThreatLabels = 0`, reload. | None at all — but `F10` still brings them up for the session. |
| Open the inventory or a menu. | Labels vanish while it is up — they are world-anchored and the camera is elsewhere. |

The four verdicts come from **target level minus your level**, nothing else:

| Difference | Verdict |
|---|---|
| +20 or more | `LETHAL` |
| +5 to +19 | `DANGEROUS` |
| −14 to +4 | `MANAGEABLE` |
| −15 or less | `TRIVIAL` |

> Most Skyrim enemies are **level-scaled**, so they track your level and land in
> `MANAGEABLE` almost every time. That is correct behaviour, not a bug — but it means you
> have to seek out the other three deliberately. Reliable checks: a chicken or a rabbit
> for `TRIVIAL`; a Giant (level 32) or a Dragon Priest for `DANGEROUS`/`LETHAL` at a low
> level. `player.setlevel 5` before looking at a giant makes both extremes reachable in
> one go.
>
> Analysis is **switched off in Skyrim VR** — the crosshair lookup it needs resolves
> through an SE/AE-only address. It says so rather than guessing.

### 1.1c Manual start and text speed (new settings)

Both live in `[System]` in the ini, and the deployed ini is **kept** by `build.bat` — add
the keys to the one under `Data\SKSE\Plugins` or delete it, or you will be testing the
defaults.

| Step | Expected |
|---|---|
| `AutoStart = 0`, start a **new character**. | Nothing happens when you take control — no messages, no blessing menu. The log says *Reincarnation held: AutoStart = 0*. |
| Walk somewhere else, wait, open a container. | Still nothing. |
| Press the System hotkey (Right Shift + S). | The boot sequence runs from there: the three messages, then the blessing menu. |
| Press the hotkey again after choosing. | Normal status panel — the boot runs once, as before. |
| `AutoStart = 1` (or delete the key), new character. | Unchanged from 0.7.0: it fires by itself once you are in control. |
| `TextSpeed = 3`, open any panel. | Text types out about three times as fast. |
| `TextSpeed = 0`. | No typing at all — the full text is there the moment the panel opens. |
| `TextSpeed = 1`, open a long panel and **click it** while it types. | Jumps to the full text, buttons appear. The click must **not** press a button. |

### 1.1d Controller support (new, and nobody here plays on one)

Needs an Xbox-layout controller, a flat (non-VR) game, and Magelight UI's controller layer
on (its default; the log line `the gamepad layer is off` means it is not, and then the pad
cannot move or press anything in our screens, only B still closes them). The pad works our screens as keys: d-pad and left stick are
the arrow keys and move the **focus**, A is Enter, B is Escape, a right-stick click swaps
to a pointer. Test with the **keyboard unplugged in spirit** — do not touch it once the
panel is open.

| Step | Expected |
|---|---|
| Load a save, hold **LB** and tap **Back**. | The status screen opens. (LB also fires a shout — expected, see the ini.) |
| Tap **Back** on its own. | Nothing from us — whatever Back normally does. |
| On the status screen, press **d-pad down** once. | A button takes the focus (Skill Tree first) and is visibly highlighted. |
| Move with the **d-pad**, then with the **left stick**. | The focus steps to the nearest button in that direction, one step per push; it never jumps across the screen or gets stuck. |
| Focus **Skill Tree**, press **A**. | The skill tree opens in the same window, without a close and reopen. |
| In the tree, move between nodes with the d-pad, focus an affordable node, press **A**. | The node is bought; the focus stays on it after the re-push. |
| Press **B** on the tree. | The view closes — and Skyrim's own menus do **not** open behind it. Open the status screen again: it plays the flicker-on, not a silent swap. |
| Open the **Shop** with the pad: shelves and cards. | The focus reaches the shelf buttons and the cards; A on a shelf switches it, A on a card buys. |
| Click the **right stick** in the tree, move the left stick, press **A** on a node. | A pointer appears and moves with the stick; A clicks under it. A second right-stick click gives the focus back. |
| Trigger a panel with one button (a milestone reward: **ACCEPT**). Press **A**. | The panel answers and closes. B does the same. |
| On the **blessing choice**, press **B**. | Nothing: a decision ignores B. Move to an answer and press A. |
| Status → **Reboot**, press **B** on the red confirm. | It counts as CANCEL: back on the status screen, nothing rebooted. |
| Check the log for `hotkey(s) armed`. | The list shows both the keyboard key and `pad 0x0020 (BACK) + pad 0x0100 (LB)`. |
| Set `GamepadMenuButton = None`, reload. | No controller binding at all; the keyboard key still works. |
| Set `GamepadMenuButton = B`, reload. | Refused, with a line in the log saying why (B closes panels). |

> The one to watch is the **device collision**: D-pad up and ESCAPE are both `0x0001`. Bind
> `GamepadMenuButton = DPadUp` and confirm that pressing ESC does *not* open the menu, and
> that D-pad up does.

### 1.1e REBOOT hands the body back (co-save v14, so test old saves too)

| Step | Expected |
|---|---|
| New character, take **ASCENDED / Full**. | Skills 100, Health/Magicka/Stamina at 600, the usual grant. The character level is whatever it already was. |
| Note `player.getlevel`, then buy a few skill-tree nodes and play on a few levels. | Points spend as usual. |
| Press **REBOOT**, read the confirm text. | A red panel with CANCEL and REBOOT swaps in over the status screen. It says what is undone and what is not - no promise of a clean slate, and it says the skill tree is refunded rather than kept. |
| Press **CANCEL**. | Back on the status screen, nothing changed. Press Reboot again, then **Escape**: the same as CANCEL. |
| Confirm, then take **NORMAL**. | Skills and Health/Magicka/Stamina are back to what they were before the first blessing. The **character level is untouched** - the levels played since the blessing are still there. Milestones and storage are untouched, and the System Points spent on the tree are back in the pool with the tree cleared. |
| REBOOT a second time, take ASCENDED again, then REBOOT again. | Still returns to the ORIGINAL mortal body, not to the ASCENDED one. The baseline is captured once and never overwritten. The level still never moves. |
| Take NORMAL on a fresh character, then REBOOT. | Nothing to restore, and the panel says so - no grant was ever applied. |
| Load a **0.7.x save** and REBOOT. | Works as before; the confirm text says a character from before the update keeps what it was given. |
| Load a 0.7.x save, save it, load it again. | No warnings in the log. v13 saves must still read. |

| Set `ThreatLabelResources = 1`, aim at a mage. | Two thinner bars under the health bar - blue magicka, green stamina - and the frame is taller, growing UPWARD so it never covers the face. |
| Watch the mage cast. | The blue bar drains. |
| Aim at a wolf with the same setting on. | **One** bar only. An animal has no magicka, and an empty bar would read as "drained" rather than "not applicable". |
| Set `ThreatLabelNumbers = 0` with resources still on. | Bars, no figures on any of them. |
| Walk backwards until the label is small. | The extra bars shrink with everything else and never overlap the name. |

### 1.2 The storage no longer arrives stocked

This inverted how the Dimensional Storage works, so it is worth confirming end to end.

| Step | Expected |
|---|---|
| Start a **new character**, take HERO or ASCENDED, Full. | Storage opens and is **empty**. (It used to arrive with thousands of everything.) |
| Open the Shop, buy **Smithing Materials** (5 SP). | Points drop by 5; storage now holds ingots, leather, gems. |
| Buy it again. | Quantities roughly double — packs stack. |
| Buy **Alchemy Crate** (15 SP). | Ingredients appear, far more of each than the small pack. |
| Try to buy something you cannot afford. | Card is dimmed, clicking does nothing, **no points are lost**. |
| Load an **old save** whose chest was already full. | Contents unchanged — old saves keep what they had. |

### 1.2b The storage is the player's own property (reported bug)

Two players reported this independently: transferring anything in or out **inside an
NPC-owned building** counted as theft — a bounty, items flagged stolen, and a follower
turning hostile. The chest carried no owner, so it inherited the owner of whatever cell it
had been moved into.

Test it where it went wrong. **Haelga's Bunkhouse in Riften** is the reported case; any inn,
shop or NPC house does.

| Step | Expected |
|---|---|
| Walk into an inn or a shop, **with a follower**, and open the storage. | Container menu opens as usual. |
| Deposit something valuable — a few thousand gold will do. | **No bounty, no "stolen" tag, the follower stays friendly.** |
| Take it back out. | Same: nothing is flagged, nothing is charged. |
| Leave, check your bounty in the Hold. | Unchanged from before you walked in. |
| Run the **self-test** (the key in `IsekaiHero.ini`). | `storage chest ownership — the player's own`. |
| Repeat with a **save made before this fix**. | Same result: the owner is repaired on the next access, not only for new chests. |

> Items that were **already** flagged stolen stay flagged. That is deliberate — clearing the
> flag on anything placed in the storage would turn it into a laundering machine for
> genuinely stolen goods, which vanilla containers are not.

### 1.2c The System no longer moves the world (#29)

The blessing used to set the character level, which pulled every scaling enemy to its
ceiling. Test on the modlist, from the packaged archive — `build.bat` does not reach it.

| Step | Expected |
|---|---|
| Reincarnate a fresh character as ASCENDED, read the log. | `attrTarget=600`, and `attr=+500` on a character still at the 100 baseline. No `level=` in the line at all. |
| `player.getlevel` in the console straight after. | The character's own level, unchanged by the blessing. |
| Fight a scaling enemy near the start. | It is at its own level, not at a ceiling. |
| Save, reload, `player.getlevel` again. | The same number. Nothing re-asserts it, nothing reverts it. |
| Load an **existing ASCENDED save** made before this build. | The log says `Level grant retired: level 150 -> N (one-shot migration)`. Attributes, skills, perks and points unchanged. |
| Load that same save a second time. | **No second migration line.** The flag held. |
| In the same session, load a save the System has never touched. | Level untouched. This is the reported ActorBase bug. The migration still writes `actorData.level` and nothing reverts it afterwards, so a carry-over is not impossible - but the number it writes is now the character's own earned level rather than 150, so the reported symptom (a level-1 character at 150, firing level-gated quest mods) should not appear. Report it if it does. |
| A DORMANT character crossing level 80. | Awakens to ASCENDED; the world does not jump. |
| Set `NodeEffectScale = 2.0`, reload an existing character. | Node bonuses double. Reload again — they do not double a second time. |
| Set `NodeCostScale = 2.0`, load an existing character. | Prices unchanged: the snapshot holds. Self-test reports `node price scale x1.00`. |
| REBOOT that character and choose ASCENDED again. | Prices now doubled, self-test reports `x2.00`, and a respec refunds exactly what was paid. |
| Run the **self-test**. | `level grant retired — the System no longer sets the character level`. |

### 1.2d The System weapons (shop shelf ARMAMENTS)

Five weapons: Sovereign Oathblade, Fallen Star Greatblade, Abyss Fang, Frostbound Reaver and
Ascended Stormbow. Repeat this for any release that touches `meshes\`, `textures\`, the plugin or the shop
catalog. From the **packaged archive** — `build.bat` does not carry assets.

The rows are written for the sword; run them for each weapon, then the table below them.

| Step | Expected |
|---|---|
| Open the Shop. | An **ARMAMENTS** shelf after ELIXIRS with five cards and icons. Each card shows the weapon's damage and critical: sword 15/8, greatsword 26/13, dagger 12/6, war axe 16/8, bow 20/10. |
| Buy each one (40, 45, 30, 40, 45 SP). | The points go down by the price, one weapon lands in the inventory, lying straight in the item view. |
| Equip it. | In the hand at a believable size — as long as an iron sword, the hand on the leather between pommel and sun. |
| Draw and sheathe. | One-handed animations; sheathed, it hangs whole at the hip (no scabbard, by design). |
| Switch to first person. | **This** blade, not an iron sword. |
| Look at the stones for ten seconds, in the hand and in the inventory. | Their light drifts and pulses, single facets spark, a short star now and then; the strands in the blade run to the tip and pulse along. Nothing flickers, no flat sheet shows from the side. |
| Enchant it with Divine Judgment, then with another System enchantment. | The effect lies on steel and gold. No lit rectangles or discs around stone and blade (the glow sheets must stay out of it). |
| Swing it in first person; look at the hand. | The hand clears the sun's rays and the hub. |
| Turn to the edge and to the back of the blade. | No holes, the same stones on both sides. |
| Stand in the dark with Light Placer installed. | Stone and blade throw a warm, slowly pulsing light on hand and surroundings. |
| In a True PBR setup, compare with a PBR weapon. | Steel and gold reflect like metal, neither black nor white; without PBR the plain textures show, never purple. |
| Drop it, then pick it up. | It lands on the ground, and returns with its name and stats. |
| Look at the blade under a torch or a raking light. | Carved detail reads as carved. If it reads raised, the normal map's green channel is inverted — see the weapon guide's texture stage in the [asset pipeline](https://github.com/dstNr/isekai-asset-pipeline). |

| Weapon | Also look at |
|---|---|
| Fallen Star Greatblade | Two-handed grip and animations, on the back when sheathed. The lava flows between the stone halves; the broken pieces near the tip stay with the blade; embers rise and do not hang in the air behind it. |
| Abyss Fang | Hangs at the hip like a dagger. The stars drift inside the crystal; the blade is no flat violet shape from the side. |
| Frostbound Reaver | The edge points forward, on the hip and in the hand. The ice is clear and not milky; the frost mist falls and stays small. |
| Ascended Stormbow | **Draw it slowly:** limbs and string bend together, no feather or stone stays behind or tears off, the arrow sits on the string. Lightning runs along both limbs. On the back it does not cut through the body more than a vanilla bow. |

**The armour sets:**

| Step | Expected |
|---|---|
| Select the card Sovereign Armor Set. | 90 SP, "5 pieces", and five lines: cuirass 54, gauntlets 20, boots 20, diadem 25, cape 10. |
| Select the card Fallen Star Armor Set. | 90 SP, "5 pieces", the same five values, the fourth line is the crown. |
| Select the card Rimebound Armor Set. | The same again, with a crown. |
| Select the card Abyssal Armor Set. | 90 SP, "5 pieces", and five lines: cuirass 46, gauntlets 15, boots 15, diadem 19, cape 8. |
| Buy each once. | 90 points go, one of each of the five pieces lies in the storage. |
| Wear the Fallen Star set, as a woman and as a man; draw a weapon, sneak, run and turn. | No skin comes through the gauntlets. The cape and the waist cloth swing and settle; the cape does not hang in the legs. Lava and embers glow, no surface is purple or black. The woman stands on her heels, not in the ground. |
| Wear the Sovereign set, then the Rimebound set; go through doors, draw a weapon from the back, look round in third person. | The sun disc and the ice arch do not block the view; cape, skirt and front cloth swing and settle, no skin or heel comes through. |
| Wear the Abyssal set, as a woman and as a man; make a fist, draw a weapon, sneak, run and jump, look at it by day and by night. | The inventory calls every piece light armour. The star cloth of the skirt stays visible under the open cape, both swing and settle. No skin comes through the gauntlets; the horns of the diadem do not block the view. Stones and star cloth glow softly. |
| Wear each of the four cuirasses, stand still for ten seconds, then walk and turn. | Sovereign: a gleam crosses the sun disc about every eight seconds. Fallen Star: embers rise round halo and shoulders. Rimebound: mist falls through the arch and down the cape. Abyssal: stars drift through the skirt and swing with it. No hard edges, no flicker, no jump when a round ends. |
| Set a body preset with OBody, then change it. | The armour follows the body. |

**Goods from other mods** (installer option "Shop goods from other mods"):

| Step | Expected |
|---|---|
| Install with the option and with Kingsglaive, Radiant Bow, and Phalanx and Soulmass Magic. Open the Shop. | Eleven more cards after the Stormbow: three swords (45 SP) with damage and critical, the Radiant Bow tome (40 SP), seven tomes (15 to 30 SP) with the text of their spell. Every card has an icon. |
| Buy one sword and one tome, take them out of the storage. | The points go down by the price. The sword can be equipped, reading the tome teaches its spell. |
| Untick one of the three mods and start again. | Its cards are gone, the others stay. `IsekaiHeroSKSE.log` names each missing item. |
| Install without the option. | The five System weapons only. |

### 1.3 Mastery tiers (the cost maths changed, and so did respec)

| Step | Expected |
|---|---|
| Hover a mastery node (Beast of Burden, Storm Ward, …) at rank 0. | Shows its base cost. |
| Buy ranks and watch the price. | Cost **rises every 2 ranks** — the tier changes (Novice → Adept → …). |
| Reach rank 10. | Level-up flourish fires, the node reads **Grandmaster**, and it can no longer be bought. |
| Check the actual stat in the magic menu / character sheet. | The bonus matches what the node advertised, times the rank. |
| Press **Respec**, confirm. | Refund equals **everything you actually paid**, not `base × rank` — the tiers made later ranks dearer. Stats revert. |

> The refund figure is the one to watch. Getting it wrong would quietly hand out or eat
> System Points, and nothing else would tell you.

---

## Priority 2 — long-standing features, but nothing automated proves they work

### 2.1 Skill tree effects actually land

| Node kind | How to confirm |
|---|---|
| Attribute nodes (Vital Surge, Enduring Vigor, Iron Skin) | The stat rises, and the `System:` ability under **Active Effects** shows the new total. |
| `kDirectStat` nodes (Fleet of Foot, Storm Ward) | The value changes on the character sheet. These write the actor value directly and do **not** appear as an ability. |
| Knowledge unlocks (the four Omniscience nodes) | Shouts appear and are usable; enchantments are listed at a table without disenchanting; every ingredient effect is known; spells are in your book. |
| Allure Omniscience (only with Allure - Pact of the Mazken and its pact made) | After closing the window Allure is 100 and all its perks are learned; before the pact, and as a werewolf or vampire lord, the node is not in the tree. |
| Perk Synthesis | Perk points go up by 5 per purchase, and it stops paying at 255. |

**Reload after buying** and confirm everything above still holds — knowledge unlocks and
direct stats are re-derived on load rather than stored, so a load is a real test of them.

### 2.2 Crafting reads the storage in place

The subtlest feature in the mod, and entirely untested by automation.

| Step | Expected |
|---|---|
| Put materials **only** in the Dimensional Storage, carry none. | |
| Stand at a forge. | Recipes you can only afford from storage are listed and craftable. |
| Craft one. | Materials disappear **from the storage**, item appears in your inventory. |
| Same at an alchemy table and an enchanting table. | Stored ingredients and filled soul gems are offered. |
| With a full overhaul (CCOR etc.) installed. | Recipes gated behind "do you carry this?" still appear. |

### 2.3 Milestones

| Step | Expected |
|---|---|
| Complete any quest from the table (e.g. *Before the Storm*). | Flourish, a title, a passive, System Points. |
| Install the mod on a save that already finished several. | On load, a single **SYNCHRONISED** summary that recognises them all retroactively — not one popup per quest. |

### 2.4 Blessings and reboot

| Step | Expected |
|---|---|
| New game → all five choices (Normal, Hero, Ascended, Shattered, Dormant, Custom). | Each grants what the README describes. |
| Dormant: level to the threshold. | It awakens on its own, with a notification. |
| Status panel → **Reboot**, confirm. | Blessing choice re-opens; milestones, tree and points are kept. |

### 2.5 The storage codex

Needs `StorageCodex = 1`. Do it once with a pausing inventory and once with an unpaused one
(Skyrim Souls).

| Step | Expected |
|---|---|
| Use the **Storage Codex** in the inventory. | Nothing opens yet, and the item is **still there**. |
| Close the inventory. | The System panel opens. |
| Press **Storage**. | The chest opens; the log has no `another item menu is up` line. |

### 2.6 Quest shouts wait for their quest

| Step | Expected |
|---|---|
| Buy Thu'um Omniscience on a character that never met Odahviing, Durnehviir or Miraak's stones. | Log `… 3 held for their quest`; Call Dragon, Summon Durnehviir and Bend Will are not in the magic menu, all other shouts are. |
| Learn the first word of Bend Will at its wall, save and load. | Log `… 2 held for their quest`; Bend Will has all three words. |
| Load a save that bought the node before this change. | `0 held for their quest`; the shouts are all still there. |

---

## Priority 3 — visual, and only you can judge it

Nothing here can fail automatically; the checks only prove nothing overlaps.

- Skill tree: are the zone
  frames sensible, the icons legible, the names readable, the mastery rail usable?
- Shop cards: do the icons read as what they sell?
- The status panel with a long title list (79 milestones) — does it still scroll and fit?
- The level-up flourish.

---

## Not testable yet

- **The System potions** — no ESP records exist, so their shop cards are hidden by design.
  See `CREATION_KIT_ESP.md` Part H.
- **VR** — no test environment on this side. See `VR.md`.

---

## When something fails

Send the log (`IsekaiHeroSKSE.log`) plus the F11 self-test report, and say which row of
which table above. The log records what the mod believed it was doing, which is usually
enough to tell "it did not run" from "it ran and did the wrong thing" — and those two
have completely different causes.
