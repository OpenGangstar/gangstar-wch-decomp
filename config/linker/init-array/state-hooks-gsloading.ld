/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_state_hooks_gsloading 0x0047a3f8 : { *state-hooks-gsloading.o(.init_array) }
}
