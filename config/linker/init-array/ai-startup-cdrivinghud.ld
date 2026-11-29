/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_cdrivinghud 0x0047a480 : { *ai-startup-cdrivinghud.o(.init_array) }
}
