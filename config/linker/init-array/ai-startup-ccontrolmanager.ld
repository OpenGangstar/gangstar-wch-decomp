/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_ccontrolmanager 0x0047a4f4 : { *ai-startup-ccontrolmanager.o(.init_array) }
}
