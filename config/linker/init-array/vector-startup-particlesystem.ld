/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_vector_startup_particlesystem 0x0047a30c : { *vector-startup-particlesystem.o(.init_array) }
}
