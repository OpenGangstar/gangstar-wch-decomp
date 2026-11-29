/* Race.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_race 0x0042dc98 : {
        *race.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *race.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *race.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *race.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *race.o(.rodata._ZN8gameloft2ai9cop_transE)
        *race.o(.rodata._ZN8gameloft2ai10swat_transE)
        *race.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *race.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *race.o(.rodata._ZN8gameloft2ai11guard_transE)
        *race.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
