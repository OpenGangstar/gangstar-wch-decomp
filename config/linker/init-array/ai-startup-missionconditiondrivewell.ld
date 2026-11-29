/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_missionconditiondrivewell 0x0047a53c : { *ai-startup-missionconditiondrivewell.o(.init_array) }
}
