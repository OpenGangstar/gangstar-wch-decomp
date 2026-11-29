/* GSBlockingTutorial.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_state_hooks_gsblockingtutorial 0x00414c98 : {
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai9cop_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai10swat_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai11guard_transE)
        *state-hooks-gsblockingtutorial.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
