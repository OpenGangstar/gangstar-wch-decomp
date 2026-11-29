/* SaveGame.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_save_game 0x004336b8 : {
        *save-game.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *save-game.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *save-game.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *save-game.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *save-game.o(.rodata._ZN8gameloft2ai9cop_transE)
        *save-game.o(.rodata._ZN8gameloft2ai10swat_transE)
        *save-game.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *save-game.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *save-game.o(.rodata._ZN8gameloft2ai11guard_transE)
        *save-game.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
