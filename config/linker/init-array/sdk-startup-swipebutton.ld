/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_swipebutton 0x0047a4dc : { *sdk-startup-swipebutton.o(.init_array) }
}
