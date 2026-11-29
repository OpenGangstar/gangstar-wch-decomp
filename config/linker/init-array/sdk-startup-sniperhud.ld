/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_sniperhud 0x0047a48c : { *sdk-startup-sniperhud.o(.init_array) }
}
