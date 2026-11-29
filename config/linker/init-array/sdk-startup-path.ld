/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_path 0x0047a448 : { *sdk-startup-path.o(.init_array) }
}
