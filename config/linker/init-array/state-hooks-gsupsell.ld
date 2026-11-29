/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_state_hooks_gsupsell 0x0047a40c : { *state-hooks-gsupsell.o(.init_array) }
    .init_array_menu_manager_helpers 0x0047a414 : { *menu-manager-helpers.o(.init_array) }
}
