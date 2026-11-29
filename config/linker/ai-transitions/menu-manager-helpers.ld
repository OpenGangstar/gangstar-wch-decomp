/* MenuManager.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_menu_manager_helpers 0x00419250 : {
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai9cop_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai10swat_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai11guard_transE)
        *menu-manager-helpers.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
