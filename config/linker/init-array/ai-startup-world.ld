/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_world 0x0047a478 : { *ai-startup-world.o(.init_array) }
}
