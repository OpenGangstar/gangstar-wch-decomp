/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_animatedbutton 0x0047a498 : { *string-startup-animatedbutton.o(.init_array) }
}
