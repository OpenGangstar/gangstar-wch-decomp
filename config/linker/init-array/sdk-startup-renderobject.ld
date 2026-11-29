/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_renderobject 0x0047a450 : { *sdk-startup-renderobject.o(.init_array) }
}
