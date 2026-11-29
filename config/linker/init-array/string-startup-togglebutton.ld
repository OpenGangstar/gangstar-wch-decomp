/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_togglebutton 0x0047a4e4 : { *string-startup-togglebutton.o(.init_array) }
}
