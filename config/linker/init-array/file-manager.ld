/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_file_manager 0x0047a3c0 : { *file-manager.o(.init_array) }
    .init_array_path_name 0x0047a3b4 : { *path-name.o(.init_array) }
}
