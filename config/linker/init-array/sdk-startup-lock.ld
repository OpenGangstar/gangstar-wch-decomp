/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_lock 0x0047a440 : { *sdk-startup-lock.o(.init_array) }
}
