/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_fpscamera 0x0047a520 : { *ai-startup-fpscamera.o(.init_array) }
    .init_array_string_startup_camera 0x0047a514 : { *string-startup-camera.o(.init_array) }
}
