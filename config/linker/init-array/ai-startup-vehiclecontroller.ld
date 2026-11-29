/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_vehiclecontroller 0x0047a584 : { *ai-startup-vehiclecontroller.o(.init_array) }
}
