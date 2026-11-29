/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_state_hooks_gsmovieplayer 0x0047a400 : { *state-hooks-gsmovieplayer.o(.init_array) }
}
