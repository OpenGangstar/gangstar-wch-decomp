/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_hit_warning 0x0047a4b4 : { *hit-warning.o(.init_array) }
    .init_array_hud_element 0x0047a4b8 : { *hud-element.o(.init_array) }
}
