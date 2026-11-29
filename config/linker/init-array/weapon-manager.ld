/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_weapon_manager 0x0047a510 : { *weapon-manager.o(.init_array) }
}
