/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_state_hooks_gssplash 0x0047a408 : { *state-hooks-gssplash.o(.init_array) }
}
