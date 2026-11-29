/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_soundmanager 0x0047a5ec : { *sdk-startup-soundmanager.o(.init_array) }
}
