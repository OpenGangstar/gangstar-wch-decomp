/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_string_startup_accelerometeriphone 0x0047a5d4 : { *string-startup-accelerometeriphone.o(.init_array) }
    .init_array_sdk_startup_accelerometerbase 0x0047a5d0 : { *sdk-startup-accelerometerbase.o(.init_array) }
}
