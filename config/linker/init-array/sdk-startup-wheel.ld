/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_wheel 0x0047a4f0 : { *sdk-startup-wheel.o(.init_array) }
}
