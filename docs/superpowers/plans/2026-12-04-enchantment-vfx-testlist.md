# System Enchantment VFX — test list

For collected runs in the SotN modlist, through the test bridge. Build under test: the
`feat/system-enchantments` head named in the hand-off (the spike: package
`IsekaiHero-v1.0.0-vfxspike.7z`). The deploy into the modlist goes through the SotN project
lead. Looks are photographed with `camera_frame` and judged from the photos; a missing texture
shows as purple.

Setup: a `SotNTest_` save of a bound character with a one-handed sword enchanted with Divine
Judgment (or the System enchanting path that grants it), in a lit interior and an exterior at
night.

| # | Check | How it is measured | Pass |
|---|---|---|---|
| X0 | Divine Judgment blade art (spike) | Equip the Divine Judgment sword, draw it; photograph the blade with `camera_frame` in third person and in first person; sheathe; draw again, then unequip | Gold motes rise from the blade in third and first person; they end on sheathe and on unequip; no purple texture |

Rows X1–X12 follow in Task 8 of the plan.

Known open points the spike settles: whether the particle writer's blocks play in the engine at
all; the motes' size (radius 5 with ±20 % variation) and whether ~33 additive motes read as
separate motes or as a glow strip; how the variation, colour fade and planar gravity behave in
game.
