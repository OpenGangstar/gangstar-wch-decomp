/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_transformation 0x0047a45c : { *sdk-startup-transformation.o(.init_array) }
}
