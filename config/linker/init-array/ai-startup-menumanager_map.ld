/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_menumanager_map 0x0047a418 : { *ai-startup-menumanager_map.o(.init_array) }
}
