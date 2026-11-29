/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_rocket 0x0047a508 : { *rocket.o(.init_array) }
}
