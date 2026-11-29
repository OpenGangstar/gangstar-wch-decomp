/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_lodscenenode 0x0047a3b8 : { *sdk-startup-lodscenenode.o(.init_array) }
}
