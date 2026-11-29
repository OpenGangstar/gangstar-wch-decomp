/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_snipercontrolhandler 0x0047a500 : { *ai-startup-snipercontrolhandler.o(.init_array) }
}
