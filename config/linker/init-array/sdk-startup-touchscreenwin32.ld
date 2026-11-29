/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_touchscreenwin32 0x0047a5cc : { *sdk-startup-touchscreenwin32.o(.init_array) }
    .init_array_string_startup_touchscreenbase 0x0047a5c4 : { *string-startup-touchscreenbase.o(.init_array) }
}
