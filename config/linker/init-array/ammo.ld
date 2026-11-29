/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ammo 0x0047a490 : { *ammo.o(.init_array) }
    .init_array_hud_element 0x0047a4b8 : { *hud-element.o(.init_array) }
}
