/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_wantedlevelmanager 0x0047a588 : { *ai-startup-wantedlevelmanager.o(.init_array) }
}
