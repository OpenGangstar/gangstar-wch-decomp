/* WantedLevelManager.cpp: its own copy of the AI transition tables (AITransitionTables.h).
   wanted-update-thunk compiles the same source through a wrapper. */
SECTIONS {
    .ai_transitions_ai_startup_wantedlevelmanager 0x00432a7c : {
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai9cop_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai10swat_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai11guard_transE)
        *ai-startup-wantedlevelmanager.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai9cop_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai10swat_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai11guard_transE)
        *wanted-update-thunk.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
