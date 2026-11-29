/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_carbar 0x0047a4a4 : { *ai-startup-carbar.o(.init_array) }
}
