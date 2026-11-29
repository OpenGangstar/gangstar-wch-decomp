/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_save_game 0x0047a590 : { *save-game.o(.init_array) }
    .init_array_gs3d_stuff 0x0047a3d4 : { *gs3d-stuff.o(.init_array) }
    .init_array_path_name 0x0047a3b4 : { *path-name.o(.init_array) }
    .init_array_level_object 0x0047a46c : { *level-object.o(.init_array) }
    .init_array_weapon 0x0047a50c : { *weapon.o(.init_array) }
    .init_array_weapon_manager 0x0047a510 : { *weapon-manager.o(.init_array) }
}
