/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_achievements 0x0047a594 : { *achievements.o(.init_array) }
}
