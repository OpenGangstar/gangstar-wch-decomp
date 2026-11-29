/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_checkpoint 0x0047a42c : { *ai-startup-checkpoint.o(.init_array) }
}
