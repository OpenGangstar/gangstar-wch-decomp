/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_ccolladaconverter 0x0047a37c : { *string-startup-ccolladaconverter.o(.init_array) }
}
