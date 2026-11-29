/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_ai_startup_playertest 0x0047a44c : { *ai-startup-playertest.o(.init_array) }
    .init_array_ai_startup_physicattributes 0x0047a470 : { *ai-startup-physicattributes.o(.init_array) }
    .init_array_ai_startup_character 0x0047a428 : { *ai-startup-character.o(.init_array) }
    .init_array_hud_manager_helpers 0x0047a484 : { *hud-manager-helpers.o(.init_array) }
    .init_array_ai_startup_npc 0x0047a444 : { *ai-startup-npc.o(.init_array) }
}
