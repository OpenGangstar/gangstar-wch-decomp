/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_confootcontrolhandler 0x0047a4fc : { *ai-startup-confootcontrolhandler.o(.init_array) }
}
