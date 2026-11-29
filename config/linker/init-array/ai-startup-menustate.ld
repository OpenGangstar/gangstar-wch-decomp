/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_menustate 0x0047a41c : { *ai-startup-menustate.o(.init_array) }
    .init_array_ai_startup_menuwidget 0x0047a420 : { *ai-startup-menuwidget.o(.init_array) }
    .init_array_menu_manager_helpers 0x0047a414 : { *menu-manager-helpers.o(.init_array) }
}
