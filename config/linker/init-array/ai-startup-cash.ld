/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_cash 0x0047a4a8 : { *ai-startup-cash.o(.init_array) }
}
