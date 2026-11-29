/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_armorbar 0x0047a49c : { *ai-startup-armorbar.o(.init_array) }
}
