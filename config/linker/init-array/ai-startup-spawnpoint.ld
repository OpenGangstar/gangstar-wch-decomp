/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_spawnpoint 0x0047a458 : { *ai-startup-spawnpoint.o(.init_array) }
}
