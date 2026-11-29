/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_guardcontroller 0x0047a57c : { *ai-startup-guardcontroller.o(.init_array) }
}
