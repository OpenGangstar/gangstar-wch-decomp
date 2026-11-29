/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_vector_startup_psmanager 0x0047a318 : { *vector-startup-psmanager.o(.init_array) }
}
