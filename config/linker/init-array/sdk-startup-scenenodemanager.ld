/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_scenenodemanager 0x0047a474 : { *sdk-startup-scenenodemanager.o(.init_array) }
}
