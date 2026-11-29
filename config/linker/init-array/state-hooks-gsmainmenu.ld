/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_state_hooks_gsmainmenu 0x0047a3fc : { *state-hooks-gsmainmenu.o(.init_array) }
    .init_array_menu_manager_helpers 0x0047a414 : { *menu-manager-helpers.o(.init_array) }
}
