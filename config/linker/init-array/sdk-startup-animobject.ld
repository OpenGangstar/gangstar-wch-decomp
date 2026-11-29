/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_animobject 0x0047a5b4 : { *sdk-startup-animobject.o(.init_array) }
}
