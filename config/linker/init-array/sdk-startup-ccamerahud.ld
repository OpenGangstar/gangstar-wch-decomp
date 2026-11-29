/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_ccamerahud 0x0047a47c : { *sdk-startup-ccamerahud.o(.init_array) }
}
