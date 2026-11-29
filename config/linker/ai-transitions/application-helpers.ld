/* Application.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_application_helpers 0x00413df8 : {
        *application-helpers.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai9cop_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai10swat_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai11guard_transE)
        *application-helpers.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
