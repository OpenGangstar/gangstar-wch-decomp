/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_preferences 0x0047a58c : { *ai-startup-preferences.o(.init_array) }
}
