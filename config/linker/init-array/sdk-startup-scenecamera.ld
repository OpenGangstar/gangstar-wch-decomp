/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_sdk_startup_scenecamera 0x0047a52c : { *sdk-startup-scenecamera.o(.init_array) }
    .init_array_gs3d_stuff 0x0047a3d4 : { *gs3d-stuff.o(.init_array) }
}
