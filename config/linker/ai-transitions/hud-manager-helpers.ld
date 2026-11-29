/* CHudManager.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_hud_manager_helpers 0x00421de4 : {
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai9cop_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai10swat_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai11guard_transE)
        *hud-manager-helpers.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
