/* wrapper.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_path_name 0x00413508 : {
        *path-name.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *path-name.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *path-name.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *path-name.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *path-name.o(.rodata._ZN8gameloft2ai9cop_transE)
        *path-name.o(.rodata._ZN8gameloft2ai10swat_transE)
        *path-name.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *path-name.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *path-name.o(.rodata._ZN8gameloft2ai11guard_transE)
        *path-name.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
