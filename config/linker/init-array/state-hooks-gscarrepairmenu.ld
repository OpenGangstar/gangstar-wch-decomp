/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_state_hooks_gscarrepairmenu 0x0047a3e4 : { *state-hooks-gscarrepairmenu.o(.init_array) }
    .init_array_hud_manager_helpers 0x0047a484 : { *hud-manager-helpers.o(.init_array) }
    .init_array_menu_manager_helpers 0x0047a414 : { *menu-manager-helpers.o(.init_array) }
    .init_array_script_manager_helpers 0x0047a564 : { *script-manager-helpers.o(.init_array) }
}
