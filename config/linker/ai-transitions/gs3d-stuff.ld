/* GS3DStuff.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_gs3d_stuff 0x0041467c : {
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai9cop_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai10swat_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai11guard_transE)
        *gs3d-stuff.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
