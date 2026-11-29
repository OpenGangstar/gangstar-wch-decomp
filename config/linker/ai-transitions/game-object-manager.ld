/* GameObjectManager.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_game_object_manager 0x0041fec8 : {
        *game-object-manager.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai9cop_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai10swat_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai11guard_transE)
        *game-object-manager.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
