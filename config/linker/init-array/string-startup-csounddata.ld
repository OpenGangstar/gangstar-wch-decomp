/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_csounddata 0x0047a5e4 : { *string-startup-csounddata.o(.init_array) }
}
