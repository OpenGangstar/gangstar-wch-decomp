/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_wanted_update_thunk 0x0047a588 : { *wanted-update-thunk.o(.init_array) }
}
