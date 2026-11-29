/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_script_manager_helpers 0x0047a564 : { *script-manager-helpers.o(.init_array) }
}
