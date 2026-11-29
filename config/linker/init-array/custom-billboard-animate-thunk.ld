/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_custom_billboard_animate_thunk 0x0047a430 : { *custom-billboard-animate-thunk.o(.init_array) }
}
