/* LevelObject.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_level_object 0x00420498 : {
        *level-object.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *level-object.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *level-object.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *level-object.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *level-object.o(.rodata._ZN8gameloft2ai9cop_transE)
        *level-object.o(.rodata._ZN8gameloft2ai10swat_transE)
        *level-object.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *level-object.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *level-object.o(.rodata._ZN8gameloft2ai11guard_transE)
        *level-object.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
