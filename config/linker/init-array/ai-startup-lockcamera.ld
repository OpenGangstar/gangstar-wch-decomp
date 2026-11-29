/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_lockcamera 0x0047a528 : { *ai-startup-lockcamera.o(.init_array) }
    .init_array_string_startup_camera 0x0047a514 : { *string-startup-camera.o(.init_array) }
}
