/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_asprite_startup 0x0047a5b8 : { *asprite-startup.o(.init_array) }
}
