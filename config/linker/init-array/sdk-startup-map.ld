/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_map 0x0047a4bc : { *sdk-startup-map.o(.init_array) }
}
