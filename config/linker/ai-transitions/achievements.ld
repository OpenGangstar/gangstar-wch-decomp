/* Achievements.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_achievements 0x00433cc8 : {
        *achievements.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *achievements.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *achievements.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *achievements.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *achievements.o(.rodata._ZN8gameloft2ai9cop_transE)
        *achievements.o(.rodata._ZN8gameloft2ai10swat_transE)
        *achievements.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *achievements.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *achievements.o(.rodata._ZN8gameloft2ai11guard_transE)
        *achievements.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
