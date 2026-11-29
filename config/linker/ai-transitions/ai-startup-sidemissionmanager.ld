/* SideMissionManager.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_ai_startup_sidemissionmanager 0x00434e90 : {
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai9cop_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai10swat_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai11guard_transE)
        *ai-startup-sidemissionmanager.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
