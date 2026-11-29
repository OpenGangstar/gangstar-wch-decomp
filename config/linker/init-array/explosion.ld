/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_explosion 0x0047a504 : { *explosion.o(.init_array) }
}
