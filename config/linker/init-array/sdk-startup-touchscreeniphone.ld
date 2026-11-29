/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_touchscreeniphone 0x0047a5c8 : { *sdk-startup-touchscreeniphone.o(.init_array) }
}
