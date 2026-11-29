/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_staticsound 0x0047a5f0 : { *string-startup-staticsound.o(.init_array) }
}
