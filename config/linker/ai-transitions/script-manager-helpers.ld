/* ScriptManager.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_script_manager_helpers 0x0042f464 : {
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai9cop_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai10swat_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai11guard_transE)
        *script-manager-helpers.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
