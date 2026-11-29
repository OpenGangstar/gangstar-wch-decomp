/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_radio 0x0047a4c8 : { *string-startup-radio.o(.init_array) }
}
