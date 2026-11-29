/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_vector_startup_pbehaviormodel 0x0047a310 : { *vector-startup-pbehaviormodel.o(.init_array) }
}
