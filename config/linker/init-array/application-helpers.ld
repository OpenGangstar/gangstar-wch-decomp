/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_application_helpers 0x0047a3c4 : { *application-helpers.o(.init_array) }
}
