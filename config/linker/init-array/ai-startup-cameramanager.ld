/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_cameramanager 0x0047a518 : { *ai-startup-cameramanager.o(.init_array) }
}
