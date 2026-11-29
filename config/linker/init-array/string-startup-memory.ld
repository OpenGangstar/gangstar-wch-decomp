/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_memory 0x0047a3bc : { *string-startup-memory.o(.init_array) }
}
