/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_spygauge 0x0047a4d8 : { *ai-startup-spygauge.o(.init_array) }
}
