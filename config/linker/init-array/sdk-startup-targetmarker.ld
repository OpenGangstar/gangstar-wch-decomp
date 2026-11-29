/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_targetmarker 0x0047a4e0 : { *sdk-startup-targetmarker.o(.init_array) }
}
