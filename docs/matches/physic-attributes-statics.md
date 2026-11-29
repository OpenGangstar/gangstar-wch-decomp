# PhysicAttributes static members

`PhysicAttributes.cpp` now defines its 23 static members instead of reaching
the retail storage through generated retail-address symbols:

- seven initialized material identifiers in `.data`: `MATERIAL_TYPE_SIDEWALK`
  = 1, then `PARK`, `BUILDING_BASE`, `INTERSECTION`, `CLIFF`, `WATER` and
  `DEATH_WATER` = 2 to 7;
- the navigation arrays, the Box2D world objects, `s_nodeCost`, `s_PoolID`,
  `s_currentUsed` and `MATERIAL_TYPE_ROAD` (0) in `.bss`.

`m_AStarStatusIncrement` is defined in the C-linkage mangled spelling that
`ComputeShortestPath` already uses (see
[physic-attributes-compute-shortest-path.md](physic-attributes-compute-shortest-path.md)).

`config/linker/data/ai-startup-physicattributes.ld` places each member at its
retail address. Its dependents (`ai-startup-character`, `ai-startup-npc` and
`ai-startup-playertest`) include the fragment before their catch-all
`/DISCARD/`.

## Declaration pad

The 23 definitions changed GCC 4.2's parse-time allocation enough to move
`GetHeight`'s register allocation; removing any single definition also
restored it. The no-code `WCH_ISEG_PAD` before `GetHeight` shrinks from 8 to
7 enumerators, which keeps every function of the unit byte-identical with all
definitions present.
