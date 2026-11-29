/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_streamingsound 0x0047a5f4 : { *sdk-startup-streamingsound.o(.init_array) }
}
