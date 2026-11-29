/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_accelerometerwin32 0x0047a5d8 : { *sdk-startup-accelerometerwin32.o(.init_array) }
}
