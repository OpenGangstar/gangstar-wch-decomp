/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_vehicle_cleanup 0x0047a460 : { *vehicle-cleanup.o(.init_array) }
}
