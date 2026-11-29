/* Preferences.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_ai_startup_preferences 0x00433084 : {
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai9cop_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai10swat_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai11guard_transE)
        *ai-startup-preferences.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
