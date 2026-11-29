/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_npccontroller 0x0047a580 : { *ai-startup-npccontroller.o(.init_array) }
}
