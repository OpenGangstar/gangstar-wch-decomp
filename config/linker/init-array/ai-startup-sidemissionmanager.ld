/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_sidemissionmanager 0x0047a5a4 : { *ai-startup-sidemissionmanager.o(.init_array) }
}
