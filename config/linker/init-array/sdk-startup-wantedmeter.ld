/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_wantedmeter 0x0047a4ec : { *sdk-startup-wantedmeter.o(.init_array) }
}
