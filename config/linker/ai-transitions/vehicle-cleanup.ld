/* Vehicle.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_vehicle_cleanup 0x0041f808 : {
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai9cop_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai10swat_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai11guard_transE)
        *vehicle-cleanup.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
