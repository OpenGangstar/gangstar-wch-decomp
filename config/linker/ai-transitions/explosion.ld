/* Explosion.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_explosion 0x004271e4 : {
        *explosion.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *explosion.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *explosion.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *explosion.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *explosion.o(.rodata._ZN8gameloft2ai9cop_transE)
        *explosion.o(.rodata._ZN8gameloft2ai10swat_transE)
        *explosion.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *explosion.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *explosion.o(.rodata._ZN8gameloft2ai11guard_transE)
        *explosion.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
