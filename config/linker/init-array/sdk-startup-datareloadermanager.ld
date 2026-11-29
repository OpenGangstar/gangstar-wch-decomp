/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_datareloadermanager 0x0047a5c0 : { *sdk-startup-datareloadermanager.o(.init_array) }
}
