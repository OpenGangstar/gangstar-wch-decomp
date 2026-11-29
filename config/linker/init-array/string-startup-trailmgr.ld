/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_trailmgr 0x0047a5b0 : { *string-startup-trailmgr.o(.init_array) }
}
