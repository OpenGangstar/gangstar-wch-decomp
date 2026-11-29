/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_mission 0x0047a534 : { *ai-startup-mission.o(.init_array) }
}
