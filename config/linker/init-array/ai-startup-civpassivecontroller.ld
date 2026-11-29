/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_civpassivecontroller 0x0047a570 : { *ai-startup-civpassivecontroller.o(.init_array) }
}
